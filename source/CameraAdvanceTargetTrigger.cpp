#include "CameraAdvanceTargetTrigger.h"

#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/details/dispose_guard.h>
#include <system/collections/list.h>
#include <system/array.h>

#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/Entity.h"
#include "EntityData.h"
#include "CameraTargetTrigger.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3374286259u, ::Celeste::CameraAdvanceTargetTrigger, ThisTypeBaseTypesInfo);

CameraAdvanceTargetTrigger::CameraAdvanceTargetTrigger(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Trigger(data, offset), PositionModeX(((Celeste::Trigger::PositionModes)0))
    , PositionModeY(((Celeste::Trigger::PositionModes)0)), XOnly(false), YOnly(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Target = data->Nodes[0] + offset - Microsoft::Xna::Framework::Vector2(320.f, 180.f) * 0.5f;
    this->LerpStrength.X = data->Float(u"lerpStrengthX", 0.f);
    this->LerpStrength.Y = data->Float(u"lerpStrengthY", 0.f);
    this->PositionModeX = data->Enum<Trigger::PositionModes>(u"positionModeX", Celeste::Trigger::PositionModes::NoEffect);
    this->PositionModeY = data->Enum<Trigger::PositionModes>(u"positionModeY", Celeste::Trigger::PositionModes::NoEffect);
    this->XOnly = data->Bool(u"xOnly", false);
    this->YOnly = data->Bool(u"yOnly", false);
}

void CameraAdvanceTargetTrigger::OnStay(System::SharedPtr<Player> player)
{
    player->CameraAnchor = this->Target;
    player->CameraAnchorLerp.X = Microsoft::Xna::Framework::MathHelper::Clamp(this->LerpStrength.X * Celeste::Trigger::GetPositionLerp(player, this->PositionModeX), 0.f, 1.f);
    player->CameraAnchorLerp.Y = Microsoft::Xna::Framework::MathHelper::Clamp(this->LerpStrength.Y * Celeste::Trigger::GetPositionLerp(player, this->PositionModeY), 0.f, 1.f);
    player->CameraAnchorIgnoreX = this->YOnly;
    player->CameraAnchorIgnoreY = this->XOnly;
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
void CameraAdvanceTargetTrigger::OnLeave(System::SharedPtr<Player> player)
{
    Celeste::Trigger::OnLeave(player);
    bool flag = false;
    {
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>::Enumerator> enumerator = System::ExplicitCast<System::Collections::Generic::List<System::SharedPtr<Entity>>::Enumerator>(Celeste::Trigger::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<CameraTargetTrigger> >()->GetEnumerator());
        // Clearing resources under 'using' statement
        System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator});
        // ------------------------------------------
        
        try
        {
            while (enumerator->MoveNext())
            {
                if ((System::ExplicitCast<Celeste::CameraTargetTrigger>(enumerator->get_Current()))->get_PlayerIsInside())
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
    if (!flag)
    {
        {
            System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>::Enumerator> enumerator = System::ExplicitCast<System::Collections::Generic::List<System::SharedPtr<Entity>>::Enumerator>(Celeste::Trigger::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<CameraAdvanceTargetTrigger> >()->GetEnumerator());
            // Clearing resources under 'using' statement
            System::Details::DisposeGuard<1> __dispose_guard_1({ enumerator});
            // ------------------------------------------
            
            try
            {
                while (enumerator->MoveNext())
                {
                    if ((System::ExplicitCast<Celeste::CameraAdvanceTargetTrigger>(enumerator->get_Current()))->get_PlayerIsInside())
                    {
                        flag = true;
                        break;
                    }
                }
            }
            catch(...)
            {
                __dispose_guard_1.SetCurrentException(std::current_exception());
            }
        }
    }
    if (!flag)
    {
        player->CameraAnchorLerp = Microsoft::Xna::Framework::Vector2::get_Zero();
    }
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

CameraAdvanceTargetTrigger::~CameraAdvanceTargetTrigger()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CameraAdvanceTargetTrigger::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Trigger::GetSharedMembers(result);
    
    result.Add("Celeste::CameraAdvanceTargetTrigger::Target", this->Target);
    result.Add("Celeste::CameraAdvanceTargetTrigger::LerpStrength", this->LerpStrength);
    result.Add("Celeste::CameraAdvanceTargetTrigger::PositionModeX", this->PositionModeX);
    result.Add("Celeste::CameraAdvanceTargetTrigger::PositionModeY", this->PositionModeY);
}
#endif

} // namespace Celeste
