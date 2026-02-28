#pragma once

#include <system/shared_ptr.h>

#include "Trigger.h"

namespace Celeste
{
class BirdPath;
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

// Token: 0x020001CF RID: 463
class BirdPathTrigger : public Trigger
{
    typedef BirdPathTrigger ThisType;
    typedef Trigger BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    BirdPathTrigger(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    void OnEnter(System::SharedPtr<Player> player) override;
    
protected:

    virtual ~BirdPathTrigger();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<BirdPath> bird;
    bool triggered;
    
};

} // namespace Celeste


