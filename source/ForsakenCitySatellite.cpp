#include "ForsakenCitySatellite.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/math.h>
#include <system/linq/enumerable.h>
#include <system/details/dispose_guard.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator_ng.h>
#include <system/collections/ienumerator.h>
#include <system/collections/dictionary.h>
#include <functional>

#include "Tags.h"
#include "SoundSource.h"
#include "Monocle/Wiggler.h"
#include "Monocle/Sprite.h"
#include "Monocle/SimpleCurve.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/ParticleSystem.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Monocle/Atlas.h"
#include "Monocle/Alarm.h"
#include "Level.h"
#include "HeartGem.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "DashListener.h"
#include "BloomPoint.h"
#include "BirdNPC.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3308322736u, ::Celeste::ForsakenCitySatellite::CodeBird, ThisTypeBaseTypesInfo);

ForsakenCitySatellite::CodeBird::CodeBird(Microsoft::Xna::Framework::Vector2 origin, System::String code)
    : Entity(origin)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->timer = Calc::NextFloat(Calc::Random);
    
    this->code = code;
    this->origin = origin;
    Monocle::Entity::Add(this->sprite = System::MakeObject<Sprite>(GFX::Game, u"scenery/flutterbird/"));
    this->sprite->AddLoop(u"fly", u"flap", 0.08f);
    this->sprite->Play(u"fly", false, false);
    this->sprite->CenterOrigin();
    this->sprite->Color = ForsakenCitySatellite::Colors->idx_get(code);
    Microsoft::Xna::Framework::Vector2 zero = Microsoft::Xna::Framework::Vector2::get_Zero();
    zero.X = (float)(code.LINQ_Contains(u'L') ? -1 : (code.LINQ_Contains(u'R') ? 1 : 0));
    zero.Y = (float)(code.LINQ_Contains(u'U') ? -1 : (code.LINQ_Contains(u'D') ? 1 : 0));
    this->dash = Calc::SafeNormalize(zero);
    Monocle::Entity::Add(this->routine = System::MakeObject<Coroutine>(this->AimlessFlightRoutine(), true));
}

void ForsakenCitySatellite::CodeBird::Update()
{
    this->timer += Engine::get_DeltaTime();
    this->sprite->set_Y((float)System::Math::Sin((double)(this->timer * 2.f)));
    Monocle::Entity::Update();
}

void ForsakenCitySatellite::CodeBird::Dash()
{
    this->routine->Replace(this->DashRoutine());
}

void ForsakenCitySatellite::CodeBird::Transform(float duration)
{
    Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::FrozenUpdate));
    this->routine->Replace(this->TransformRoutine(duration));
}

System::SharedPtr<System::Collections::IEnumerator> ForsakenCitySatellite::CodeBird::AimlessFlightRoutine()
{
    this->speed = Microsoft::Xna::Framework::Vector2::get_Zero();
    for (; ; )
    {
        Microsoft::Xna::Framework::Vector2 target = this->origin + Calc::AngleToVector(Calc::NextFloat(Calc::Random, 6.2831855f), 16.f + Calc::NextFloat(Calc::Random, 40.f));
        float reset = 0.f;
        while (reset < 1.f && (target - this->Position).Length() > 8.f)
        {
            Microsoft::Xna::Framework::Vector2 vector = Calc::SafeNormalize((target - this->Position));
            this->speed += vector * 420.f * Engine::get_DeltaTime();
            if (this->speed.Length() > 90.f)
            {
                this->speed = Calc::SafeNormalize(this->speed, 90.f);
            }
            this->Position += this->speed * Engine::get_DeltaTime();
            reset += Engine::get_DeltaTime();
            if (System::Math::Sign(vector.X) != 0)
            {
                this->sprite->Scale.X = (float)System::Math::Sign(vector.X);
            }
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
        target = System::Default<Microsoft::Xna::Framework::Vector2>();
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> ForsakenCitySatellite::CodeBird::DashRoutine()
{
    for (float t = 0.25f; t > 0.f; t -= Engine::get_DeltaTime())
    {
        this->speed = Calc::Approach(this->speed, Microsoft::Xna::Framework::Vector2::get_Zero(), 200.f * Engine::get_DeltaTime());
        this->Position += this->speed * Engine::get_DeltaTime();
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    Microsoft::Xna::Framework::Vector2 from = this->Position;
    Microsoft::Xna::Framework::Vector2 to = this->origin + this->dash * 8.f;
    if (System::Math::Sign(to.X - from.X) != 0)
    {
        this->sprite->Scale.X = (float)System::Math::Sign(to.X - from.X);
    }
    for (float t = 0.f; t < 1.f; t += Engine::get_DeltaTime() * 1.5f)
    {
        this->Position = from + (to - from) * Ease::CubeInOut(t);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->Position = to;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    from = System::Default<Microsoft::Xna::Framework::Vector2>();
    to = System::Default<Microsoft::Xna::Framework::Vector2>();
    if (this->dash.X != 0.f)
    {
        this->sprite->Scale.X = (float)System::Math::Sign(this->dash.X);
    }
    (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Displacement->AddBurst(this->Position, 0.25f, 4.f, 24.f, 0.4f, nullptr, nullptr);
    this->speed = this->dash * 300.f;
    for (float t = 0.4f; t > 0.f; t -= Engine::get_DeltaTime())
    {
        if (t > 0.1f && Monocle::Entity::get_Scene()->OnInterval(0.02f))
        {
            Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->ParticlesBG->Emit(ForsakenCitySatellite::Particles->idx_get(this->code), 1, this->Position, Microsoft::Xna::Framework::Vector2::get_One() * 2.f, Calc::Angle(this->dash));
        }
        this->speed = Calc::Approach(this->speed, Microsoft::Xna::Framework::Vector2::get_Zero(), 800.f * Engine::get_DeltaTime());
        this->Position += this->speed * Engine::get_DeltaTime();
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.4f;
    
    this->routine->Replace(this->AimlessFlightRoutine());
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> ForsakenCitySatellite::CodeBird::TransformRoutine(float duration)
{
    Microsoft::Xna::Framework::Color colorFrom = this->sprite->Color;
    Microsoft::Xna::Framework::Color colorTo = Microsoft::Xna::Framework::Color::get_White();
    Microsoft::Xna::Framework::Vector2 target = this->origin;
    Monocle::Entity::Add(this->heartImage = System::MakeObject<Image>(GFX::Game->idx_get(u"collectables/heartGem/shape")));
    this->heartImage->CenterOrigin();
    this->heartImage->Scale = Microsoft::Xna::Framework::Vector2::get_Zero();
    for (float t = 0.f; t < 1.f; t += Engine::get_DeltaTime() / duration)
    {
        Microsoft::Xna::Framework::Vector2 vector = Calc::SafeNormalize((target - this->Position));
        this->speed += 400.f * vector * Engine::get_DeltaTime();
        float num = System::Math::Max(20.f, (1.f - t) * 200.f);
        if (this->speed.Length() > num)
        {
            this->speed = Calc::SafeNormalize(this->speed, num);
        }
        this->Position += this->speed * Engine::get_DeltaTime();
        this->sprite->Color = Microsoft::Xna::Framework::Color::Lerp(colorFrom, colorTo, t);
        this->heartImage->Scale = Microsoft::Xna::Framework::Vector2::get_One() * System::Math::Max(0.f, (t - 0.75f) * 4.f);
        if (vector.X != 0.f)
        {
            this->sprite->Scale.X = System::Math::Abs(this->sprite->Scale.X) * (float)System::Math::Sign(vector.X);
        }
        this->sprite->Scale.X = (float)System::Math::Sign(this->sprite->Scale.X) * (1.f - this->heartImage->Scale.X);
        this->sprite->Scale.Y = 1.f - this->heartImage->Scale.X;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

ForsakenCitySatellite::CodeBird::~CodeBird()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void ForsakenCitySatellite::CodeBird::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::ForsakenCitySatellite::CodeBird::sprite", this->sprite);
    result.Add("Celeste::ForsakenCitySatellite::CodeBird::routine", this->routine);
    result.Add("Celeste::ForsakenCitySatellite::CodeBird::speed", this->speed);
    result.Add("Celeste::ForsakenCitySatellite::CodeBird::heartImage", this->heartImage);
    result.Add("Celeste::ForsakenCitySatellite::CodeBird::origin", this->origin);
    result.Add("Celeste::ForsakenCitySatellite::CodeBird::dash", this->dash);
}
#endif


RTTI_INFO_IMPL_HASH(1684228522u, ::Celeste::ForsakenCitySatellite, ThisTypeBaseTypesInfo);

const System::String ForsakenCitySatellite::UnlockedFlag = u"unlocked_satellite";
System::SharedPtr<System::Collections::Generic::Dictionary<System::String, Microsoft::Xna::Framework::Color>> ForsakenCitySatellite::Colors;
System::SharedPtr<System::Collections::Generic::Dictionary<System::String, System::String>> ForsakenCitySatellite::Sounds;
System::SharedPtr<System::Collections::Generic::Dictionary<System::String, System::SharedPtr<Monocle::ParticleType>>> ForsakenCitySatellite::Particles = System::MakeObject<System::Collections::Generic::Dictionary<System::String, System::SharedPtr<ParticleType>>>();
System::ArrayPtr<System::String> ForsakenCitySatellite::Code;
System::SharedPtr<System::Collections::Generic::List<System::String>> ForsakenCitySatellite::uniqueCodes = System::MakeObject<System::Collections::Generic::List<System::String>>();

ForsakenCitySatellite::__StaticConstructor__ ForsakenCitySatellite::s_constructor__;

void ForsakenCitySatellite::_anonymous_method_0(System::SharedPtr<ForsakenCitySatellite> self, Microsoft::Xna::Framework::Vector2 dir)
{
    System::String text = u"";
    if (dir.Y < 0.f)
    {
        text = u"U";
    }
    else if (dir.Y > 0.f)
    {
        text = u"D";
    }
    if (dir.X < 0.f)
    {
        text += u"L";
    }
    else if (dir.X > 0.f)
    {
        text += u"R";
    }
    this->currentInputs->Add(text);
    if (this->currentInputs->get_Count() > ForsakenCitySatellite::Code->get_Length())
    {
        this->currentInputs->RemoveAt(0);
    }
    if (this->currentInputs->get_Count() == ForsakenCitySatellite::Code->get_Length())
    {
        bool flag = true;
        for (int32_t j = 0; j < ForsakenCitySatellite::Code->get_Length(); j++)
        {
            if (!System::ObjectExt::Equals(this->currentInputs->idx_get(j), ForsakenCitySatellite::Code[j]))
            {
                flag = false;
            }
        }
        if (flag && this->level->Camera->Left + 32.f < this->gemSpawnPosition.X && this->enabled)
        {
            Monocle::Entity::Add(System::MakeObject<Coroutine>(this->UnlockGem(), true));
        }
    }
}

ForsakenCitySatellite::ForsakenCitySatellite(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Entity(data->Position + offset), enabled(false)
    , currentInputs(System::MakeObject<System::Collections::Generic::List<System::String>>())
    , birds(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<ForsakenCitySatellite::CodeBird>>>())
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->sprite = System::MakeObject<Image>(GFX::Game->idx_get(u"objects/citysatellite/dish")));
    Monocle::Entity::Add(this->pulse = System::MakeObject<Image>(GFX::Game->idx_get(u"objects/citysatellite/light")));
    Monocle::Entity::Add(this->computer = System::MakeObject<Image>(GFX::Game->idx_get(u"objects/citysatellite/computer")));
    Monocle::Entity::Add(this->computerScreen = System::MakeObject<Image>(GFX::Game->idx_get(u"objects/citysatellite/computerscreen")));
    Monocle::Entity::Add(this->computerScreenNoise = System::MakeObject<Sprite>(GFX::Game, u"objects/citysatellite/computerScreenNoise"));
    Monocle::Entity::Add(this->computerScreenShine = System::MakeObject<Image>(GFX::Game->idx_get(u"objects/citysatellite/computerscreenShine")));
    this->sprite->JustifyOrigin(0.5f, 1.f);
    this->pulse->JustifyOrigin(0.5f, 1.f);
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->PulseRoutine(), true));
    Monocle::Entity::Add(this->pulseBloom = System::MakeObject<BloomPoint>(Microsoft::Xna::Framework::Vector2(-12.f, -44.f), 1.f, 8.f));
    Monocle::Entity::Add(this->screenBloom = System::MakeObject<BloomPoint>(Microsoft::Xna::Framework::Vector2(32.f, 20.f), 1.f, 8.f));
    this->computerScreenNoise->AddLoop(u"static", u"", 0.05f);
    this->computerScreenNoise->Play(u"static", false, false);
    this->computer->Position = (this->computerScreen->Position = (this->computerScreenShine->Position = (this->computerScreenNoise->Position = Microsoft::Xna::Framework::Vector2(8.f, 8.f))));
    this->birdFlyPosition = offset + data->Nodes[0];
    this->gemSpawnPosition = offset + data->Nodes[1];
    Monocle::Entity::Add(this->dashListener = System::MakeObject<DashListener>());
    this->dashListener->OnDash = std::bind(&ForsakenCitySatellite::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1);
    
    {
        for (System::String item : ForsakenCitySatellite::Code)
        {
            if (!ForsakenCitySatellite::uniqueCodes->Contains(item))
            {
                ForsakenCitySatellite::uniqueCodes->Add(item);
            }
        }
        
    }
    Monocle::Entity::set_Depth(8999);
    Monocle::Entity::Add(this->staticLoopSfx = System::MakeObject<SoundSource>());
    this->staticLoopSfx->Position = this->computer->Position;
}

void ForsakenCitySatellite::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    this->level = (System::AsCast<Celeste::Level>(scene));
    this->enabled = (!this->level->Session->HeartGem && !this->level->Session->GetFlag(u"unlocked_satellite"));
    if (this->enabled)
    {
        
        {
            auto code_enumerator = (ForsakenCitySatellite::uniqueCodes)->GetEnumerator();
            while (code_enumerator->MoveNext())
            {
                auto&& code = code_enumerator->get_Current();
                
                System::SharedPtr<ForsakenCitySatellite::CodeBird> codeBird = System::MakeObject<ForsakenCitySatellite::CodeBird>(this->birdFlyPosition, code);
                this->birds->Add(codeBird);
                this->level->Add(codeBird);
            }
        }
        Monocle::Entity::Add(this->birdFlyingSfx = System::MakeObject<SoundSource>());
        Monocle::Entity::Add(this->birdFinishSfx = System::MakeObject<SoundSource>());
        Monocle::Entity::Add(this->birdThrustSfx = System::MakeObject<SoundSource>());
        this->birdFlyingSfx->Position = this->birdFlyPosition - this->Position;
        this->birdFlyingSfx->Play(u"event:/game/01_forsaken_city/birdbros_fly_loop", nullptr, 0.f);
    }
    else
    {
        this->staticLoopSfx->Play(u"event:/game/01_forsaken_city/console_static_loop", nullptr, 0.f);
    }
    if (!this->level->Session->HeartGem && this->level->Session->GetFlag(u"unlocked_satellite"))
    {
        System::SharedPtr<HeartGem> entity = System::MakeObject<HeartGem>(this->gemSpawnPosition);
        this->level->Add(entity);
    }
}

void ForsakenCitySatellite::Update()
{
    Monocle::Entity::Update();
    this->computerScreenNoise->Visible = !this->pulse->Visible;
    this->computerScreen->Visible = this->pulse->Visible;
    this->screenBloom->Visible = this->pulseBloom->Visible;
}

void ForsakenCitySatellite::_anonymous_method_1(System::SharedPtr<ForsakenCitySatellite> self)
{
    if (this->enabled)
    {
        this->birdThrustSfx->Position = this->birdFlyPosition - this->Position;
        this->birdThrustSfx->Play(u"event:/game/01_forsaken_city/birdbros_thrust", nullptr, 0.f);
    }
}

System::SharedPtr<System::Collections::IEnumerator> ForsakenCitySatellite::PulseRoutine()
{
    this->pulseBloom->Visible = (this->pulse->Visible = false);
    while (this->enabled)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 2f;
        
        int32_t i = 0;
        while (i < ForsakenCitySatellite::Code->get_Length() && this->enabled)
        {
            this->pulse->Color = (this->computerScreen->Color = ForsakenCitySatellite::Colors->idx_get(ForsakenCitySatellite::Code[i]));
            this->pulseBloom->Visible = (this->pulse->Visible = true);
            Audio::Play(ForsakenCitySatellite::Sounds->idx_get(ForsakenCitySatellite::Code[i]), this->Position + this->computer->Position);
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return 0.5f;
            
            this->pulseBloom->Visible = (this->pulse->Visible = false);
            Audio::Play((i < ForsakenCitySatellite::Code->get_Length() - 1) ? System::String(u"event:/game/01_forsaken_city/console_static_short") : System::String(u"event:/game/01_forsaken_city/console_static_long"), this->Position + this->computer->Position);
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return 0.2f;
            
            int32_t num = i;
            i = num + 1;
        }
        Monocle::Entity::Add(Alarm::Create(Monocle::Alarm::AlarmMode::Oneshot, static_cast<System::Action<>>(std::bind(&ForsakenCitySatellite::_anonymous_method_1, this, System::MakeSharedPtr(this))), 1.1f, true));
        Calc::Shuffle<System::SharedPtr<ForsakenCitySatellite::CodeBird> >(this->birds);
        
        {
            auto codeBird_enumerator = (this->birds)->GetEnumerator();
            while (codeBird_enumerator->MoveNext())
            {
                auto&& codeBird = codeBird_enumerator->get_Current();
                
                if (this->enabled)
                {
                    codeBird->Dash();
                    // CSPORTCPP: Unsupported statement type YieldReturnStatement
                    //yield return 0.02f;
                    
                }
            }
        }
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<ForsakenCitySatellite::CodeBird>>::Enumerator> enumerator = System::Default<System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<ForsakenCitySatellite::CodeBird>>::Enumerator>>();
    }
    this->pulseBloom->Visible = (this->pulse->Visible = false);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

// Using statement is translated using System::Details::DisposeGuard class which may store exception and then throw from destructor.
// We block the warnings related as these are false alarms (the exception, if caught, will be re-thrown from the destructor).
#if defined(__MSVC__)
#pragma warning( push )
#pragma warning(disable : 4715)
#pragma warning(disable : 4700)
#pragma warning(disable : 4701)
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wreturn-type"
#endif
System::SharedPtr<System::Collections::IEnumerator> ForsakenCitySatellite::UnlockGem()
{
    this->level->Session->SetFlag(u"unlocked_satellite", true);
    this->birdFinishSfx->Position = this->birdFlyPosition - this->Position;
    this->birdFinishSfx->Play(u"event:/game/01_forsaken_city/birdbros_finish", nullptr, 0.f);
    this->staticLoopSfx->Play(u"event:/game/01_forsaken_city/console_static_loop", nullptr, 0.f);
    this->enabled = false;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    this->level->Displacement->Clear();
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    this->birdFlyingSfx->Stop(true);
    this->level->Frozen = true;
    Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::FrozenUpdate));
    System::SharedPtr<BloomPoint> bloom = System::MakeObject<BloomPoint>(this->birdFlyPosition - this->Position, 0.f, 32.f);
    Monocle::Entity::Add(bloom);
    {
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<ForsakenCitySatellite::CodeBird>>::Enumerator> enumerator = System::ExplicitCast<System::Collections::Generic::List<System::SharedPtr<ForsakenCitySatellite::CodeBird>>::Enumerator>(this->birds->GetEnumerator());
        // Clearing resources under 'using' statement
        System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator});
        // ------------------------------------------
        
        try
        {
            while (enumerator->MoveNext())
            {
                System::SharedPtr<ForsakenCitySatellite::CodeBird> codeBird = enumerator->get_Current();
                codeBird->Transform(3.f);
            }
            goto IL_1B6;
        }
        catch(...)
        {
            __dispose_guard_0.SetCurrentException(std::current_exception());
        }
    }
    IL_182:
    bloom->Alpha += Engine::get_DeltaTime() / 3.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    IL_1B6:
    if (bloom->Alpha >= 1.f)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.25f;
        
        
        {
            auto codeBird2_enumerator = (this->birds)->GetEnumerator();
            while (codeBird2_enumerator->MoveNext())
            {
                auto&& codeBird2 = codeBird2_enumerator->get_Current();
                
                codeBird2->RemoveSelf();
            }
        }
        System::SharedPtr<ParticleSystem> particles = System::MakeObject<ParticleSystem>(-10000, 100);
        particles->set_Tag(BitTag::to_Int32(Tags::FrozenUpdate));
        particles->Emit(BirdNPC::P_Feather, 24, this->birdFlyPosition, Microsoft::Xna::Framework::Vector2(4.f, 4.f));
        this->level->Add(particles);
        System::SharedPtr<HeartGem> gem = System::MakeObject<HeartGem>(this->birdFlyPosition);
        gem->set_Tag(BitTag::to_Int32(Tags::FrozenUpdate));
        this->level->Add(gem);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
        gem->ScaleWiggler->Start();
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.85f;
        
        SimpleCurve curve(gem->Position, this->gemSpawnPosition, (gem->Position + this->gemSpawnPosition) / 2.f + Microsoft::Xna::Framework::Vector2(0.f, -64.f));
        for (float t = 0.f; t < 1.f; t += Engine::get_DeltaTime())
        {
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
            gem->Position = curve.GetPoint(Ease::CubeInOut(t));
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.5f;
        
        particles->RemoveSelf();
        Monocle::Entity::Remove(bloom);
        this->level->Frozen = false;
        // CSPORTCPP: Unsupported statement type YieldBreakStatement
        //yield break;
        
    }
    goto IL_182;
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

ForsakenCitySatellite::__StaticConstructor__::__StaticConstructor__()
{
    Colors = [&]
    {
        auto dictionary_0 = System::MakeObject<System::Collections::Generic::Dictionary<System::String, Microsoft::Xna::Framework::Color>>();
        dictionary_0->data()[u"U"] = Calc::HexToColor(u"f0f0f0");
        dictionary_0->data()[u"L"] = Calc::HexToColor(u"9171f2");
        dictionary_0->data()[u"DR"] = Calc::HexToColor(u"0a44e0");
        dictionary_0->data()[u"UR"] = Calc::HexToColor(u"b32d00");
        dictionary_0->data()[u"UL"] = Calc::HexToColor(u"ffcd37");
        return dictionary_0;
    }();
    Sounds = [&]
    {
        auto dictionary_1 = System::MakeObject<System::Collections::Generic::Dictionary<System::String, System::String>>();
        dictionary_1->data()[u"U"] = u"event:/game/01_forsaken_city/console_white";
        dictionary_1->data()[u"L"] = u"event:/game/01_forsaken_city/console_purple";
        dictionary_1->data()[u"DR"] = u"event:/game/01_forsaken_city/console_blue";
        dictionary_1->data()[u"UR"] = u"event:/game/01_forsaken_city/console_red";
        dictionary_1->data()[u"UL"] = u"event:/game/01_forsaken_city/console_yellow";
        return dictionary_1;
    }();
    Code = System::MakeArray<System::String>({u"U", u"L", u"DR", u"UR", u"L", u"UL"});
}

ForsakenCitySatellite::~ForsakenCitySatellite()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void ForsakenCitySatellite::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::ForsakenCitySatellite::currentInputs", this->currentInputs);
    result.Add("Celeste::ForsakenCitySatellite::birds", this->birds);
    result.Add("Celeste::ForsakenCitySatellite::gemSpawnPosition", this->gemSpawnPosition);
    result.Add("Celeste::ForsakenCitySatellite::birdFlyPosition", this->birdFlyPosition);
    result.Add("Celeste::ForsakenCitySatellite::sprite", this->sprite);
    result.Add("Celeste::ForsakenCitySatellite::pulse", this->pulse);
    result.Add("Celeste::ForsakenCitySatellite::computer", this->computer);
    result.Add("Celeste::ForsakenCitySatellite::computerScreen", this->computerScreen);
    result.Add("Celeste::ForsakenCitySatellite::computerScreenNoise", this->computerScreenNoise);
    result.Add("Celeste::ForsakenCitySatellite::computerScreenShine", this->computerScreenShine);
    result.Add("Celeste::ForsakenCitySatellite::pulseBloom", this->pulseBloom);
    result.Add("Celeste::ForsakenCitySatellite::screenBloom", this->screenBloom);
    result.Add("Celeste::ForsakenCitySatellite::level", this->level);
    result.Add("Celeste::ForsakenCitySatellite::dashListener", this->dashListener);
    result.Add("Celeste::ForsakenCitySatellite::birdFlyingSfx", this->birdFlyingSfx);
    result.Add("Celeste::ForsakenCitySatellite::birdThrustSfx", this->birdThrustSfx);
    result.Add("Celeste::ForsakenCitySatellite::birdFinishSfx", this->birdFinishSfx);
    result.Add("Celeste::ForsakenCitySatellite::staticLoopSfx", this->staticLoopSfx);
}
#endif

} // namespace Celeste
