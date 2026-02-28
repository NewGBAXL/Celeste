#pragma once

#include <system/object.h>
#include <system/enum_helpers.h>

#include "FMOD/CREATESOUNDEXINFO.h"

namespace FMOD
{
enum class MODE : uint32_t;
namespace Studio
{
class SOUND_INFO;
} // namespace Studio
} // namespace FMOD

namespace FMOD {

namespace Studio {

// Token: 0x020000C8 RID: 200
class SOUND_INFO_INTERNAL : public System::Object, public System::Details::BoxableObjectBase
{
    typedef SOUND_INFO_INTERNAL ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    void assign(System::SharedPtr<SOUND_INFO>& publicInfo);
    
    SOUND_INFO_INTERNAL();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    IntPtr name_or_data;
    MODE mode;
    CREATESOUNDEXINFO exinfo;
    int32_t subsoundindex;
    
};

} // namespace Studio
} // namespace FMOD


