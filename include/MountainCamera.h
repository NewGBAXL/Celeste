#pragma once

#include <system/object.h>

namespace Celeste {

// Token: 0x02000250 RID: 592
class MountainCamera : public System::Object, public System::Details::BoxableObjectBase
{
    typedef MountainCamera ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    Microsoft::Xna::Framework::Vector3 Position;
    Microsoft::Xna::Framework::Vector3 Target;
    Microsoft::Xna::Framework::Quaternion Rotation;
    
    MountainCamera(Microsoft::Xna::Framework::Vector3 pos, Microsoft::Xna::Framework::Vector3 target);
    
    void LookAt(Microsoft::Xna::Framework::Vector3 pos);
    
    MountainCamera();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Celeste


