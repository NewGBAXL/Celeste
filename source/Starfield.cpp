#include "Starfield.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/collections/list.h>

#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "GFX.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3326164241u, ::Celeste::Starfield::Star, ThisTypeBaseTypesInfo);

Starfield::Star::Star() : NodeIndex(0), NodePercent(0), Distance(0), Sine(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Starfield::Star::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::Starfield::Star::Texture", this->Texture);
    result.Add("Celeste::Starfield::Star::Position", this->Position);
    result.Add("Celeste::Starfield::Star::Color", this->Color);
}
#endif


RTTI_INFO_IMPL_HASH(3817955423u, ::Celeste::Starfield, ThisTypeBaseTypesInfo);

const int32_t Starfield::StepSize = 32;
const int32_t Starfield::Steps = 15;
const float Starfield::MinDist = 4.f;
const float Starfield::MaxDist = 24.f;

Starfield::Starfield(Microsoft::Xna::Framework::Color color, float speed /* = 1.f*/) : FlowSpeed(0)
    , YNodes(System::MakeObject<System::Collections::Generic::List<float>>())
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Stars = System::MakeArray<Celeste::Starfield::Star>(128);
    
    this->Color = color;
    this->FlowSpeed = speed;
    float num = Calc::NextFloat(Calc::Random, 180.f);
    int32_t i = 0;
    while (i < 15)
    {
        this->YNodes->Add(num);
        i++;
        num += (float)Calc::Choose(Calc::Random, -1, 1) * (16.f + Calc::NextFloat(Calc::Random, 24.f));
    }
    for (int32_t j = 0; j < 4; j++)
    {
        this->YNodes->idx_set(this->YNodes->get_Count() - 1 - j, Calc::LerpClamp(this->YNodes->idx_get(this->YNodes->get_Count() - 1 - j), this->YNodes->idx_get(0), 1.f - (float)j / 4.f));
    }
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<MTexture>>> atlasSubtextures = GFX::Game->GetAtlasSubtextures(u"particles/starfield/");
    for (int32_t k = 0; k < this->Stars->get_Length(); k++)
    {
        float num2 = Calc::NextFloat(Calc::Random, 1.f);
        this->Stars[k].NodeIndex = Calc::Random->Next(this->YNodes->get_Count() - 1);
        this->Stars[k].NodePercent = Calc::NextFloat(Calc::Random, 1.f);
        this->Stars[k].Distance = 4.f + num2 * 20.f;
        this->Stars[k].Sine = Calc::NextFloat(Calc::Random, 6.2831855f);
        this->Stars[k].Position = this->GetTargetOfStar(System::Ref(this->Stars[k]));
        this->Stars[k].Color = Microsoft::Xna::Framework::Color::Lerp(this->Color, Microsoft::Xna::Framework::Color::get_Transparent(), num2 * 0.5f);
        int32_t index = (int32_t)Calc::Clamp(Ease::CubeIn(1.f - num2) * (float)atlasSubtextures->get_Count(), 0.f, (float)(atlasSubtextures->get_Count() - 1));
        this->Stars[k].Texture = atlasSubtextures->idx_get(index);
    }
}

void Starfield::Update(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::Backdrop::Update(scene);
    for (int32_t i = 0; i < this->Stars->get_Length(); i++)
    {
        this->UpdateStar(System::Ref(this->Stars[i]));
    }
}

void Starfield::UpdateStar(Starfield::Star& star)
{
    star.Sine += Engine::get_DeltaTime() * this->FlowSpeed;
    star.NodePercent += Engine::get_DeltaTime() * 0.25f * this->FlowSpeed;
    if (star.NodePercent >= 1.f)
    {
        star.NodePercent -= 1.f;
        star.NodeIndex++;
        if (star.NodeIndex >= this->YNodes->get_Count() - 1)
        {
            star.NodeIndex = 0;
            star.Position.X = star.Position.X - 448.f;
        }
    }
    star.Position += (this->GetTargetOfStar(System::Ref(star)) - star.Position) / 50.f;
}

Microsoft::Xna::Framework::Vector2 Starfield::GetTargetOfStar(Starfield::Star& star)
{
    Microsoft::Xna::Framework::Vector2 vector((float)(star.NodeIndex * 32), this->YNodes->idx_get(star.NodeIndex));
    Microsoft::Xna::Framework::Vector2 value((float)((star.NodeIndex + 1) * 32), this->YNodes->idx_get(star.NodeIndex + 1));
    Microsoft::Xna::Framework::Vector2 value2 = vector + (value - vector) * star.NodePercent;
    Microsoft::Xna::Framework::Vector2 vector2 = Calc::SafeNormalize((value - vector));
    Microsoft::Xna::Framework::Vector2 value3(-vector2.Y, vector2.X);
    return value2 + value3 * star.Distance * (float)System::Math::Sin((double)star.Sine);
}

void Starfield::Render(System::SharedPtr<Monocle::Scene> scene)
{
    Microsoft::Xna::Framework::Vector2 position = (System::AsCast<Celeste::Level>(scene))->Camera->Position;
    for (int32_t i = 0; i < this->Stars->get_Length(); i++)
    {
        Microsoft::Xna::Framework::Vector2 position2 = [&]{ Microsoft::Xna::Framework::Vector2 tmp_0; tmp_0.X = -64.f + this->Mod(this->Stars[i].Position.X - position.X * this->Scroll.X, 448.f); tmp_0.Y = -16.f + this->Mod(this->Stars[i].Position.Y - position.Y * this->Scroll.Y, 212.f); return tmp_0; }();
        this->Stars[i].Texture->DrawCentered(position2, this->Stars[i].Color * this->FadeAlphaMultiplier);
    }
}

float Starfield::Mod(float x, float m)
{
    return System::Math::Modulus((System::Math::Modulus(x,m) + m),m);
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Starfield::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Backdrop::GetSharedMembers(result);
    
    result.Add("Celeste::Starfield::YNodes", this->YNodes);
    result.Add("Celeste::Starfield::Stars", this->Stars);
}
#endif

} // namespace Celeste
