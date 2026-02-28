#pragma once

#include <system/string.h>

#include "Trigger.h"

namespace Celeste
{
class EntityData;
class Player;
} // namespace Celeste

namespace Celeste {

// Token: 0x02000329 RID: 809
class CameraTargetTrigger : public Trigger
{
    typedef CameraTargetTrigger ThisType;
    typedef Trigger BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    Microsoft::Xna::Framework::Vector2 Target;
    float LerpStrength;
    Trigger::PositionModes PositionMode;
    bool XOnly;
    bool YOnly;
    System::String DeleteFlag;
    
    CameraTargetTrigger(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void OnStay(System::SharedPtr<Player> player) override;
    void OnLeave(System::SharedPtr<Player> player) override;
    
protected:

    virtual ~CameraTargetTrigger();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Celeste


