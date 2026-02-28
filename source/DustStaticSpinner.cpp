#include "DustStaticSpinner.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/math.h>
#include <system/func.h>
#include <system/array.h>

#include "StaticMover.h"
#include "Solid.h"
#include "PlayerDeadBody.h"
#include "PlayerCollider.h"
#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/Hitbox.h"
#include "Monocle/ColliderList.h"
#include "Monocle/Collider.h"
#include "Monocle/Circle.h"
#include "Monocle/Calc.h"
#include "LedgeBlocker.h"
#include "HoldableCollider.h"
#include "Holdable.h"
#include "EntityData.h"
#include "DustGraphic.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2975087408u, ::Celeste::DustStaticSpinner, ThisTypeBaseTypesInfo);

System::SharedPtr<Monocle::ParticleType> DustStaticSpinner::P_Move;
const float DustStaticSpinner::ParticleInterval = 0.02f;

DustStaticSpinner::DustStaticSpinner(Microsoft::Xna::Framework::Vector2 position, bool attachToSolid, bool ignoreSolids /* = false*/)
    : Entity(position)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->offset = Calc::NextFloat(Calc::Random);
    
    Monocle::Entity::set_Collider(System::MakeObject<ColliderList>(System::MakeArray<System::SharedPtr<Monocle::Collider>>({System::MakeObject<Circle>(6.f, 0.f, 0.f), System::MakeObject<Hitbox>(16.f, 4.f, -8.f, -3.f)})));
    Monocle::Entity::Add(System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&DustStaticSpinner::OnPlayer, this)), nullptr, nullptr));
    Monocle::Entity::Add(System::MakeObject<HoldableCollider>(static_cast<System::Action<System::SharedPtr<Holdable>>>(System::Delegate<void(System::SharedPtr<Holdable>)>(&DustStaticSpinner::OnHoldable, this)), nullptr));
    Monocle::Entity::Add(System::MakeObject<LedgeBlocker>(static_cast<System::Func<System::SharedPtr<Player>, bool>>(nullptr)));
    Monocle::Entity::Add(this->Sprite = System::MakeObject<DustGraphic>(ignoreSolids, true, true));
    Monocle::Entity::set_Depth(-50);
    if (attachToSolid)
    {
        Monocle::Entity::Add([&]{ auto tmp_0 = System::MakeObject<StaticMover>(); tmp_0->OnShake = System::Delegate<void(Microsoft::Xna::Framework::Vector2)>(&DustStaticSpinner::OnShake, this); tmp_0->SolidChecker = System::Delegate<bool(System::SharedPtr<Solid>)>(&DustStaticSpinner::IsRiding, this); return tmp_0; }());
    }
}

DustStaticSpinner::DustStaticSpinner(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : DustStaticSpinner(data->Position + offset, data->Bool(u"attachToSolid", false), false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
}

void DustStaticSpinner::ForceInstantiate()
{
    this->Sprite->AddDustNodesIfInCamera();
}

void DustStaticSpinner::Update()
{
    Monocle::Entity::Update();
    if (Monocle::Entity::get_Scene()->OnInterval(0.05f, this->offset) && this->Sprite->get_Estableshed())
    {
        System::SharedPtr<Player> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        if (entity != nullptr)
        {
            this->Collidable = (System::Math::Abs(entity->get_X() - Monocle::Entity::get_X()) < 128.f && System::Math::Abs(entity->get_Y() - Monocle::Entity::get_Y()) < 128.f);
        }
    }
}

void DustStaticSpinner::OnShake(Microsoft::Xna::Framework::Vector2 pos)
{
    this->Sprite->Position = pos;
}

bool DustStaticSpinner::IsRiding(System::SharedPtr<Solid> solid)
{
    return Monocle::Entity::CollideCheck(solid);
}

void DustStaticSpinner::OnPlayer(System::SharedPtr<Player> player)
{
    player->Die(Calc::SafeNormalize((player->Position - this->Position)), false, true);
    this->Sprite->OnHitPlayer();
}

void DustStaticSpinner::OnHoldable(System::SharedPtr<Holdable> h)
{
    h->HitSpinner(System::MakeSharedPtr(this));
}

DustStaticSpinner::~DustStaticSpinner()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void DustStaticSpinner::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::DustStaticSpinner::Sprite", this->Sprite);
}
#endif

} // namespace Celeste
