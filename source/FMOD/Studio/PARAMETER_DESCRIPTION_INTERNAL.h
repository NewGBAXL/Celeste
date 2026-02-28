#pragma once

#include <system/object.h>
#include <cstdint>

namespace FMOD
{
namespace Studio
{
class PARAMETER_DESCRIPTION;
enum class PARAMETER_TYPE;
} // namespace Studio
} // namespace FMOD

namespace FMOD {

namespace Studio {

// Token: 0x020000C4 RID: 196
class PARAMETER_DESCRIPTION_INTERNAL : public System::Object, public System::Details::BoxableObjectBase
{
    typedef PARAMETER_DESCRIPTION_INTERNAL ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    IntPtr name;
    int32_t index;
    float minimum;
    float maximum;
    float defaultvalue;
    PARAMETER_TYPE type;
    
    void assign(PARAMETER_DESCRIPTION& publicDesc);
    
    PARAMETER_DESCRIPTION_INTERNAL();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Studio
} // namespace FMOD


