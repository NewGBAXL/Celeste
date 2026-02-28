#include "DashSwitch.h"

#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/multicast_delegate.h>
#include <system/math.h>
#include <system/details/dispose_guard.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator.h>
#include <cstdint>

#include "TempleMirrorPortal.h"
#include "TempleGate.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "Player.h"
#include "Platform.h"
#include "Monocle/Tracker.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/EntityList.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Collider.h"
#include "Monocle/Calc.h"
#include "Level.h"
#include "Input.h"
#include "Holdable.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "DashCollisionResults.h"
#include "Audio.h"

namespace Celeste
{
using DashCollision = System::MulticastDelegate<Celeste::DashCollisionResults(System::SharedPtr<Celeste::Player>, Microsoft::Xna::Framework::Vector2)>;
} // namespace Celeste


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(996483983u, ::Celeste::DashSwitch, ThisTypeBaseTypesInfo);

System::SharedPtr<Monocle::ParticleType> DashSwitch::P_PressA;
System::SharedPtr<Monocle::ParticleType> DashSwitch::P_PressB;
System::SharedPtr<Monocle::ParticleType> DashSwitch::P_PressAMirror;
System::SharedPtr<Monocle::ParticleType> DashSwitch::P_PressBMirror;

System::String DashSwitch::get_FlagName()
{
    return DashSwitch::GetFlagName(this->id);
}

DashSwitch::DashSwitch(Microsoft::Xna::Framework::Vector2 position, DashSwitch::Sides side, bool persistent, bool allGates, EntityID id, System::String spriteName)
    : Solid(position, 0.f, 0.f, true), side(((Celeste::DashSwitch::Sides)0)), pressed(false), speedY(0), startY(0)
    , persistent(false), mirrorMode(false), playerWasOn(false), allGates(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->side = side;
    this->persistent = persistent;
    this->allGates = allGates;
    this->id = id;
    this->mirrorMode = (spriteName != u"default");
    Monocle::Entity::Add(this->sprite = GFX::SpriteBank->Create(System::String(u"dashSwitch_") + spriteName));
    this->sprite->Play(u"idle", false, false);
    if (side == Celeste::DashSwitch::Sides::Up || side == Celeste::DashSwitch::Sides::Down)
    {
        Celeste::Solid::get_Collider()->set_Width(16.f);
        Celeste::Solid::get_Collider()->set_Height(8.f);
    }
    else
    {
        Celeste::Solid::get_Collider()->set_Width(8.f);
        Celeste::Solid::get_Collider()->set_Height(16.f);
    }
    switch (side)
    {
        case Celeste::DashSwitch::Sides::Up:
            this->sprite->Position = Microsoft::Xna::Framework::Vector2(8.f, 0.f);
            this->sprite->Rotation = -1.5707964f;
            this->pressedTarget = this->Position + Microsoft::Xna::Framework::Vector2::get_UnitY() * -8.f;
            this->pressDirection = -Microsoft::Xna::Framework::Vector2::get_UnitY();
            break;
        
        case Celeste::DashSwitch::Sides::Down:
            this->sprite->Position = Microsoft::Xna::Framework::Vector2(8.f, 8.f);
            this->sprite->Rotation = 1.5707964f;
            this->pressedTarget = this->Position + Microsoft::Xna::Framework::Vector2::get_UnitY() * 8.f;
            this->pressDirection = Microsoft::Xna::Framework::Vector2::get_UnitY();
            this->startY = Celeste::Solid::get_Y();
            break;
        
        case Celeste::DashSwitch::Sides::Left:
            this->sprite->Position = Microsoft::Xna::Framework::Vector2(0.f, 8.f);
            this->sprite->Rotation = 3.1415927f;
            this->pressedTarget = this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX() * -8.f;
            this->pressDirection = -Microsoft::Xna::Framework::Vector2::get_UnitX();
            break;
        
        case Celeste::DashSwitch::Sides::Right:
            this->sprite->Position = Microsoft::Xna::Framework::Vector2(8.f, 8.f);
            this->sprite->Rotation = 0.f;
            this->pressedTarget = this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX() * 8.f;
            this->pressDirection = Microsoft::Xna::Framework::Vector2::get_UnitX();
            break;
        
    }
    this->OnDashCollide = System::Delegate<DashCollisionResults(System::SharedPtr<Player>, Microsoft::Xna::Framework::Vector2)>(&DashSwitch::OnDashed, this);
}

System::SharedPtr<DashSwitch> DashSwitch::Create(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset, EntityID id)
{
    Microsoft::Xna::Framework::Vector2 position = data->Position + offset;
    bool flag = data->Bool(u"persistent", false);
    bool flag2 = data->Bool(u"allGates", false);
    System::String spriteName = data->Attr(u"sprite", u"default");
    if (System::ObjectExt::Equals(data->Name, u"dashSwitchH"))
    {
        if (data->Bool(u"leftSide", false))
        {
            return System::MakeObject<DashSwitch>(position, Celeste::DashSwitch::Sides::Left, flag, flag2, id, spriteName);
        }
        return System::MakeObject<DashSwitch>(position, Celeste::DashSwitch::Sides::Right, flag, flag2, id, spriteName);
    }
    else
    {
        if (data->Bool(u"ceiling", false))
        {
            return System::MakeObject<DashSwitch>(position, Celeste::DashSwitch::Sides::Up, flag, flag2, id, spriteName);
        }
        return System::MakeObject<DashSwitch>(position, Celeste::DashSwitch::Sides::Down, flag, flag2, id, spriteName);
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
void DashSwitch::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::Solid::Awake(scene);
    if (this->persistent && Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Session->GetFlag(this->get_FlagName()))
    {
        this->sprite->Play(u"pushed", false, false);
        this->Position = this->pressedTarget - this->pressDirection * 2.f;
        this->pressed = true;
        this->Collidable = false;
        if (this->allGates)
        {
            {
                System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>::Enumerator> enumerator = System::ExplicitCast<System::Collections::Generic::List<System::SharedPtr<Entity>>::Enumerator>(Celeste::Solid::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<TempleGate> >()->GetEnumerator());
                // Clearing resources under 'using' statement
                System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator});
                // ------------------------------------------
                
                try
                {
                    while (enumerator->MoveNext())
                    {
                        System::SharedPtr<Entity> entity = enumerator->get_Current();
                        System::SharedPtr<TempleGate> templeGate = System::ExplicitCast<Celeste::TempleGate>(entity);
                        if (templeGate->Type == Celeste::TempleGate::Types::NearestSwitch && templeGate->LevelID == this->id.Level)
                        {
                            templeGate->StartOpen();
                        }
                    }
                    return;
                }
                catch(...)
                {
                    __dispose_guard_0.SetCurrentException(std::current_exception());
                }
            }
        }
        System::SharedPtr<TempleGate> gate = this->GetGate();
        if (gate != nullptr)
        {
            gate->StartOpen();
        }
    }
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

void DashSwitch::Update()
{
    Celeste::Solid::Update();
    if (!this->pressed && this->side == Celeste::DashSwitch::Sides::Down)
    {
        System::SharedPtr<Player> playerOnTop = Celeste::Solid::GetPlayerOnTop();
        if (playerOnTop != nullptr)
        {
            if (playerOnTop->get_Holding() != nullptr)
            {
                this->OnDashed(playerOnTop, Microsoft::Xna::Framework::Vector2::get_UnitY());
            }
            else
            {
                if (this->speedY < 0.f)
                {
                    this->speedY = 0.f;
                }
                this->speedY = Calc::Approach(this->speedY, 70.f, 200.f * Engine::get_DeltaTime());
                Celeste::Platform::MoveTowardsY(this->startY + 2.f, this->speedY * Engine::get_DeltaTime());
                if (!this->playerWasOn)
                {
                    Audio::Play(u"event:/game/05_mirror_temple/button_depress", this->Position);
                }
            }
        }
        else
        {
            if (this->speedY > 0.f)
            {
                this->speedY = 0.f;
            }
            this->speedY = Calc::Approach(this->speedY, -150.f, 200.f * Engine::get_DeltaTime());
            Celeste::Platform::MoveTowardsY(this->startY, -this->speedY * Engine::get_DeltaTime());
            if (this->playerWasOn)
            {
                Audio::Play(u"event:/game/05_mirror_temple/button_return", this->Position);
            }
        }
        this->playerWasOn = (playerOnTop != nullptr);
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
DashCollisionResults DashSwitch::OnDashed(System::SharedPtr<Player> player, Microsoft::Xna::Framework::Vector2 direction)
{
    if (!this->pressed && direction == this->pressDirection)
    {
        Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Medium);
        Audio::Play(u"event:/game/05_mirror_temple/button_activate", this->Position);
        this->sprite->Play(u"push", false, false);
        this->pressed = true;
        Celeste::Platform::MoveTo(this->pressedTarget);
        this->Collidable = false;
        this->Position -= this->pressDirection * 2.f;
        Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->ParticlesFG->Emit(this->mirrorMode ? DashSwitch::P_PressAMirror : DashSwitch::P_PressA, 10, this->Position + this->sprite->Position, Calc::Perpendicular(direction) * 6.f, this->sprite->Rotation - 3.1415927f);
        Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->ParticlesFG->Emit(this->mirrorMode ? DashSwitch::P_PressBMirror : DashSwitch::P_PressB, 4, this->Position + this->sprite->Position, Calc::Perpendicular(direction) * 6.f, this->sprite->Rotation - 3.1415927f);
        if (this->allGates)
        {
            {
                System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>::Enumerator> enumerator = System::ExplicitCast<System::Collections::Generic::List<System::SharedPtr<Entity>>::Enumerator>(Celeste::Solid::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<TempleGate> >()->GetEnumerator());
                // Clearing resources under 'using' statement
                System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator});
                // ------------------------------------------
                
                try
                {
                    while (enumerator->MoveNext())
                    {
                        System::SharedPtr<Entity> entity = enumerator->get_Current();
                        System::SharedPtr<TempleGate> templeGate = System::ExplicitCast<Celeste::TempleGate>(entity);
                        if (templeGate->Type == Celeste::TempleGate::Types::NearestSwitch && templeGate->LevelID == this->id.Level)
                        {
                            templeGate->SwitchOpen();
                        }
                    }
                    goto IL_1B6;
                }
                catch(...)
                {
                    __dispose_guard_0.SetCurrentException(std::current_exception());
                }
            }
        }
        System::SharedPtr<TempleGate> gate = this->GetGate();
        if (gate != nullptr)
        {
            gate->SwitchOpen();
        }
        IL_1B6:
        System::SharedPtr<TempleMirrorPortal> templeMirrorPortal = Celeste::Solid::get_Scene()->get_Entities()->FindFirst<System::SharedPtr<TempleMirrorPortal> >();
        if (templeMirrorPortal != nullptr)
        {
            templeMirrorPortal->OnSwitchHit(System::Math::Sign(Celeste::Solid::get_X() - (float)(System::AsCast<Celeste::Level>(Celeste::Solid::get_Scene()))->get_Bounds().get_Center().X));
        }
        if (this->persistent)
        {
            Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Session->SetFlag(this->get_FlagName(), true);
        }
    }
    return Celeste::DashCollisionResults::NormalCollision;
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

System::SharedPtr<TempleGate> DashSwitch::GetGate()
{
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> entities = Celeste::Solid::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<TempleGate> >();
    System::SharedPtr<TempleGate> templeGate;
    float num = 0.f;
    
    {
        auto entity_enumerator = (entities)->GetEnumerator();
        while (entity_enumerator->MoveNext())
        {
            auto&& entity = entity_enumerator->get_Current();
            
            System::SharedPtr<TempleGate> templeGate2 = System::ExplicitCast<Celeste::TempleGate>(entity);
            if (templeGate2->Type == Celeste::TempleGate::Types::NearestSwitch && !templeGate2->ClaimedByASwitch && templeGate2->LevelID == this->id.Level)
            {
                float num2 = Microsoft::Xna::Framework::Vector2::DistanceSquared(this->Position, templeGate2->Position);
                if (templeGate == nullptr || num2 < num)
                {
                    templeGate = templeGate2;
                    num = num2;
                }
            }
        }
    }
    if (templeGate != nullptr)
    {
        templeGate->ClaimedByASwitch = true;
    }
    return templeGate;
}

System::String DashSwitch::GetFlagName(EntityID id)
{
    return System::String(u"dashSwitch_") + id.get_Key();
}

DashSwitch::~DashSwitch()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void DashSwitch::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Solid::GetSharedMembers(result);
    
    result.Add("Celeste::DashSwitch::side", this->side);
    result.Add("Celeste::DashSwitch::pressedTarget", this->pressedTarget);
    result.Add("Celeste::DashSwitch::pressDirection", this->pressDirection);
    result.Add("Celeste::DashSwitch::id", this->id);
    result.Add("Celeste::DashSwitch::sprite", this->sprite);
}
#endif

} // namespace Celeste
