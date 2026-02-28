#pragma once

#include "Trigger.h"

namespace Celeste
{
class EntityData;
class Player;
} // namespace Celeste

namespace Celeste {

// Token: 0x020001E2 RID: 482
class CameraAdvanceTargetTrigger : public Trigger
{
    typedef CameraAdvanceTargetTrigger ThisType;
    typedef Trigger BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    Microsoft::Xna::Framework::Vector2 Target;
    Microsoft::Xna::Framework::Vector2 LerpStrength;
    Trigger::PositionModes PositionModeX;
    Trigger::PositionModes PositionModeY;
    bool XOnly;
    bool YOnly;
    
    CameraAdvanceTargetTrigger(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void OnStay(System::SharedPtr<Player> player) override;
    void OnLeave(System::SharedPtr<Player> player) override;
    
protected:

    virtual ~CameraAdvanceTargetTrigger();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Celeste


