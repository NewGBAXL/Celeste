#pragma once

#include <system/string.h>
#include <cstdint>

namespace FMOD
{
namespace Studio
{
enum class USER_PROPERTY_TYPE;
} // namespace Studio
} // namespace FMOD

namespace FMOD {

namespace Studio {

// Token: 0x020000CA RID: 202
class USER_PROPERTY : public System::Object, public System::Details::BoxableObjectBase
{
    typedef USER_PROPERTY ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::String name;
    USER_PROPERTY_TYPE type;
    int32_t intvalue;
    bool boolvalue;
    float floatvalue;
    System::String stringvalue;
    
    USER_PROPERTY();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Studio
} // namespace FMOD


