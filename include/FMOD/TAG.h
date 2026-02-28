#pragma once

#include <system/object.h>
#include <cstdint>

namespace FMOD
{
enum class TAGDATATYPE;
enum class TAGTYPE;
} // namespace FMOD
namespace System
{
class String;
} // namespace System

namespace FMOD {

// Token: 0x02000035 RID: 53
class TAG : public System::Object, public System::Details::BoxableObjectBase
{
    typedef TAG ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::String get_name();
    
    TAGTYPE type;
    TAGDATATYPE datatype;
    IntPtr data;
    uint32_t datalen;
    bool updated;
    
    TAG();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    IntPtr name_internal;
    
};

} // namespace FMOD


