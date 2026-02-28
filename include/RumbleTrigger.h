#pragma once

#include <system/object.h>

#include "Trigger.h"
#include "EntityID.h"
#include "CrumbleWallOnRumble.h"

namespace Celeste
{
class Decal;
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
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class List;
} // namespace Generic
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x020001D2 RID: 466
class RumbleTrigger : public Trigger
{
    typedef RumbleTrigger ThisType;
    typedef Trigger BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    RumbleTrigger(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset, EntityID id);
    
    static int32_t _anonymous_method_0(System::SharedPtr<CrumbleWallOnRumble> a, System::SharedPtr<CrumbleWallOnRumble> b);
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    void OnEnter(System::SharedPtr<Player> player) override;
    void Update() override;
    static void ManuallyTrigger(float x, float delay);
    
protected:

    virtual ~RumbleTrigger();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool manualTrigger;
    bool started;
    bool persistent;
    EntityID id;
    float rumble;
    float left;
    float right;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Decal>>> decals;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<CrumbleWallOnRumble>>> crumbles;
    
    void Invoke(float delay = 0.f);
    System::SharedPtr<System::Collections::IEnumerator> RumbleRoutine(float delay);
    void RenderDisplacement();
    
};

} // namespace Celeste


