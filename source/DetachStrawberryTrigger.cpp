#include "DetachStrawberryTrigger.h"

#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/details/lambda_capture_holder.h>
#include <system/delegate.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator_ng.h>
#include <system/array.h>
#include <system/action.h>
#include <functional>
#include <cstdint>

#include "Tags.h"
#include "Strawberry.h"
#include "Player.h"
#include "Monocle/SimpleCurve.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Coroutine.h"
#include "Monocle/BitTag.h"
#include "Leader.h"
#include "Follower.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(145922093u, ::Celeste::DetachStrawberryTrigger, ThisTypeBaseTypesInfo);

DetachStrawberryTrigger::DetachStrawberryTrigger(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Trigger(data, offset), Global(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    System::ArrayPtr<Microsoft::Xna::Framework::Vector2> array = data->NodesOffset(offset);
    if (array->get_Length() != 0)
    {
        this->Target = array[0];
    }
    this->Global = data->Bool(u"global", true);
}

void DetachStrawberryTrigger::OnEnter(System::SharedPtr<Player> player)
{
    Celeste::Trigger::OnEnter(player);
    for (int32_t i = player->Leader->Followers->get_Count() - 1; i >= 0; i--)
    {
        if (System::ObjectExt::Is<Strawberry>(player->Leader->Followers->idx_get(i)->get_Entity()))
        {
            Monocle::Entity::Add(System::MakeObject<Coroutine>(this->DetatchFollower(player->Leader->Followers->idx_get(i)), true));
        }
    }
}

System::SharedPtr<System::Collections::IEnumerator> DetachStrawberryTrigger::DetatchFollower(System::SharedPtr<Follower> follower)
{
    System::SharedPtr<Leader> leader = follower->Leader;
    System::Details::LambdaCaptureHolder<System::SharedPtr<Entity>> _lch_entity = follower->get_Entity();
    System::SharedPtr<Entity> &entity = _lch_entity.GetCapture();
    float num = (entity->Position - this->Target).Length();
    float time = num / 200.f;
    System::SharedPtr<Strawberry> strawberry = System::AsCast<Celeste::Strawberry>(entity);
    if (strawberry != nullptr)
    {
        strawberry->ReturnHomeWhenLost = false;
    }
    leader->LoseFollower(follower);
    entity->Active = false;
    entity->Collidable = false;
    if (this->Global)
    {
        entity->AddTag(BitTag::to_Int32(Tags::Global));
        follower->OnGainLeader = System::Action<>(System::ExplicitCast<System::Action<>>(System::Delegate::Combine(follower->OnGainLeader, System::Action<>(static_cast<std::function<void()>>([_lch_entity, &entity]() -> void
        {
            entity->RemoveTag(BitTag::to_Int32(Tags::Global));
        }))))).template AddHeldVariable<System::Action<>>("entity", entity);
    }
    else
    {
        entity->AddTag(BitTag::to_Int32(Tags::Persistent));
    }
    Audio::Play(u"event:/new_content/game/10_farewell/strawberry_gold_detach", entity->Position);
    Microsoft::Xna::Framework::Vector2 position = entity->Position;
    SimpleCurve curve(position, this->Target, position + (this->Target - position) * 0.5f + Microsoft::Xna::Framework::Vector2(0.f, -64.f));
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() / time)
    {
        entity->Position = curve.GetPoint(Ease::CubeInOut(p));
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    entity->Active = true;
    entity->Collidable = true;
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

DetachStrawberryTrigger::~DetachStrawberryTrigger()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void DetachStrawberryTrigger::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Trigger::GetSharedMembers(result);
    
    result.Add("Celeste::DetachStrawberryTrigger::Target", this->Target);
}
#endif

} // namespace Celeste
