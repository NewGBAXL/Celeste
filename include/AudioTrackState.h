#pragma once

#include <system/string.h>
#include <cstdint>

namespace Celeste
{
class MEP;
} // namespace Celeste
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class List;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x0200025C RID: 604
class AudioTrackState : public System::Object
{
    typedef AudioTrackState ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::String get_Event();
    void set_Event(System::String value);
    int32_t get_Progress();
    void set_Progress(int32_t value);
    
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<MEP>>> Parameters;
    
    AudioTrackState();
    AudioTrackState(System::String ev);
    
    System::SharedPtr<AudioTrackState> Layer(int32_t index, float value);
    System::SharedPtr<AudioTrackState> Layer(int32_t index, bool value);
    System::SharedPtr<AudioTrackState> SetProgress(int32_t value);
    System::SharedPtr<AudioTrackState> Param(System::String key, float value);
    System::SharedPtr<AudioTrackState> Param(System::String key, bool value);
    float GetParam(System::String key);
    System::SharedPtr<AudioTrackState> Clone();
    
protected:

    virtual ~AudioTrackState();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::String ev;
    
};

} // namespace Celeste


