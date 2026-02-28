#include "Solid.h"

#include <system/setters_wrap.h>
#include <system/scope_guard.h>
#include <system/details/dispose_guard.h>

#include "TheoCrystal.h"
#include "StaticMover.h"
#include "SolidOnInvinciblePlayer.h"
#include "SaveData.h"
#include "Player.h"
#include "Monocle/VirtualIntegerAxis.h"
#include "Monocle/Tracker.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Scene.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/ComponentList.h"
#include "Monocle/Component.h"
#include "Monocle/Collider.h"
#include "Level.h"
#include "Input.h"
#include "Holdable.h"
#include "Facings.h"
#include "CollisionData.h"
#include "Assists.h"
#include "Actor.h"

namespace Celeste
{
using Collision = System::MulticastDelegate<void(Celeste::CollisionData)>;
} // namespace Celeste


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1178413250u, ::Celeste::Solid, ThisTypeBaseTypesInfo);

System::SharedPtr<System::Collections::Generic::HashSet<System::SharedPtr<Actor>>> Solid::riders = System::MakeObject<System::Collections::Generic::HashSet<System::SharedPtr<Actor>>>();

Solid::Solid(Microsoft::Xna::Framework::Vector2 position, float width, float height, bool safe)
    : Platform(position, safe), AllowStaticMovers(true), EnableAssistModeChecks(true), DisableLightsInside(true)
    , StopPlayerRunIntoAnimation(true), SquishEvenInAssistMode(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Celeste::Platform::set_Collider(System::MakeObject<Monocle::Hitbox>(width, height, 0.f, 0.f));
}

void Solid::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Awake(scene);
    if (this->AllowStaticMovers)
    {
        bool collidable = this->Collidable;
        this->Collidable = true;
        
        {
            auto component_enumerator = (scene->get_Tracker()->GetComponents<System::SharedPtr<StaticMover> >())->GetEnumerator();
            while (component_enumerator->MoveNext())
            {
                auto&& component = component_enumerator->get_Current();
                
                System::SharedPtr<StaticMover> staticMover = System::ExplicitCast<Celeste::StaticMover>(component);
                if (staticMover->IsRiding(System::MakeSharedPtr(this)) && staticMover->Platform == nullptr)
                {
                    this->staticMovers->Add(staticMover);
                    staticMover->Platform = System::MakeSharedPtr(this);
                    if (staticMover->OnAttach != nullptr)
                    {
                        staticMover->OnAttach(System::MakeSharedPtr(this));
                    }
                }
            }
        }
        this->Collidable = collidable;
    }
}

void Solid::Update()
{
    Celeste::Platform::Update();
    Celeste::Platform::MoveH(this->Speed.X * Engine::get_DeltaTime());
    Celeste::Platform::MoveV(this->Speed.Y * Engine::get_DeltaTime());
    if (this->EnableAssistModeChecks && SaveData::Instance != nullptr && SaveData::Instance->Assists.Invincible && Celeste::Platform::get_Components()->Get<System::SharedPtr<SolidOnInvinciblePlayer> >() == nullptr && this->Collidable)
    {
        System::SharedPtr<Player> player = Monocle::Entity::CollideFirst<System::SharedPtr<Player> >();
        System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Celeste::Platform::get_Scene());
        if (player == nullptr && Celeste::Platform::get_Bottom() > (float)level->get_Bounds().get_Bottom())
        {
            player = Monocle::Entity::CollideFirst<System::SharedPtr<Player> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitY());
        }
        if (player != nullptr && player->StateMachine->get_State() != 9 && player->StateMachine->get_State() != 21)
        {
            Monocle::Entity::Add(System::MakeObject<SolidOnInvinciblePlayer>());
            return;
        }
        System::SharedPtr<TheoCrystal> theoCrystal = Monocle::Entity::CollideFirst<System::SharedPtr<TheoCrystal> >();
        if (theoCrystal != nullptr && !theoCrystal->Hold->get_IsHeld())
        {
            Monocle::Entity::Add(System::MakeObject<SolidOnInvinciblePlayer>());
        }
    }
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
bool Solid::HasRider()
{
    {
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>::Enumerator> enumerator = System::ExplicitCast<System::Collections::Generic::List<System::SharedPtr<Entity>>::Enumerator>(Celeste::Platform::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<Actor> >()->GetEnumerator());
        // Clearing resources under 'using' statement
        System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator});
        // ------------------------------------------
        
        try
        {
            while (enumerator->MoveNext())
            {
                if ((System::ExplicitCast<Celeste::Actor>(enumerator->get_Current()))->IsRiding(System::MakeSharedPtr(this)))
                {
                    return true;
                }
            }
        }
        catch(...)
        {
            __dispose_guard_0.SetCurrentException(std::current_exception());
        }
    }
    return false;
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

System::SharedPtr<Player> Solid::GetPlayerRider()
{
    
    {
        auto entity_enumerator = (Celeste::Platform::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<Player> >())->GetEnumerator();
        while (entity_enumerator->MoveNext())
        {
            auto&& entity = entity_enumerator->get_Current();
            
            System::SharedPtr<Player> player = System::ExplicitCast<Celeste::Player>(entity);
            if (player->IsRiding(System::MakeSharedPtr(this)))
            {
                return player;
            }
        }
    }
    return nullptr;
}

bool Solid::HasPlayerRider()
{
    return this->GetPlayerRider() != nullptr;
}

bool Solid::HasPlayerOnTop()
{
    return this->GetPlayerOnTop() != nullptr;
}

System::SharedPtr<Player> Solid::GetPlayerOnTop()
{
    return Monocle::Entity::CollideFirst<System::SharedPtr<Player> >(this->Position - Microsoft::Xna::Framework::Vector2::get_UnitY());
}

bool Solid::HasPlayerClimbing()
{
    return this->GetPlayerClimbing() != nullptr;
}

System::SharedPtr<Player> Solid::GetPlayerClimbing()
{
    
    {
        auto entity_enumerator = (Celeste::Platform::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<Player> >())->GetEnumerator();
        while (entity_enumerator->MoveNext())
        {
            auto&& entity = entity_enumerator->get_Current();
            
            System::SharedPtr<Player> player = System::ExplicitCast<Celeste::Player>(entity);
            if (player->StateMachine->get_State() == 1)
            {
                if (player->Facing == Celeste::Facings::Left && Monocle::Entity::CollideCheck(player, this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX()))
                {
                    return player;
                }
                if (player->Facing == Celeste::Facings::Right && Monocle::Entity::CollideCheck(player, this->Position - Microsoft::Xna::Framework::Vector2::get_UnitX()))
                {
                    return player;
                }
            }
        }
    }
    return nullptr;
}

void Solid::GetRiders()
{
    auto entity_enumerator = (Celeste::Platform::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<Actor> >())->GetEnumerator();
    while (entity_enumerator->MoveNext())
    {
        auto&& entity = entity_enumerator->get_Current();
        
        System::SharedPtr<Actor> actor = System::ExplicitCast<Celeste::Actor>(entity);
        if (actor->IsRiding(System::MakeSharedPtr(this)))
        {
            Solid::riders->TryAdd(actor);
        }
    }
}

void Solid::MoveHExact(int32_t move)
{
    this->GetRiders();
    float right = Celeste::Platform::get_Right();
    float left = Celeste::Platform::get_Left();
    System::SharedPtr<Player> entity = Celeste::Platform::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (entity != nullptr && Input::MoveX->Value == System::Math::Sign(move) && System::Math::Sign(entity->Speed.X) == System::Math::Sign(move) && !Solid::riders->Contains(entity) && Monocle::Entity::CollideCheck(entity, this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)move - Microsoft::Xna::Framework::Vector2::get_UnitY()))
    {
        entity->MoveV(1.f, static_cast<Collision>(nullptr), nullptr);
    }
    System::setter_add_wrap(this, &Platform::get_X, &Platform::set_X, (float)move);
    Celeste::Platform::MoveStaticMovers(Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)move);
    if (this->Collidable)
    {
        auto entity2_enumerator = (Celeste::Platform::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<Actor> >())->GetEnumerator();
        while (entity2_enumerator->MoveNext())
        {
            auto&& entity2 = entity2_enumerator->get_Current();
            
            System::SharedPtr<Actor> actor = System::ExplicitCast<Celeste::Actor>(entity2);
            if (actor->AllowPushing)
            {
                bool collidable = actor->Collidable;
                actor->Collidable = true;
                if (!actor->TreatNaive && Monocle::Entity::CollideCheck(actor, this->Position))
                {
                    int32_t moveH;
                    if (move > 0)
                    {
                        moveH = move - (int32_t)(actor->get_Left() - right);
                    }
                    else
                    {
                        moveH = move - (int32_t)(actor->get_Right() - left);
                    }
                    this->Collidable = false;
                    actor->MoveHExact(moveH, actor->SquishCallback, System::MakeSharedPtr(this));
                    actor->set_LiftSpeed(this->LiftSpeed);
                    this->Collidable = true;
                }
                else if (Solid::riders->Contains(actor))
                {
                    this->Collidable = false;
                    if (actor->TreatNaive)
                    {
                        actor->NaiveMove(Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)move);
                    }
                    else
                    {
                        actor->MoveHExact(move, static_cast<Collision>(nullptr), nullptr);
                    }
                    actor->set_LiftSpeed(this->LiftSpeed);
                    this->Collidable = true;
                }
                actor->Collidable = collidable;
            }
        }
    }
    Solid::riders->Clear();
}

void Solid::MoveVExact(int32_t move)
{
    this->GetRiders();
    float bottom = Celeste::Platform::get_Bottom();
    float top = Celeste::Platform::get_Top();
    System::setter_add_wrap(this, &Platform::get_Y, &Platform::set_Y, (float)move);
    Celeste::Platform::MoveStaticMovers(Microsoft::Xna::Framework::Vector2::get_UnitY() * (float)move);
    if (this->Collidable)
    {
        auto entity_enumerator = (Celeste::Platform::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<Actor> >())->GetEnumerator();
        while (entity_enumerator->MoveNext())
        {
            auto&& entity = entity_enumerator->get_Current();
            
            System::SharedPtr<Actor> actor = System::ExplicitCast<Celeste::Actor>(entity);
            if (actor->AllowPushing)
            {
                bool collidable = actor->Collidable;
                actor->Collidable = true;
                if (!actor->TreatNaive && Monocle::Entity::CollideCheck(actor, this->Position))
                {
                    int32_t moveV;
                    if (move > 0)
                    {
                        moveV = move - (int32_t)(actor->get_Top() - bottom);
                    }
                    else
                    {
                        moveV = move - (int32_t)(actor->get_Bottom() - top);
                    }
                    this->Collidable = false;
                    actor->MoveVExact(moveV, actor->SquishCallback, System::MakeSharedPtr(this));
                    actor->set_LiftSpeed(this->LiftSpeed);
                    this->Collidable = true;
                }
                else if (Solid::riders->Contains(actor))
                {
                    this->Collidable = false;
                    if (actor->TreatNaive)
                    {
                        actor->NaiveMove(Microsoft::Xna::Framework::Vector2::get_UnitY() * (float)move);
                    }
                    else
                    {
                        actor->MoveVExact(move, static_cast<Collision>(nullptr), nullptr);
                    }
                    actor->set_LiftSpeed(this->LiftSpeed);
                    this->Collidable = true;
                }
                actor->Collidable = collidable;
            }
        }
    }
    Solid::riders->Clear();
}

Solid::~Solid()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Solid::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Platform::GetSharedMembers(result);
    
    result.Add("Celeste::Solid::Speed", this->Speed);
}
#endif

} // namespace Celeste
