#pragma once

#include <system/object.h>
#include <cstdint>

namespace FMOD {

// Token: 0x02000089 RID: 137
class DSP_STATE : public System::Object, public System::Details::BoxableObjectBase
{
    typedef DSP_STATE ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    IntPtr instance;
    IntPtr plugindata;
    uint32_t channelmask;
    int32_t source_speakermode;
    IntPtr sidechaindata;
    int32_t sidechainchannels;
    IntPtr functions;
    int32_t systemobject;
    
    DSP_STATE();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace FMOD


