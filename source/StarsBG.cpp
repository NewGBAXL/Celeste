#include "StarsBG.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/collections/list.h>

#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "GFX.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(675313775u, ::Celeste::StarsBG::Star, ThisTypeBaseTypesInfo);

StarsBG::Star::Star() : TextureSet(0), Timer(0), Rate(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void StarsBG::Star::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::StarsBG::Star::Position", this->Position);
}
#endif


RTTI_INFO_IMPL_HASH(935921853u, ::Celeste::StarsBG, ThisTypeBaseTypesInfo);

const int32_t StarsBG::StarCount = 100;

StarsBG::StarsBG() : falling(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->textures = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<MTexture>>>>>();
    this->textures->Add(GFX::Game->GetAtlasSubtextures(u"bgs/02/stars/a"));
    this->textures->Add(GFX::Game->GetAtlasSubtextures(u"bgs/02/stars/b"));
    this->textures->Add(GFX::Game->GetAtlasSubtextures(u"bgs/02/stars/c"));
    this->center = Microsoft::Xna::Framework::Vector2((float)this->textures->idx_get(0)->idx_get(0)->get_Width(), (float)this->textures->idx_get(0)->idx_get(0)->get_Height()) / 2.f;
    this->stars = System::MakeArray<Celeste::StarsBG::Star>(100);
    for (int32_t i = 0; i < this->stars->get_Length(); i++)
    {
        this->stars[i] = [&]{ auto tmp_0 = StarsBG::Star(); tmp_0.Position = Microsoft::Xna::Framework::Vector2(Calc::NextFloat(Calc::Random, 320.f), Calc::NextFloat(Calc::Random, 180.f)); tmp_0.Timer = Calc::NextFloat(Calc::Random, 6.2831855f); tmp_0.Rate = 2.f + Calc::NextFloat(Calc::Random, 2.f); tmp_0.TextureSet = Calc::Random->Next(this->textures->get_Count()); return tmp_0; }();
    }
    this->colors = System::MakeArray<Microsoft::Xna::Framework::Color>(8);
    for (int32_t j = 0; j < this->colors->get_Length(); j++)
    {
        this->colors[j] = Microsoft::Xna::Framework::Color::get_Teal() * 0.7f * (1.f - (float)j / (float)this->colors->get_Length());
    }
}

void StarsBG::Update(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::Backdrop::Update(scene);
    if (this->Visible)
    {
        System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(scene);
        for (int32_t i = 0; i < this->stars->get_Length(); i++)
        {
            System::ArrayPtr<StarsBG::Star> array = this->stars;
            int32_t num = i;
            array[num].Timer = array[num].Timer + Engine::get_DeltaTime() * this->stars[i].Rate;
        }
        if (level->Session->Dreaming)
        {
            this->falling += Engine::get_DeltaTime() * 12.f;
        }
    }
}

void StarsBG::Render(System::SharedPtr<Monocle::Scene> scene)
{
    Draw::Rect(0.f, 0.f, 320.f, 180.f, Microsoft::Xna::Framework::Color::get_Black());
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(scene);
    Microsoft::Xna::Framework::Color color = Microsoft::Xna::Framework::Color::get_White();
    int32_t num = 100;
    if (level->Session->Dreaming)
    {
        color = Microsoft::Xna::Framework::Color::get_Teal() * 0.7f;
    }
    else
    {
        num /= 2;
    }
    for (int32_t i = 0; i < num; i++)
    {
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<MTexture>>> list = this->textures->idx_get(this->stars[i].TextureSet);
        int32_t num2 = (int32_t)((System::Math::Sin((double)this->stars[i].Timer) + 1.0) / 2.0 * (double)list->get_Count());
        num2 %= list->get_Count();
        Microsoft::Xna::Framework::Vector2 position = this->stars[i].Position;
        System::SharedPtr<MTexture> mtexture = list->idx_get(num2);
        if (level->Session->Dreaming)
        {
            position.Y -= level->Camera->Y;
            position.Y += this->falling * this->stars[i].Rate;
            position.Y = System::Math::Modulus(position.Y,180.f);
            if (position.Y < 0.f)
            {
                position.Y += 180.f;
            }
            for (int32_t j = 0; j < this->colors->get_Length(); j++)
            {
                mtexture->Draw(position - Microsoft::Xna::Framework::Vector2::get_UnitY() * (float)j, this->center, this->colors[j]);
            }
        }
        mtexture->Draw(position, this->center, color);
    }
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void StarsBG::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Backdrop::GetSharedMembers(result);
    
    result.Add("Celeste::StarsBG::stars", this->stars);
    result.Add("Celeste::StarsBG::colors", this->colors);
    result.Add("Celeste::StarsBG::textures", this->textures);
    result.Add("Celeste::StarsBG::center", this->center);
}
#endif

} // namespace Celeste
