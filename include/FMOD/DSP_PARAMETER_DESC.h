#pragma once

#include <system/array.h>

#include "FMOD/DSP_PARAMETER_DESC_UNION.h"

namespace FMOD
{
enum class DSP_PARAMETER_TYPE;
} // namespace FMOD

namespace FMOD {

// Token: 0x0200007E RID: 126
class DSP_PARAMETER_DESC : public System::Object, public System::Details::BoxableObjectBase
{
    typedef DSP_PARAMETER_DESC ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    DSP_PARAMETER_TYPE type;
    System::ArrayPtr<char16_t> name;
    System::ArrayPtr<char16_t> label;
    System::String description;
    DSP_PARAMETER_DESC_UNION desc;
    
    DSP_PARAMETER_DESC();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace FMOD


