#include "MoonGlitchBackgroundTrigger.h"

#include <system/scope_guard.h>
#include <system/collections/ienumerator_ng.h>

#include "Tags.h"
#include "Settings.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "Monocle/Scene.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Coroutine.h"
#include "Monocle/BitTag.h"
#include "Level.h"
#include "Input.h"
#include "Glitch.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "Backdrop.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3584591051u, ::Celeste::MoonGlitchBackgroundTrigger, ThisTypeBaseTypesInfo);

MoonGlitchBackgroundTrigger::MoonGlitchBackgroundTrigger(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Trigger(data, offset), duration(((Celeste::MoonGlitchBackgroundTrigger::Duration)0)), triggered(false)
    , stayOn(false), running(false), doGlitch(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->duration = data->Enum<MoonGlitchBackgroundTrigger::Duration>(u"duration", Celeste::MoonGlitchBackgroundTrigger::Duration::Short);
    this->stayOn = data->Bool(u"stay", false);
    this->doGlitch = data->Bool(u"glitch", true);
}

void MoonGlitchBackgroundTrigger::OnEnter(System::SharedPtr<Player> player)
{
    this->Invoke();
}

void MoonGlitchBackgroundTrigger::Invoke()
{
    if (this->triggered)
    {
        return;
    }
    this->triggered = true;
    if (this->doGlitch)
    {
        Monocle::Entity::Add(System::MakeObject<Coroutine>(this->InternalGlitchRoutine(), true));
        return;
    }
    if (!this->stayOn)
    {
        MoonGlitchBackgroundTrigger::Toggle(false);
    }
}

System::SharedPtr<System::Collections::IEnumerator> MoonGlitchBackgroundTrigger::InternalGlitchRoutine()
{
    this->running = true;
    Celeste::Trigger::set_Tag(BitTag::to_Int32(Tags::Persistent));
    float num;
    if (this->duration == Celeste::MoonGlitchBackgroundTrigger::Duration::Short)
    {
        num = 0.2f;
        Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Medium);
        Audio::Play(u"event:/new_content/game/10_farewell/glitch_short");
    }
    else if (this->duration == Celeste::MoonGlitchBackgroundTrigger::Duration::Medium)
    {
        num = 0.5f;
        Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Medium);
        Audio::Play(u"event:/new_content/game/10_farewell/glitch_medium");
    }
    else
    {
        num = 1.25f;
        Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Long);
        Audio::Play(u"event:/new_content/game/10_farewell/glitch_long");
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return MoonGlitchBackgroundTrigger.GlitchRoutine (num, this.stayOn);
    
    Celeste::Trigger::set_Tag(0);
    this->running = false;
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void MoonGlitchBackgroundTrigger::Toggle(bool on)
{
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Engine::get_Scene());
    
    {
        auto backdrop_enumerator = (level->Background->GetEach<System::SharedPtr<Backdrop> >(u"blackhole"))->GetEnumerator();
        while (backdrop_enumerator->MoveNext())
        {
            auto&& backdrop = backdrop_enumerator->get_Current();
            
            backdrop->ForceVisible = on;
        }
    }
    
    {
        auto backdrop2_enumerator = (level->Foreground->GetEach<System::SharedPtr<Backdrop> >(u"blackhole"))->GetEnumerator();
        while (backdrop2_enumerator->MoveNext())
        {
            auto&& backdrop2 = backdrop2_enumerator->get_Current();
            
            backdrop2->ForceVisible = on;
        }
    }
}

void MoonGlitchBackgroundTrigger::Fade(float alpha, bool max /* = false*/)
{
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Engine::get_Scene());
    
    {
        auto backdrop_enumerator = (level->Background->GetEach<System::SharedPtr<Backdrop> >(u"blackhole"))->GetEnumerator();
        while (backdrop_enumerator->MoveNext())
        {
            auto&& backdrop = backdrop_enumerator->get_Current();
            
            backdrop->FadeAlphaMultiplier = (max ? System::Math::Max(backdrop->FadeAlphaMultiplier, alpha) : alpha);
        }
    }
    
    {
        auto backdrop2_enumerator = (level->Foreground->GetEach<System::SharedPtr<Backdrop> >(u"blackhole"))->GetEnumerator();
        while (backdrop2_enumerator->MoveNext())
        {
            auto&& backdrop2 = backdrop2_enumerator->get_Current();
            
            backdrop2->FadeAlphaMultiplier = (max ? System::Math::Max(backdrop2->FadeAlphaMultiplier, alpha) : alpha);
        }
    }
}

System::SharedPtr<System::Collections::IEnumerator> MoonGlitchBackgroundTrigger::GlitchRoutine(float duration, bool stayOn)
{
    MoonGlitchBackgroundTrigger::Toggle(true);
    if (Settings::Instance->DisableFlashes)
    {
        for (float a = 0.f; a < 1.f; a += Engine::get_DeltaTime() / 0.1f)
        {
            MoonGlitchBackgroundTrigger::Fade(a, true);
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
        MoonGlitchBackgroundTrigger::Fade(1.f, false);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return duration;
        
        if (!stayOn)
        {
            for (float a = 0.f; a < 1.f; a += Engine::get_DeltaTime() / 0.1f)
            {
                MoonGlitchBackgroundTrigger::Fade(1.f - a, false);
                // CSPORTCPP: Unsupported statement type YieldReturnStatement
                //yield return null;
                
            }
            MoonGlitchBackgroundTrigger::Fade(1.f, false);
        }
    }
    else if (duration > 0.4f)
    {
        Glitch::Value = 0.3f;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.2f;
        
        Glitch::Value = 0.f;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return duration - 0.4f;
        
        if (!stayOn)
        {
            Glitch::Value = 0.3f;
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.2f;
        
        Glitch::Value = 0.f;
    }
    else
    {
        Glitch::Value = 0.3f;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return duration;
        
        Glitch::Value = 0.f;
    }
    if (!stayOn)
    {
        MoonGlitchBackgroundTrigger::Toggle(false);
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void MoonGlitchBackgroundTrigger::Removed(System::SharedPtr<Monocle::Scene> scene)
{
    if (this->running)
    {
        Glitch::Value = 0.f;
        MoonGlitchBackgroundTrigger::Fade(1.f, false);
        if (!this->stayOn)
        {
            MoonGlitchBackgroundTrigger::Toggle(false);
        }
    }
    Monocle::Entity::Removed(scene);
}

MoonGlitchBackgroundTrigger::~MoonGlitchBackgroundTrigger()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void MoonGlitchBackgroundTrigger::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Trigger::GetSharedMembers(result);
    
    result.Add("Celeste::MoonGlitchBackgroundTrigger::duration", this->duration);
}
#endif

} // namespace Celeste
