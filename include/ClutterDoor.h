#pragma once

#include "Solid.h"
#include "ClutterBlock.h"

namespace Celeste
{
enum class DashCollisionResults;
class EntityData;
class Player;
class Session;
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
class Sprite;
class Wiggler;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x020002B4 RID: 692
class ClutterDoor : public Solid
{
    typedef ClutterDoor ThisType;
    typedef Solid BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    ClutterBlock::Colors Color;
    
    void _anonymous_method_0(System::SharedPtr<ClutterDoor> self, float f);
    
    ClutterDoor(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset, System::SharedPtr<Session> session);
    
    void Update() override;
    bool IsLocked(System::SharedPtr<Session> session);
    bool IsComplete(System::SharedPtr<Session> session);
    System::SharedPtr<System::Collections::IEnumerator> UnlockRoutine();
    void InstantUnlock();
    
protected:

    virtual ~ClutterDoor();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Monocle::Sprite> sprite;
    System::SharedPtr<Monocle::Wiggler> wiggler;
    
    Microsoft::Xna::Framework::Vector2 CameraTarget();
    DashCollisionResults OnDashed(System::SharedPtr<Player> player, Microsoft::Xna::Framework::Vector2 direction);
    
};

} // namespace Celeste


