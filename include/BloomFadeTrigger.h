#pragma once

#include "Trigger.h"

namespace Celeste
{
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

namespace Celeste {

// Token: 0x02000276 RID: 630
class BloomFadeTrigger : public Trigger
{
    typedef BloomFadeTrigger ThisType;
    typedef Trigger BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    float BloomAddFrom;
    float BloomAddTo;
    Trigger::PositionModes PositionMode;
    
    BloomFadeTrigger(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void OnStay(System::SharedPtr<Player> player) override;
    
protected:

    virtual ~BloomFadeTrigger();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Celeste


