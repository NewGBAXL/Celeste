#pragma once

#include <system/shared_ptr.h>

#include "Solid.h"

namespace Celeste
{
enum class DashCollisionResults;
class EntityData;
class JumpThru;
class Platform;
class Player;
class StaticMover;
} // namespace Celeste
namespace Monocle
{
class Scene;
class TileGrid;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename, typename> class Dictionary;
template <typename> class List;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000144 RID: 324
class FloatySpaceBlock : public Solid
{
    typedef FloatySpaceBlock ThisType;
    typedef Solid BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    bool get_HasGroup();
    bool get_MasterOfGroup();
    
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<FloatySpaceBlock>>> Group;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<JumpThru>>> Jumpthrus;
    System::SharedPtr<System::Collections::Generic::Dictionary<System::SharedPtr<Platform>, Microsoft::Xna::Framework::Vector2>> Moves;
    Microsoft::Xna::Framework::Point GroupBoundsMin;
    Microsoft::Xna::Framework::Point GroupBoundsMax;
    
    FloatySpaceBlock(Microsoft::Xna::Framework::Vector2 position, float width, float height, char16_t tileType, bool disableSpawnOffset);
    FloatySpaceBlock(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    void OnStaticMoverTrigger(System::SharedPtr<StaticMover> sm) override;
    void Update() override;
    void OnShake(Microsoft::Xna::Framework::Vector2 amount) override;
    
protected:

    virtual ~FloatySpaceBlock();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool pr_HasGroup;
    
    void set_HasGroup(bool value);
    
    bool pr_MasterOfGroup;
    
    void set_MasterOfGroup(bool value);
    
    System::SharedPtr<Monocle::TileGrid> tiles;
    char16_t tileType;
    float yLerp;
    float sinkTimer;
    float sineWave;
    float dashEase;
    Microsoft::Xna::Framework::Vector2 dashDirection;
    System::SharedPtr<FloatySpaceBlock> master;
    bool awake;
    
    void TryToInitPosition();
    void AddToGroupAndFindChildren(System::SharedPtr<FloatySpaceBlock> from);
    void AddJumpThru(System::SharedPtr<JumpThru> jp);
    DashCollisionResults OnDash(System::SharedPtr<Player> player, Microsoft::Xna::Framework::Vector2 direction);
    void MoveToTarget();
    
};

} // namespace Celeste


