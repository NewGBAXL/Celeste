#pragma once

#include <system/object.h>

#include "FMOD/DSP_STATE.h"
#include "FMOD/DSP_PAN_SUMSURROUNDMATRIX_FUNC.h"
#include "FMOD/DSP_PAN_SUMSTEREOTOSURROUNDMATRIX_FUNC.h"
#include "FMOD/DSP_PAN_SUMSTEREOMATRIX_FUNC.h"
#include "FMOD/DSP_PAN_SUMMONOTOSURROUNDMATRIX_FUNC.h"
#include "FMOD/DSP_PAN_SUMMONOMATRIX_FUNC.h"
#include "FMOD/DSP_PAN_GETROLLOFFGAIN_FUNC.h"

namespace FMOD
{
enum class DSP_PAN_3D_ROLLOFF_TYPE;
enum class DSP_PAN_SURROUND_FLAGS;
enum class RESULT;
} // namespace FMOD

namespace FMOD {

// Token: 0x02000087 RID: 135
class DSP_STATE_PAN_FUNCTIONS : public System::Object, public System::Details::BoxableObjectBase
{
    typedef DSP_STATE_PAN_FUNCTIONS ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    DSP_PAN_SUMMONOMATRIX_FUNC summonomatrix;
    DSP_PAN_SUMSTEREOMATRIX_FUNC sumstereomatrix;
    DSP_PAN_SUMSURROUNDMATRIX_FUNC sumsurroundmatrix;
    DSP_PAN_SUMMONOTOSURROUNDMATRIX_FUNC summonotosurroundmatrix;
    DSP_PAN_SUMSTEREOTOSURROUNDMATRIX_FUNC sumstereotosurroundmatrix;
    DSP_PAN_GETROLLOFFGAIN_FUNC getrolloffgain;
    
    DSP_STATE_PAN_FUNCTIONS();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace FMOD


