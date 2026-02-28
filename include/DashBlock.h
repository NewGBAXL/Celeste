#pragma once

#include "Solid.h"
#include "EntityID.h"

namespace Celeste
{
enum class DashCollisionResults;
class EntityData;
class Player;
} // namespace Celeste
namespace Microsoft
{
namespace Xna
{
namespace Framework
{
class Vector2;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x0200032D RID: 813
class DashBlock : public Solid
{
    typedef DashBlock ThisType;
    typedef Solid BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    enum class Modes
    {
        Dash,
        FinalBoss,
        Crusher
    };
    
    
public:

    DashBlock(Microsoft::Xna::Framework::Vector2 position, char16_t tiletype, float width, float height, bool blendIn, bool permanent, bool canDash, EntityID id);
    DashBlock(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset, EntityID id);
    
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    void Removed(System::SharedPtr<Monocle::Scene> scene) override;
    void Break(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 direction, bool playSound = true, bool playDebrisSound = true);
    void RemoveAndFlagAsGone();
    
protected:

    virtual ~DashBlock();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool permanent;
    EntityID id;
    char16_t tileType;
    float width;
    float height;
    bool blendIn;
    bool canDash;
    
    DashCollisionResults OnDashed(System::SharedPtr<Player> player, Microsoft::Xna::Framework::Vector2 direction);
    
};

} // namespace Celeste


