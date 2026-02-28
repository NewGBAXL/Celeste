#pragma once

#include <system/object.h>
#include <cstdint>

#include "FMOD/StringWrapper.h"
#include "FMOD/FILE_SEEKCALLBACK.h"
#include "FMOD/FILE_READCALLBACK.h"
#include "FMOD/FILE_OPENCALLBACK.h"
#include "FMOD/FILE_CLOSECALLBACK.h"

namespace FMOD
{
enum class RESULT;
} // namespace FMOD

namespace FMOD {

namespace Studio {

// Token: 0x020000BF RID: 191
class BANK_INFO : public System::Object, public System::Details::BoxableObjectBase
{
    typedef BANK_INFO ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    int32_t size;
    IntPtr userdata;
    int32_t userdatalength;
    FILE_OPENCALLBACK opencallback;
    FILE_CLOSECALLBACK closecallback;
    FILE_READCALLBACK readcallback;
    FILE_SEEKCALLBACK seekcallback;
    
    BANK_INFO();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Studio
} // namespace FMOD


