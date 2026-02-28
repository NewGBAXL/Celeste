#pragma once

#include <system/object.h>
#include <system/enum_helpers.h>
#include <cstdint>

#include "FMOD/StringWrapper.h"
#include "FMOD/DSP_STATE.h"
#include "FMOD/DSP_REALLOC_FUNC.h"
#include "FMOD/DSP_LOG_FUNC.h"
#include "FMOD/DSP_GETUSERDATA_FUNC.h"
#include "FMOD/DSP_GETSPEAKERMODE_FUNC.h"
#include "FMOD/DSP_GETSAMPLERATE_FUNC.h"
#include "FMOD/DSP_GETLISTENERATTRIBUTES_FUNC.h"
#include "FMOD/DSP_GETCLOCK_FUNC.h"
#include "FMOD/DSP_GETBLOCKSIZE_FUNC.h"
#include "FMOD/DSP_FREE_FUNC.h"
#include "FMOD/DSP_ALLOC_FUNC.h"

namespace FMOD
{
enum class DEBUG_FLAGS : uint32_t;
enum class MEMORY_TYPE : uint32_t;
enum class RESULT;
} // namespace FMOD

namespace FMOD {

// Token: 0x02000088 RID: 136
class DSP_STATE_FUNCTIONS : public System::Object, public System::Details::BoxableObjectBase
{
    typedef DSP_STATE_FUNCTIONS ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    DSP_STATE_FUNCTIONS();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    DSP_ALLOC_FUNC alloc;
    DSP_REALLOC_FUNC realloc;
    DSP_FREE_FUNC free;
    DSP_GETSAMPLERATE_FUNC getsamplerate;
    DSP_GETBLOCKSIZE_FUNC getblocksize;
    IntPtr dft;
    IntPtr pan;
    DSP_GETSPEAKERMODE_FUNC getspeakermode;
    DSP_GETCLOCK_FUNC getclock;
    DSP_GETLISTENERATTRIBUTES_FUNC getlistenerattributes;
    DSP_LOG_FUNC log;
    DSP_GETUSERDATA_FUNC getuserdata;
    
};

} // namespace FMOD


