#include "Spring.h"

#include <system/scope_guard.h>
#include <system/exceptions.h>
#include <functional>

#include "StaticMover.h"
#include "Solid.h"
#include "Seeker.h"
#include "PufferCollider.h"
#include "Puffer.h"
#include "PlayerCollider.h"
#include "Player.h"
#include "Monocle/Wiggler.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Sprite.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Collider.h"
#include "Monocle/Atlas.h"
#include "JumpThru.h"
#include "HoldableCollider.h"
#include "Holdable.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3438169622u, ::Celeste::Spring, ThisTypeBaseTypesInfo);

void Spring::_anonymous_method_0(System::SharedPtr<Spring> self, System::SharedPtr<Platform> p)
{
    Monocle::Entity::set_Depth(p->get_Depth() + 1);
}

void Spring::_anonymous_method_1(System::SharedPtr<Spring> self, float v)
{
    this->sprite->Scale.Y = 1.f + v * 0.2f;
}

Spring::Spring(Microsoft::Xna::Framework::Vector2 position, Spring::Orientations orientation, bool playerCanUse)
    : Entity(position), Orientation(((Celeste::Spring::Orientations)0))
    , DisabledColor(Microsoft::Xna::Framework::Color::get_White()), VisibleWhenDisabled(false), playerCanUse(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Orientation = orientation;
    this->playerCanUse = playerCanUse;
    Monocle::Entity::Add(System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&Spring::OnCollide, this)), nullptr, nullptr));
    Monocle::Entity::Add(System::MakeObject<HoldableCollider>(static_cast<System::Action<System::SharedPtr<Holdable>>>(System::Delegate<void(System::SharedPtr<Holdable>)>(&Spring::OnHoldable, this)), nullptr));
    System::SharedPtr<PufferCollider> pufferCollider = System::MakeObject<PufferCollider>(static_cast<System::Action<System::SharedPtr<Puffer>>>(System::Delegate<void(System::SharedPtr<Puffer>)>(&Spring::OnPuffer, this)), nullptr);
    Monocle::Entity::Add(pufferCollider);
    Monocle::Entity::Add(this->sprite = System::MakeObject<Sprite>(GFX::Game, u"objects/spring/"));
    this->sprite->Add(u"idle", u"", 0.f, System::MakeArray<int32_t>(1, 0));
    this->sprite->Add(u"bounce", u"", 0.07f, u"idle", System::MakeArray<int32_t>({0, 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 3, 4, 5}));
    this->sprite->Add(u"disabled", u"white", 0.07f);
    this->sprite->Play(u"idle", false, false);
    this->sprite->Origin.X = this->sprite->get_Width() / 2.f;
    this->sprite->Origin.Y = this->sprite->get_Height();
    Monocle::Entity::set_Depth(-8501);
    this->staticMover = System::MakeObject<StaticMover>();
    this->staticMover->OnAttach = std::bind(&Spring::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1);
    if (orientation == Celeste::Spring::Orientations::Floor)
    {
        auto self = System::SharedPtr<Spring>(this);
        // TO DO: The lambda expression captures this by the strong reference, and is assigned to the class field or property
        this->staticMover->SolidChecker = System::Func<System::SharedPtr<Solid>, bool>((static_cast<std::function<bool(System::SharedPtr<Solid> s)>>([self](System::SharedPtr<Solid> s) -> bool
        {
            return Monocle::Entity::CollideCheck(s, self->Position + Microsoft::Xna::Framework::Vector2::get_UnitY());
        }))).template AddHeldVariable<System::Func<System::SharedPtr<Solid>, bool>>("self", self);
        // TO DO: The lambda expression captures this by the strong reference, and is assigned to the class field or property
        this->staticMover->JumpThruChecker = System::Func<System::SharedPtr<JumpThru>, bool>((static_cast<std::function<bool(System::SharedPtr<JumpThru> jt)>>([self](System::SharedPtr<JumpThru> jt) -> bool
        {
            return Monocle::Entity::CollideCheck(jt, self->Position + Microsoft::Xna::Framework::Vector2::get_UnitY());
        }))).template AddHeldVariable<System::Func<System::SharedPtr<JumpThru>, bool>>("self", self);
        Monocle::Entity::Add(this->staticMover);
    }
    else if (orientation == Celeste::Spring::Orientations::WallLeft)
    {
        auto self = System::SharedPtr<Spring>(this);
        // TO DO: The lambda expression captures this by the strong reference, and is assigned to the class field or property
        this->staticMover->SolidChecker = System::Func<System::SharedPtr<Solid>, bool>((static_cast<std::function<bool(System::SharedPtr<Solid> s)>>([self](System::SharedPtr<Solid> s) -> bool
        {
            return Monocle::Entity::CollideCheck(s, self->Position - Microsoft::Xna::Framework::Vector2::get_UnitX());
        }))).template AddHeldVariable<System::Func<System::SharedPtr<Solid>, bool>>("self", self);
        // TO DO: The lambda expression captures this by the strong reference, and is assigned to the class field or property
        this->staticMover->JumpThruChecker = System::Func<System::SharedPtr<JumpThru>, bool>((static_cast<std::function<bool(System::SharedPtr<JumpThru> jt)>>([self](System::SharedPtr<JumpThru> jt) -> bool
        {
            return Monocle::Entity::CollideCheck(jt, self->Position - Microsoft::Xna::Framework::Vector2::get_UnitX());
        }))).template AddHeldVariable<System::Func<System::SharedPtr<JumpThru>, bool>>("self", self);
        Monocle::Entity::Add(this->staticMover);
    }
    else if (orientation == Celeste::Spring::Orientations::WallRight)
    {
        auto self = System::SharedPtr<Spring>(this);
        // TO DO: The lambda expression captures this by the strong reference, and is assigned to the class field or property
        this->staticMover->SolidChecker = System::Func<System::SharedPtr<Solid>, bool>((static_cast<std::function<bool(System::SharedPtr<Solid> s)>>([self](System::SharedPtr<Solid> s) -> bool
        {
            return Monocle::Entity::CollideCheck(s, self->Position + Microsoft::Xna::Framework::Vector2::get_UnitX());
        }))).template AddHeldVariable<System::Func<System::SharedPtr<Solid>, bool>>("self", self);
        // TO DO: The lambda expression captures this by the strong reference, and is assigned to the class field or property
        this->staticMover->JumpThruChecker = System::Func<System::SharedPtr<JumpThru>, bool>((static_cast<std::function<bool(System::SharedPtr<JumpThru> jt)>>([self](System::SharedPtr<JumpThru> jt) -> bool
        {
            return Monocle::Entity::CollideCheck(jt, self->Position + Microsoft::Xna::Framework::Vector2::get_UnitX());
        }))).template AddHeldVariable<System::Func<System::SharedPtr<JumpThru>, bool>>("self", self);
        Monocle::Entity::Add(this->staticMover);
    }
    Monocle::Entity::Add(this->wiggler = Wiggler::Create(1.f, 4.f, static_cast<System::Action<float>>(std::bind(&Spring::_anonymous_method_1, this, System::MakeSharedPtr(this), std::placeholders::_1)), false, false));
    if (orientation == Celeste::Spring::Orientations::Floor)
    {
        Monocle::Entity::set_Collider(System::MakeObject<Hitbox>(16.f, 6.f, -8.f, -6.f));
        pufferCollider->Collider = System::MakeObject<Hitbox>(16.f, 10.f, -8.f, -10.f);
    }
    else if (orientation == Celeste::Spring::Orientations::WallLeft)
    {
        Monocle::Entity::set_Collider(System::MakeObject<Hitbox>(6.f, 16.f, 0.f, -8.f));
        pufferCollider->Collider = System::MakeObject<Hitbox>(12.f, 16.f, 0.f, -8.f);
        this->sprite->Rotation = 1.5707964f;
    }
    else
    {
        if (orientation != Celeste::Spring::Orientations::WallRight)
        {
            throw System::Exception(u"Orientation not supported!");
        }
        Monocle::Entity::set_Collider(System::MakeObject<Hitbox>(6.f, 16.f, -6.f, -8.f));
        pufferCollider->Collider = System::MakeObject<Hitbox>(12.f, 16.f, -12.f, -8.f);
        this->sprite->Rotation = -1.5707964f;
    }
    this->staticMover->OnEnable = System::Delegate<void()>(&Spring::OnEnable, this);
    this->staticMover->OnDisable = System::Delegate<void()>(&Spring::OnDisable, this);
}

Spring::Spring(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset, Spring::Orientations orientation)
    : Spring(data->Position + offset, orientation, data->Bool(u"playerCanUse", true))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
}

void Spring::OnEnable()
{
    this->Visible = (this->Collidable = true);
    this->sprite->Color = Microsoft::Xna::Framework::Color::get_White();
    this->sprite->Play(u"idle", false, false);
}

void Spring::OnDisable()
{
    this->Collidable = false;
    if (this->VisibleWhenDisabled)
    {
        this->sprite->Play(u"disabled", false, false);
        this->sprite->Color = this->DisabledColor;
        return;
    }
    this->Visible = false;
}

void Spring::OnCollide(System::SharedPtr<Player> player)
{
    if (player->StateMachine->get_State() == 9 || !this->playerCanUse)
    {
        return;
    }
    if (this->Orientation == Celeste::Spring::Orientations::Floor)
    {
        if (player->Speed.Y >= 0.f)
        {
            this->BounceAnimate();
            player->SuperBounce(Monocle::Entity::get_Top());
            return;
        }
    }
    else if (this->Orientation == Celeste::Spring::Orientations::WallLeft)
    {
        if (player->SideBounce(1, Monocle::Entity::get_Right(), Monocle::Entity::get_CenterY()))
        {
            this->BounceAnimate();
            return;
        }
    }
    else
    {
        if (this->Orientation != Celeste::Spring::Orientations::WallRight)
        {
            throw System::Exception(u"Orientation not supported!");
        }
        if (player->SideBounce(-1, Monocle::Entity::get_Left(), Monocle::Entity::get_CenterY()))
        {
            this->BounceAnimate();
            return;
        }
    }
}

void Spring::BounceAnimate()
{
    Audio::Play(u"event:/game/general/spring", Monocle::Entity::get_BottomCenter());
    this->staticMover->TriggerPlatform();
    this->sprite->Play(u"bounce", true, false);
    this->wiggler->Start();
}

void Spring::OnHoldable(System::SharedPtr<Holdable> h)
{
    if (h->HitSpring(System::MakeSharedPtr(this)))
    {
        this->BounceAnimate();
    }
}

void Spring::OnPuffer(System::SharedPtr<Puffer> p)
{
    if (p->HitSpring(System::MakeSharedPtr(this)))
    {
        this->BounceAnimate();
    }
}

void Spring::OnSeeker(System::SharedPtr<Seeker> seeker)
{
    if (seeker->Speed.Y >= -120.f)
    {
        this->BounceAnimate();
        seeker->HitSpring();
    }
}

void Spring::Render()
{
    if (this->Collidable)
    {
        this->sprite->DrawOutline(1);
    }
    Monocle::Entity::Render();
}

Spring::~Spring()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Spring::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::Spring::Orientation", this->Orientation);
    result.Add("Celeste::Spring::DisabledColor", this->DisabledColor);
    result.Add("Celeste::Spring::sprite", this->sprite);
    result.Add("Celeste::Spring::wiggler", this->wiggler);
    result.Add("Celeste::Spring::staticMover", this->staticMover);
}
#endif

} // namespace Celeste
