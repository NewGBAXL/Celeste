#include "WindSnowFG.h"

#include <system/scope_guard.h>
#include <system/random.h>

#include "Monocle/SineWave.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "GFX.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(718667829u, ::Celeste::WindSnowFG, ThisTypeBaseTypesInfo);

WindSnowFG::WindSnowFG() : CameraOffset(Microsoft::Xna::Framework::Vector2::get_Zero()), Alpha(1.f)
    , scale(Microsoft::Xna::Framework::Vector2::get_One()), rotation(0), loopWidth(640.f), loopHeight(360.f)
    , visibleFade(1.f)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Color = Microsoft::Xna::Framework::Color::get_White();
    this->positions = System::MakeArray<Microsoft::Xna::Framework::Vector2>(240);
    for (int32_t i = 0; i < this->positions->get_Length(); i++)
    {
        this->positions[i] = Calc::Range(Calc::Random, Microsoft::Xna::Framework::Vector2(0.f, 0.f), Microsoft::Xna::Framework::Vector2(this->loopWidth, this->loopHeight));
    }
    this->sines = System::MakeArray<System::SharedPtr<Monocle::SineWave>>(16);
    for (int32_t j = 0; j < this->sines->get_Length(); j++)
    {
        this->sines[j] = System::MakeObject<SineWave>(Calc::Range(Calc::Random, 0.8f, 1.2f), 0.f);
        this->sines[j]->Randomize();
    }
}

void WindSnowFG::Update(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::Backdrop::Update(scene);
    this->visibleFade = Calc::Approach(this->visibleFade, (float)(Celeste::Backdrop::IsVisible(System::AsCast<Celeste::Level>(scene)) ? 1 : 0), Engine::get_DeltaTime() * 2.f);
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(scene);
    System::ArrayPtr<System::SharedPtr<SineWave>> array = this->sines;
    for (int32_t i = 0; i < array->get_Length(); i++)
    {
        array[i]->Update();
    }
    bool flag = level->Wind->Y == 0.f;
    if (flag)
    {
        this->scale.X = System::Math::Max(1.f, System::Math::Abs(level->Wind->X) / 100.f);
        this->rotation = Calc::Approach(this->rotation, 0.f, Engine::get_DeltaTime() * 8.f);
    }
    else
    {
        this->scale.X = System::Math::Max(1.f, System::Math::Abs(level->Wind->Y) / 40.f);
        this->rotation = Calc::Approach(this->rotation, -1.5707964f, Engine::get_DeltaTime() * 8.f);
    }
    this->scale.Y = 1.f / System::Math::Max(1.f, this->scale.X * 0.25f);
    for (int32_t j = 0; j < this->positions->get_Length(); j++)
    {
        float value = this->sines[j % this->sines->get_Length()]->get_Value();
        Microsoft::Xna::Framework::Vector2 zero = Microsoft::Xna::Framework::Vector2::get_Zero();
        if (flag)
        {
            zero = Microsoft::Xna::Framework::Vector2(level->Wind->X + value * 10.f, 20.f);
        }
        else
        {
            zero = Microsoft::Xna::Framework::Vector2(0.f, level->Wind->Y * 3.f + value * 10.f);
        }
        this->positions[j] += zero * Engine::get_DeltaTime();
    }
}

void WindSnowFG::Render(System::SharedPtr<Monocle::Scene> scene)
{
    if (this->Alpha <= 0.f)
    {
        return;
    }
    Microsoft::Xna::Framework::Color color = this->Color * this->visibleFade * this->Alpha;
    int32_t num = (int32_t)(((System::AsCast<Celeste::Level>(scene))->Wind->Y == 0.f) ? ((float)this->positions->get_Length()) : ((float)this->positions->get_Length() * 0.6f));
    int32_t num2 = 0;
    
    {
        for (Microsoft::Xna::Framework::Vector2 vector : this->positions)
        {
            vector.Y -= (System::AsCast<Celeste::Level>(scene))->Camera->Y + this->CameraOffset.Y;
            vector.Y = System::Math::Modulus(vector.Y,this->loopHeight);
            if (vector.Y < 0.f)
            {
                vector.Y += this->loopHeight;
            }
            vector.X -= (System::AsCast<Celeste::Level>(scene))->Camera->X + this->CameraOffset.X;
            vector.X = System::Math::Modulus(vector.X,this->loopWidth);
            if (vector.X < 0.f)
            {
                vector.X += this->loopWidth;
            }
            if (num2 < num)
            {
                GFX::Game->idx_get(u"particles/snow")->DrawCentered(vector, color, this->scale, this->rotation);
            }
            num2++;
        }
        
    }
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void WindSnowFG::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Backdrop::GetSharedMembers(result);
    
    result.Add("Celeste::WindSnowFG::CameraOffset", this->CameraOffset);
    result.Add("Celeste::WindSnowFG::positions", this->positions);
    result.Add("Celeste::WindSnowFG::sines", this->sines);
    result.Add("Celeste::WindSnowFG::scale", this->scale);
}
#endif

} // namespace Celeste
