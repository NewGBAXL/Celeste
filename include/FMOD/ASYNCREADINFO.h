#pragma once

#include <system/object.h>
#include <cstdint>

#include "FMOD/ASYNCREADINFO_DONE_CALLBACK.h"

namespace FMOD
{
enum class RESULT;
} // namespace FMOD

namespace FMOD {

// Token: 0x02000009 RID: 9
class ASYNCREADINFO : public System::Object, public System::Details::BoxableObjectBase
{
    typedef ASYNCREADINFO ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    IntPtr handle;
    uint32_t offset;
    uint32_t sizebytes;
    int32_t priority;
    IntPtr userdata;
    IntPtr buffer;
    uint32_t bytesread;
    ASYNCREADINFO_DONE_CALLBACK done;
    
    ASYNCREADINFO();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace FMOD


