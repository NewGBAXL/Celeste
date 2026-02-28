#include "JumpThru.h"

#include <system/setters_wrap.h>
#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/details/dispose_guard.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator.h>
#include <system/action.h>

#include "StaticMover.h"
#include "Solid.h"
#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Entity.h"
#include "Monocle/Component.h"
#include "Monocle/Collider.h"
#include "CollisionData.h"
#include "Actor.h"

namespace Celeste
{
using Collision = System::MulticastDelegate<void(Celeste::CollisionData)>;
} // namespace Celeste


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3498817358u, ::Celeste::JumpThru, ThisTypeBaseTypesInfo);

JumpThru::JumpThru(Microsoft::Xna::Framework::Vector2 position, int32_t width, bool safe) : Platform(position, safe)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Celeste::Platform::set_Collider(System::MakeObject<Monocle::Hitbox>((float)width, 5.f, 0.f, 0.f));
}

void JumpThru::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Awake(scene);
    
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
bool JumpThru::HasRider()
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
bool JumpThru::HasPlayerRider()
{
    {
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>::Enumerator> enumerator = System::ExplicitCast<System::Collections::Generic::List<System::SharedPtr<Entity>>::Enumerator>(Celeste::Platform::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<Player> >()->GetEnumerator());
        // Clearing resources under 'using' statement
        System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator});
        // ------------------------------------------
        
        try
        {
            while (enumerator->MoveNext())
            {
                if ((System::ExplicitCast<Celeste::Player>(enumerator->get_Current()))->IsRiding(System::MakeSharedPtr(this)))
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

System::SharedPtr<Player> JumpThru::GetPlayerRider()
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

void JumpThru::MoveHExact(int32_t move)
{
    if (this->Collidable)
    {
        auto entity_enumerator = (Celeste::Platform::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<Actor> >())->GetEnumerator();
        while (entity_enumerator->MoveNext())
        {
            auto&& entity = entity_enumerator->get_Current();
            
            System::SharedPtr<Actor> actor = System::ExplicitCast<Celeste::Actor>(entity);
            if (actor->IsRiding(System::MakeSharedPtr(this)))
            {
                if (actor->TreatNaive)
                {
                    actor->NaiveMove(Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)move);
                }
                else
                {
                    actor->MoveHExact(move, static_cast<Collision>(nullptr), nullptr);
                }
            }
        }
    }
    System::setter_add_wrap(this, &Platform::get_X, &Platform::set_X, (float)move);
    Celeste::Platform::MoveStaticMovers(Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)move);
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
void JumpThru::MoveVExact(int32_t move)
{
    if (this->Collidable)
    {
        if (move < 0)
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
                        System::SharedPtr<Entity> entity = enumerator->get_Current();
                        System::SharedPtr<Actor> actor = System::ExplicitCast<Celeste::Actor>(entity);
                        if (actor->IsRiding(System::MakeSharedPtr(this)))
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
                        else if (!actor->TreatNaive && Monocle::Entity::CollideCheck(actor, this->Position + Microsoft::Xna::Framework::Vector2::get_UnitY() * (float)move) && !Monocle::Entity::CollideCheck(actor))
                        {
                            this->Collidable = false;
                            actor->MoveVExact((int32_t)(Celeste::Platform::get_Top() + (float)move - actor->get_Bottom()), static_cast<Collision>(nullptr), nullptr);
                            actor->set_LiftSpeed(this->LiftSpeed);
                            this->Collidable = true;
                        }
                    }
                    goto IL_190;
                }
                catch(...)
                {
                    __dispose_guard_0.SetCurrentException(std::current_exception());
                }
            }
        }
        
        {
            auto entity2_enumerator = (Celeste::Platform::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<Actor> >())->GetEnumerator();
            while (entity2_enumerator->MoveNext())
            {
                auto&& entity2 = entity2_enumerator->get_Current();
                
                System::SharedPtr<Actor> actor2 = System::ExplicitCast<Celeste::Actor>(entity2);
                if (actor2->IsRiding(System::MakeSharedPtr(this)))
                {
                    this->Collidable = false;
                    if (actor2->TreatNaive)
                    {
                        actor2->NaiveMove(Microsoft::Xna::Framework::Vector2::get_UnitY() * (float)move);
                    }
                    else
                    {
                        actor2->MoveVExact(move, static_cast<Collision>(nullptr), nullptr);
                    }
                    actor2->set_LiftSpeed(this->LiftSpeed);
                    this->Collidable = true;
                }
            }
        }
    }
    IL_190:
    System::setter_add_wrap(this, &Platform::get_Y, &Platform::set_Y, (float)move);
    Celeste::Platform::MoveStaticMovers(Microsoft::Xna::Framework::Vector2::get_UnitY() * (float)move);
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

JumpThru::~JumpThru()
{
}

} // namespace Celeste
