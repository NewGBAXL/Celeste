#pragma once

#include <system/object.h>

#include "FMOD/DSP_PARAMETER_DESC_INT.h"
#include "FMOD/DSP_PARAMETER_DESC_FLOAT.h"
#include "FMOD/DSP_PARAMETER_DESC_DATA.h"
#include "FMOD/DSP_PARAMETER_DESC_BOOL.h"

namespace FMOD {

// Token: 0x0200007D RID: 125
class DSP_PARAMETER_DESC_UNION : public System::Object, public System::Details::BoxableObjectBase
{
    typedef DSP_PARAMETER_DESC_UNION ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    DSP_PARAMETER_DESC_FLOAT floatdesc;
    DSP_PARAMETER_DESC_INT intdesc;
    DSP_PARAMETER_DESC_BOOL booldesc;
    DSP_PARAMETER_DESC_DATA datadesc;
    
    DSP_PARAMETER_DESC_UNION();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace FMOD


