#include "RidgeGate.h"

#include <system/string.h>
#include <system/scope_guard.h>
#include <system/details/lambda_capture_holder.h>
#include <system/collections/ienumerator_ng.h>
#include <functional>

#include "Player.h"
#include "Monocle/Tween.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Entity.h"
#include "Monocle/Ease.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Atlas.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(696862861u, ::Celeste::RidgeGate, ThisTypeBaseTypesInfo);

RidgeGate::RidgeGate(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : RidgeGate(data->Position + offset, (float)data->Width, (float)data->Height, data->FirstNodeNullable(System::Nullable<Microsoft::Xna::Framework::Vector2>(offset)), data->Bool(u"ridge", true))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
}

RidgeGate::RidgeGate(Microsoft::Xna::Framework::Vector2 position, float width, float height, System::Nullable<Microsoft::Xna::Framework::Vector2> node, bool ridgeImage /* = true*/)
    : Solid(position, width, height, true)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->node = node;
    Monocle::Entity::Add(System::MakeObject<Image>(GFX::Game->idx_get(ridgeImage ? System::String(u"objects/ridgeGate") : System::String(u"objects/farewellGate"))));
}

void RidgeGate::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::Solid::Awake(scene);
    if (this->node != nullptr && Monocle::Entity::CollideCheck<System::SharedPtr<Player> >())
    {
        this->Visible = (this->Collidable = false);
        Microsoft::Xna::Framework::Vector2 position = this->Position;
        this->Position = this->node.get_Value();
        Monocle::Entity::Add(System::MakeObject<Coroutine>(this->EnterSequence(position), true));
    }
}

System::SharedPtr<System::Collections::IEnumerator> RidgeGate::EnterSequence(Microsoft::Xna::Framework::Vector2 moveTo)
{
    System::Details::LambdaCaptureHolder<Microsoft::Xna::Framework::Vector2> _lch_moveTo = moveTo;
    Microsoft::Xna::Framework::Vector2& _moveTo = _lch_moveTo.GetCapture();
    this->Visible = (this->Collidable = true);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    Audio::Play(u"event:/game/04_cliffside/stone_blockade", this->Position);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    System::Details::LambdaCaptureHolder<Microsoft::Xna::Framework::Vector2> _lch_start = this->Position;
    Microsoft::Xna::Framework::Vector2 &start = _lch_start.GetCapture();
    System::SharedPtr<Tween> tween = Tween::Create(Monocle::Tween::TweenMode::Oneshot, Ease::CubeOut, 1.f, true);
    auto self = System::SharedPtr<RidgeGate>(this);
    // TO DO: The lambda expression captures this by the strong reference, and is assigned to the class field or property
    tween->OnUpdate = System::Action<System::SharedPtr<Tween>>(static_cast<std::function<void(System::SharedPtr<Tween> t)>>([_lch_start, &start, _lch_moveTo, &_moveTo, self](System::SharedPtr<Tween> t) -> void
    {
        self->MoveTo(Microsoft::Xna::Framework::Vector2::Lerp(start, _moveTo, t->get_Eased()));
    })).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("start", start).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("_moveTo", _moveTo).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("self", self);
    Monocle::Entity::Add(tween);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

RidgeGate::~RidgeGate()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void RidgeGate::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Solid::GetSharedMembers(result);
    
    result.Add("Celeste::RidgeGate::node", this->node);
}
#endif

} // namespace Celeste
