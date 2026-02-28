#pragma once

#include <system/array.h>
#include <cstdint>

#include "FMOD/DSP_SYSTEM_REGISTER_CALLBACK.h"
#include "FMOD/DSP_SYSTEM_MIX_CALLBACK.h"
#include "FMOD/DSP_SYSTEM_DEREGISTER_CALLBACK.h"
#include "FMOD/DSP_STATE.h"
#include "FMOD/DSP_SHOULDIPROCESS_CALLBACK.h"
#include "FMOD/DSP_SETPOSITIONCALLBACK.h"
#include "FMOD/DSP_SETPARAM_INT_CALLBACK.h"
#include "FMOD/DSP_SETPARAM_FLOAT_CALLBACK.h"
#include "FMOD/DSP_SETPARAM_DATA_CALLBACK.h"
#include "FMOD/DSP_SETPARAM_BOOL_CALLBACK.h"
#include "FMOD/DSP_RESETCALLBACK.h"
#include "FMOD/DSP_RELEASECALLBACK.h"
#include "FMOD/DSP_READCALLBACK.h"
#include "FMOD/DSP_PROCESS_CALLBACK.h"
#include "FMOD/DSP_GETPARAM_INT_CALLBACK.h"
#include "FMOD/DSP_GETPARAM_FLOAT_CALLBACK.h"
#include "FMOD/DSP_GETPARAM_DATA_CALLBACK.h"
#include "FMOD/DSP_GETPARAM_BOOL_CALLBACK.h"
#include "FMOD/DSP_CREATECALLBACK.h"
#include "FMOD/DSP_BUFFER_ARRAY.h"

namespace FMOD
{
enum class CHANNELMASK : uint32_t;
enum class DSP_PROCESS_OPERATION;
enum class RESULT;
enum class SPEAKERMODE;
} // namespace FMOD

namespace FMOD {

// Token: 0x02000085 RID: 133
class DSP_DESCRIPTION : public System::Object, public System::Details::BoxableObjectBase
{
    typedef DSP_DESCRIPTION ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    uint32_t pluginsdkversion;
    System::ArrayPtr<char16_t> name;
    uint32_t version;
    int32_t numinputbuffers;
    int32_t numoutputbuffers;
    DSP_CREATECALLBACK create;
    DSP_RELEASECALLBACK release;
    DSP_RESETCALLBACK reset;
    DSP_READCALLBACK read;
    DSP_PROCESS_CALLBACK process;
    DSP_SETPOSITIONCALLBACK setposition;
    int32_t numparameters;
    IntPtr paramdesc;
    DSP_SETPARAM_FLOAT_CALLBACK setparameterfloat;
    DSP_SETPARAM_INT_CALLBACK setparameterint;
    DSP_SETPARAM_BOOL_CALLBACK setparameterbool;
    DSP_SETPARAM_DATA_CALLBACK setparameterdata;
    DSP_GETPARAM_FLOAT_CALLBACK getparameterfloat;
    DSP_GETPARAM_INT_CALLBACK getparameterint;
    DSP_GETPARAM_BOOL_CALLBACK getparameterbool;
    DSP_GETPARAM_DATA_CALLBACK getparameterdata;
    DSP_SHOULDIPROCESS_CALLBACK shouldiprocess;
    IntPtr userdata;
    DSP_SYSTEM_REGISTER_CALLBACK sys_register;
    DSP_SYSTEM_DEREGISTER_CALLBACK sys_deregister;
    DSP_SYSTEM_MIX_CALLBACK sys_mix;
    
    DSP_DESCRIPTION();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace FMOD


