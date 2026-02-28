#pragma once

#include <system/shared_ptr.h>

#include "Solid.h"
#include "EntityID.h"

namespace Celeste
{
enum class DashCollisionResults;
class EntityData;
class Player;
class TempleGate;
} // namespace Celeste
namespace Monocle
{
class ParticleType;
class Scene;
class Sprite;
} // namespace Monocle
namespace System
{
class String;
} // namespace System

namespace Celeste {

// Token: 0x020002C4 RID: 708
class DashSwitch : public Solid
{
    typedef DashSwitch ThisType;
    typedef Solid BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    enum class Sides
    {
        Up,
        Down,
        Left,
        Right
    };
    
    
public:

    static System::SharedPtr<Monocle::ParticleType> P_PressA;
    static System::SharedPtr<Monocle::ParticleType> P_PressB;
    static System::SharedPtr<Monocle::ParticleType> P_PressAMirror;
    static System::SharedPtr<Monocle::ParticleType> P_PressBMirror;
    
    DashSwitch(Microsoft::Xna::Framework::Vector2 position, DashSwitch::Sides side, bool persistent, bool allGates, EntityID id, System::String spriteName);
    
    static System::SharedPtr<DashSwitch> Create(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset, EntityID id);
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    DashCollisionResults OnDashed(System::SharedPtr<Player> player, Microsoft::Xna::Framework::Vector2 direction);
    static System::String GetFlagName(EntityID id);
    
protected:

    virtual ~DashSwitch();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::String get_FlagName();
    
    DashSwitch::Sides side;
    Microsoft::Xna::Framework::Vector2 pressedTarget;
    bool pressed;
    Microsoft::Xna::Framework::Vector2 pressDirection;
    float speedY;
    float startY;
    bool persistent;
    EntityID id;
    bool mirrorMode;
    bool playerWasOn;
    bool allGates;
    System::SharedPtr<Monocle::Sprite> sprite;
    
    System::SharedPtr<TempleGate> GetGate();
    
};

} // namespace Celeste


