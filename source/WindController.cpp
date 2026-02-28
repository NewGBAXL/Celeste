#include "WindController.h"

#include <system/scope_guard.h>
#include <system/details/dispose_guard.h>
#include <system/collections/ienumerator_ng.h>

#include "WindMover.h"
#include "Tags.h"
#include "StrawberrySeed.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/Engine.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Component.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Level.h"
#include "FMOD/Studio/EventInstance.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2145651533u, ::Celeste::WindController, ThisTypeBaseTypesInfo);

const float WindController::Weak = 400.f;
const float WindController::Strong = 800.f;
const float WindController::Crazy = 1200.f;
const float WindController::Accel = 1000.f;
const float WindController::Down = 300.f;
const float WindController::Up = -400.f;
const float WindController::Space = -600.f;

WindController::WindController(WindController::Patterns pattern) : pattern(((Celeste::WindController::Patterns)0))
    , startPattern(((Celeste::WindController::Patterns)0)), everSetPattern(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::TransitionUpdate));
    this->startPattern = pattern;
}

void WindController::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    this->level = Monocle::Entity::SceneAs<System::SharedPtr<Level> >();
}

void WindController::SetStartPattern()
{
    if (!this->everSetPattern)
    {
        this->SetPattern(this->startPattern);
    }
}

void WindController::SetPattern(WindController::Patterns pattern)
{
    if (this->pattern == pattern && this->everSetPattern)
    {
        return;
    }
    this->everSetPattern = true;
    this->pattern = pattern;
    if (this->coroutine != nullptr)
    {
        Monocle::Entity::Remove(this->coroutine);
        this->coroutine.reset();
    }
    switch (pattern)
    {
        case Celeste::WindController::Patterns::None:
            this->targetSpeed = Microsoft::Xna::Framework::Vector2::get_Zero();
            this->SetAmbienceStrength(false);
            return;
        
        case Celeste::WindController::Patterns::Left:
            this->targetSpeed.X = -400.f;
            this->SetAmbienceStrength(false);
            return;
        
        case Celeste::WindController::Patterns::Right:
            this->targetSpeed.X = 400.f;
            this->SetAmbienceStrength(false);
            return;
        
        case Celeste::WindController::Patterns::LeftStrong:
            this->targetSpeed.X = -800.f;
            this->SetAmbienceStrength(true);
            return;
        
        case Celeste::WindController::Patterns::RightStrong:
            this->targetSpeed.X = 800.f;
            this->SetAmbienceStrength(true);
            return;
        
        case Celeste::WindController::Patterns::LeftOnOff:
            Monocle::Entity::Add(this->coroutine = System::MakeObject<Coroutine>(this->LeftOnOffSequence(), true));
            return;
        
        case Celeste::WindController::Patterns::RightOnOff:
            Monocle::Entity::Add(this->coroutine = System::MakeObject<Coroutine>(this->RightOnOffSequence(), true));
            return;
        
        case Celeste::WindController::Patterns::LeftOnOffFast:
            Monocle::Entity::Add(this->coroutine = System::MakeObject<Coroutine>(this->LeftOnOffFastSequence(), true));
            return;
        
        case Celeste::WindController::Patterns::RightOnOffFast:
            Monocle::Entity::Add(this->coroutine = System::MakeObject<Coroutine>(this->RightOnOffFastSequence(), true));
            return;
        
        case Celeste::WindController::Patterns::Alternating:
            Monocle::Entity::Add(this->coroutine = System::MakeObject<Coroutine>(this->AlternatingSequence(), true));
            return;
        
        case Celeste::WindController::Patterns::LeftGemsOnly:
            break;
        
        case Celeste::WindController::Patterns::RightCrazy:
            this->targetSpeed.X = 1200.f;
            this->SetAmbienceStrength(true);
            return;
        
        case Celeste::WindController::Patterns::Down:
            this->targetSpeed.Y = 300.f;
            this->SetAmbienceStrength(false);
            return;
        
        case Celeste::WindController::Patterns::Up:
            this->targetSpeed.Y = -400.f;
            this->SetAmbienceStrength(false);
            return;
        
        case Celeste::WindController::Patterns::Space:
            this->targetSpeed.Y = -600.f;
            this->SetAmbienceStrength(false);
            break;
        
        default: 
            return;
        
    }
}

void WindController::SetAmbienceStrength(bool strong)
{
    int32_t num = 0;
    if (this->targetSpeed.X != 0.f)
    {
        num = System::Math::Sign(this->targetSpeed.X);
    }
    else if (this->targetSpeed.Y != 0.f)
    {
        num = System::Math::Sign(this->targetSpeed.Y);
    }
    Audio::SetParameter(Audio::get_CurrentAmbienceEventInstance(), u"wind_direction", (float)num);
    Audio::SetParameter(Audio::get_CurrentAmbienceEventInstance(), u"strong_wind", (float)(strong ? 1 : 0));
}

void WindController::SnapWind()
{
    if (this->coroutine != nullptr && this->coroutine->Active)
    {
        this->coroutine->Update();
    }
    this->level->Wind = this->targetSpeed;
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
void WindController::Update()
{
    Monocle::Entity::Update();
    if (this->pattern == Celeste::WindController::Patterns::LeftGemsOnly)
    {
        bool flag = false;
        {
            System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>::Enumerator> enumerator = System::ExplicitCast<System::Collections::Generic::List<System::SharedPtr<Entity>>::Enumerator>(Monocle::Entity::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<StrawberrySeed> >()->GetEnumerator());
            // Clearing resources under 'using' statement
            System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator});
            // ------------------------------------------
            
            try
            {
                while (enumerator->MoveNext())
                {
                    if ((System::ExplicitCast<Celeste::StrawberrySeed>(enumerator->get_Current()))->get_Collected())
                    {
                        flag = true;
                        break;
                    }
                }
            }
            catch(...)
            {
                __dispose_guard_0.SetCurrentException(std::current_exception());
            }
        }
        if (flag)
        {
            this->targetSpeed.X = -400.f;
            this->SetAmbienceStrength(false);
        }
        else
        {
            this->targetSpeed.X = 0.f;
            this->SetAmbienceStrength(false);
        }
    }
    this->level->Wind = Calc::Approach(this->level->Wind, this->targetSpeed, 1000.f * Engine::get_DeltaTime());
    if (this->level->Wind != Microsoft::Xna::Framework::Vector2::get_Zero() && !this->level->get_Transitioning())
    {
        auto component_enumerator = (Monocle::Entity::get_Scene()->get_Tracker()->GetComponents<System::SharedPtr<WindMover> >())->GetEnumerator();
        while (component_enumerator->MoveNext())
        {
            auto&& component = component_enumerator->get_Current();
            
            (System::ExplicitCast<Celeste::WindMover>(component))->Move(this->level->Wind * 0.1f * Engine::get_DeltaTime());
        }
    }
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

System::SharedPtr<System::Collections::IEnumerator> WindController::AlternatingSequence()
{
    for (; ; )
    {
        this->targetSpeed.X = -400.f;
        this->SetAmbienceStrength(false);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 3f;
        
        this->targetSpeed.X = 0.f;
        this->SetAmbienceStrength(false);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 2f;
        
        this->targetSpeed.X = 400.f;
        this->SetAmbienceStrength(false);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 3f;
        
        this->targetSpeed.X = 0.f;
        this->SetAmbienceStrength(false);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 2f;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> WindController::RightOnOffSequence()
{
    for (; ; )
    {
        this->targetSpeed.X = 800.f;
        this->SetAmbienceStrength(true);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 3f;
        
        this->targetSpeed.X = 0.f;
        this->SetAmbienceStrength(false);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 3f;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> WindController::LeftOnOffSequence()
{
    for (; ; )
    {
        this->targetSpeed.X = -800.f;
        this->SetAmbienceStrength(true);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 3f;
        
        this->targetSpeed.X = 0.f;
        this->SetAmbienceStrength(false);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 3f;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> WindController::RightOnOffFastSequence()
{
    for (; ; )
    {
        this->targetSpeed.X = 800.f;
        this->SetAmbienceStrength(true);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 2f;
        
        this->targetSpeed.X = 0.f;
        this->SetAmbienceStrength(false);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 2f;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> WindController::LeftOnOffFastSequence()
{
    for (; ; )
    {
        this->targetSpeed.X = -800.f;
        this->SetAmbienceStrength(true);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 2f;
        
        this->targetSpeed.X = 0.f;
        this->SetAmbienceStrength(false);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 2f;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

WindController::~WindController()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void WindController::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::WindController::level", this->level);
    result.Add("Celeste::WindController::pattern", this->pattern);
    result.Add("Celeste::WindController::targetSpeed", this->targetSpeed);
    result.Add("Celeste::WindController::coroutine", this->coroutine);
    result.Add("Celeste::WindController::startPattern", this->startPattern);
}
#endif

} // namespace Celeste
