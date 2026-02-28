#pragma once

#include <system/array.h>

#include "Trigger.h"
#include "Holdable.h"
#include "EntityID.h"

namespace Celeste
{
class EntityData;
class Holdable;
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

// Token: 0x02000209 RID: 521
class MiniTextboxTrigger : public Trigger
{
    typedef MiniTextboxTrigger ThisType;
    typedef Trigger BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    enum class Modes
    {
        OnPlayerEnter,
        OnLevelStart,
        OnTheoEnter
    };
    
    
public:

    void _anonymous_method_0(System::SharedPtr<MiniTextboxTrigger> self, System::SharedPtr<Holdable> c);
    
    MiniTextboxTrigger(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset, EntityID id);
    
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    void OnEnter(System::SharedPtr<Player> player) override;
    
protected:

    virtual ~MiniTextboxTrigger();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    EntityID id;
    System::ArrayPtr<System::String> dialogOptions;
    MiniTextboxTrigger::Modes mode;
    bool triggered;
    bool onlyOnce;
    int32_t deathCount;
    
    void Trigger();
    
};

} // namespace Celeste


