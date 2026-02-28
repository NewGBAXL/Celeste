#pragma once

#include <system/object.h>

#include "FMOD/DSP_STATE.h"
#include "FMOD/DSP_DFT_IFFTREAL_FUNC.h"
#include "FMOD/DSP_DFT_FFTREAL_FUNC.h"

namespace FMOD
{
enum class RESULT;
} // namespace FMOD

namespace FMOD {

// Token: 0x02000086 RID: 134
class DSP_STATE_DFT_FUNCTIONS : public System::Object, public System::Details::BoxableObjectBase
{
    typedef DSP_STATE_DFT_FUNCTIONS ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    DSP_DFT_FFTREAL_FUNC fftreal;
    DSP_DFT_IFFTREAL_FUNC inversefftreal;
    
    DSP_STATE_DFT_FUNCTIONS();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace FMOD


