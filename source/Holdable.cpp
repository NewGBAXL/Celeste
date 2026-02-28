#include "Holdable.h"

#include <system/setters_wrap.h>
#include <system/object_ext.h>
#include <system/math.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator.h>

#include "Solid.h"
#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/Engine.h"
#include "Monocle/Collider.h"
#include "Monocle/Camera.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2583962274u, ::Celeste::Holdable, ThisTypeBaseTypesInfo);

System::SharedPtr<Player> Holdable::get_Holder()
{
    return pr_Holder;
}

void Holdable::set_Holder(System::SharedPtr<Player> value)
{
    pr_Holder = value;
}

bool Holdable::get_IsHeld()
{
    return this->get_Holder() != nullptr;
}

bool Holdable::get_ShouldHaveGravity()
{
    return this->gravityTimer <= 0.f;
}

Holdable::Holdable(float cannotHoldDelay /* = 0.1f*/) : Component(true, false), SlowRun(true), SlowFall(false)
    , cannotHoldDelay(0), gravityTimer(0), cannotHoldTimer(0), idleDepth(0)
{
    this->cannotHoldDelay = cannotHoldDelay;
}

bool Holdable::Check(System::SharedPtr<Player> player)
{
    System::SharedPtr<Collider> collider = Monocle::Component::get_Entity()->get_Collider();
    if (this->PickupCollider != nullptr)
    {
        Monocle::Component::get_Entity()->set_Collider(this->PickupCollider);
    }
    bool result = player->CollideCheck(Monocle::Component::get_Entity());
    Monocle::Component::get_Entity()->set_Collider(collider);
    return result;
}

void Holdable::Added(System::SharedPtr<Monocle::Entity> entity)
{
    Monocle::Component::Added(entity);
    this->startPos = Monocle::Component::get_Entity()->Position;
}

void Holdable::EntityRemoved(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Component::EntityRemoved(scene);
    if (this->get_Holder() != nullptr && this->get_Holder() != nullptr)
    {
        this->get_Holder()->set_Holding(nullptr);
    }
}

bool Holdable::Pickup(System::SharedPtr<Player> player)
{
    if (this->cannotHoldTimer > 0.f || Monocle::Component::get_Scene() == nullptr || Monocle::Component::get_Entity()->get_Scene() == nullptr)
    {
        return false;
    }
    this->idleDepth = Monocle::Component::get_Entity()->get_Depth();
    Monocle::Component::get_Entity()->set_Depth(player->get_Depth() - 1);
    Monocle::Component::get_Entity()->Visible = true;
    this->set_Holder(player);
    if (this->OnPickup != nullptr)
    {
        this->OnPickup();
    }
    return true;
}

void Holdable::Carry(Microsoft::Xna::Framework::Vector2 position)
{
    if (this->OnCarry != nullptr)
    {
        this->OnCarry(position);
        return;
    }
    Monocle::Component::get_Entity()->Position = position;
}

void Holdable::Release(Microsoft::Xna::Framework::Vector2 force)
{
    if (Monocle::Component::get_Entity()->CollideCheck<System::SharedPtr<Solid> >())
    {
        if (force.X != 0.f)
        {
            bool flag = false;
            int32_t num = System::Math::Sign(force.X);
            int32_t num2 = 0;
            while (!flag && num2++ < 10)
            {
                if (!Monocle::Component::get_Entity()->CollideCheck<System::SharedPtr<Solid> >(Monocle::Component::get_Entity()->Position + (float)(num * num2) * Microsoft::Xna::Framework::Vector2::get_UnitX()))
                {
                    flag = true;
                }
            }
            if (flag)
            {
                System::setter_add_wrap(static_cast<Monocle::Entity*>(Monocle::Component::get_Entity().GetPointer()), &Monocle::Entity::get_X, &Monocle::Entity::set_X, (float)(num * num2));
            }
        }
        while (Monocle::Component::get_Entity()->CollideCheck<System::SharedPtr<Solid> >())
        {
            Monocle::Component::get_Entity()->Position += Microsoft::Xna::Framework::Vector2::get_UnitY();
        }
    }
    Monocle::Component::get_Entity()->set_Depth(this->idleDepth);
    this->set_Holder(nullptr);
    this->gravityTimer = 0.1f;
    this->cannotHoldTimer = this->cannotHoldDelay;
    if (this->OnRelease != nullptr)
    {
        this->OnRelease(force);
    }
}

void Holdable::Update()
{
    Monocle::Component::Update();
    if (this->cannotHoldTimer > 0.f)
    {
        this->cannotHoldTimer -= Engine::get_DeltaTime();
    }
    if (this->gravityTimer > 0.f)
    {
        this->gravityTimer -= Engine::get_DeltaTime();
    }
}

void Holdable::CheckAgainstColliders()
{
    auto component_enumerator = (Monocle::Component::get_Scene()->get_Tracker()->GetComponents<System::SharedPtr<HoldableCollider> >())->GetEnumerator();
    while (component_enumerator->MoveNext())
    {
        auto&& component = component_enumerator->get_Current();
        
        System::SharedPtr<HoldableCollider> holdableCollider = System::ExplicitCast<Celeste::HoldableCollider>(component);
        if (holdableCollider->Check(System::MakeSharedPtr(this)))
        {
            holdableCollider->OnCollide(System::MakeSharedPtr(this));
        }
    }
}

void Holdable::DebugRender(System::SharedPtr<Monocle::Camera> camera)
{
    Monocle::Component::DebugRender(camera);
    if (this->PickupCollider != nullptr)
    {
        System::SharedPtr<Collider> collider = Monocle::Component::get_Entity()->get_Collider();
        Monocle::Component::get_Entity()->set_Collider(this->PickupCollider);
        Monocle::Component::get_Entity()->get_Collider()->Render(camera, Microsoft::Xna::Framework::Color::get_Pink());
        Monocle::Component::get_Entity()->set_Collider(collider);
    }
}

bool Holdable::Dangerous(System::SharedPtr<HoldableCollider> hc)
{
    return this->DangerousCheck != nullptr && this->DangerousCheck(hc);
}

void Holdable::HitSeeker(System::SharedPtr<Seeker> seeker)
{
    if (this->OnHitSeeker != nullptr)
    {
        this->OnHitSeeker(seeker);
    }
}

void Holdable::Swat(System::SharedPtr<HoldableCollider> hc, int32_t dir)
{
    if (this->OnSwat != nullptr)
    {
        this->OnSwat(hc, dir);
    }
}

bool Holdable::HitSpring(System::SharedPtr<Spring> spring)
{
    return this->OnHitSpring != nullptr && this->OnHitSpring(spring);
}

void Holdable::HitSpinner(System::SharedPtr<Monocle::Entity> spinner)
{
    if (this->OnHitSpinner != nullptr)
    {
        this->OnHitSpinner(spinner);
    }
}

Microsoft::Xna::Framework::Vector2 Holdable::GetSpeed()
{
    if (this->SpeedGetter != nullptr)
    {
        return this->SpeedGetter();
    }
    return Microsoft::Xna::Framework::Vector2::get_Zero();
}

Holdable::~Holdable()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Holdable::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Component::GetSharedMembers(result);
    
    result.Add("Celeste::Holdable::PickupCollider", this->PickupCollider);
    result.Add("Celeste::Holdable::OnPickup", this->OnPickup);
    result.Add("Celeste::Holdable::OnCarry", this->OnCarry);
    result.Add("Celeste::Holdable::OnRelease", this->OnRelease);
    result.Add("Celeste::Holdable::DangerousCheck", this->DangerousCheck);
    result.Add("Celeste::Holdable::OnHitSeeker", this->OnHitSeeker);
    result.Add("Celeste::Holdable::OnSwat", this->OnSwat);
    result.Add("Celeste::Holdable::OnHitSpring", this->OnHitSpring);
    result.Add("Celeste::Holdable::OnHitSpinner", this->OnHitSpinner);
    result.Add("Celeste::Holdable::SpeedGetter", this->SpeedGetter);
    result.Add("Celeste::Holdable::pr_Holder", this->pr_Holder);
    result.Add("Celeste::Holdable::startPos", this->startPos);
}
#endif

} // namespace Celeste
