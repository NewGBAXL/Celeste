#pragma once

#include <system/enum_helpers.h>
#include <system/array.h>
#include <cstdint>

#include "FMOD/CREATESOUNDEXINFO.h"

namespace FMOD
{
enum class MODE : uint32_t;
} // namespace FMOD

namespace FMOD {

namespace Studio {

// Token: 0x020000C7 RID: 199
class SOUND_INFO : public System::Object
{
    typedef SOUND_INFO ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::String get_name();
    
    System::ArrayPtr<uint8_t> name_or_data;
    MODE mode;
    CREATESOUNDEXINFO exinfo;
    int32_t subsoundindex;
    
    SOUND_INFO();
    
    virtual ~SOUND_INFO();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Studio
} // namespace FMOD


