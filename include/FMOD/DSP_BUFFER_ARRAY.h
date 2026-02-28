#pragma once

#include <system/enum_helpers.h>
#include <system/array.h>
#include <cstdint>

namespace FMOD
{
enum class CHANNELMASK : uint32_t;
enum class SPEAKERMODE;
} // namespace FMOD

namespace FMOD {

// Token: 0x0200004C RID: 76
class DSP_BUFFER_ARRAY : public System::Object, public System::Details::BoxableObjectBase
{
    typedef DSP_BUFFER_ARRAY ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    int32_t numbuffers;
    System::ArrayPtr<int32_t> buffernumchannels;
    System::ArrayPtr<CHANNELMASK> bufferchannelmask;
    System::ArrayPtr<IntPtr> buffers;
    SPEAKERMODE speakermode;
    
    DSP_BUFFER_ARRAY();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace FMOD


