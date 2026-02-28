#pragma once

#include <system/string.h>
#include <cstdint>

namespace FMOD
{
namespace Studio
{
enum class PARAMETER_TYPE;
} // namespace Studio
} // namespace FMOD

namespace FMOD {

namespace Studio {

// Token: 0x020000C3 RID: 195
class PARAMETER_DESCRIPTION : public System::Object, public System::Details::BoxableObjectBase
{
    typedef PARAMETER_DESCRIPTION ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::String name;
    int32_t index;
    float minimum;
    float maximum;
    float defaultvalue;
    PARAMETER_TYPE type;
    
    PARAMETER_DESCRIPTION();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Studio
} // namespace FMOD


