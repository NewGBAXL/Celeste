#pragma once

#include "Trigger.h"

namespace Celeste
{
class EntityData;
class Player;
} // namespace Celeste

namespace Celeste {

// Token: 0x02000328 RID: 808
class CameraOffsetTrigger : public Trigger
{
    typedef CameraOffsetTrigger ThisType;
    typedef Trigger BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    Microsoft::Xna::Framework::Vector2 CameraOffset;
    
    CameraOffsetTrigger(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void OnEnter(System::SharedPtr<Player> player) override;
    
protected:

    virtual ~CameraOffsetTrigger();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Celeste


