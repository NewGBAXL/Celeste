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

// Token: 0x02000277 RID: 631
class LightFadeTrigger : public Trigger
{
    typedef LightFadeTrigger ThisType;
    typedef Trigger BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    float LightAddFrom;
    float LightAddTo;
    Trigger::PositionModes PositionMode;
    
    LightFadeTrigger(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void OnStay(System::SharedPtr<Player> player) override;
    
protected:

    virtual ~LightFadeTrigger();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Celeste


