#include "AudioTrackState.h"

#include <system/string_comparison.h>
#include <system/scope_guard.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator.h>
#include <system/array.h>

#include "MEP.h"
#include "AudioState.h"

namespace Celeste {

RTTI_INFO_IMPL_HASH(1084651283u, ::Celeste::AudioTrackState, ThisTypeBaseTypesInfo);

System::String AudioTrackState::get_Event()
{
    return this->ev;
}

void AudioTrackState::set_Event(System::String value)
{
    if (this->ev != value)
    {
        this->ev = value;
        this->Parameters->Clear();
    }
}

int32_t AudioTrackState::get_Progress()
{
    return (int32_t)this->GetParam(u"progress");
}

void AudioTrackState::set_Progress(int32_t value)
{
    this->Param(u"progress", (float)value);
}

AudioTrackState::AudioTrackState()
    : Parameters(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<MEP>>>())
{
}

AudioTrackState::AudioTrackState(System::String ev)
    : Parameters(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<MEP>>>())
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->set_Event(ev);
}

System::SharedPtr<AudioTrackState> AudioTrackState::Layer(int32_t index, float value)
{
    return this->Param(AudioState::LayerParameters[index], value);
}

System::SharedPtr<AudioTrackState> AudioTrackState::Layer(int32_t index, bool value)
{
    return this->Param(AudioState::LayerParameters[index], value);
}

System::SharedPtr<AudioTrackState> AudioTrackState::SetProgress(int32_t value)
{
    this->set_Progress(value);
    return System::MakeSharedPtr(this);
}

System::SharedPtr<AudioTrackState> AudioTrackState::Param(System::String key, float value)
{
    
    {
        auto mep_enumerator = (this->Parameters)->GetEnumerator();
        while (mep_enumerator->MoveNext())
        {
            auto&& mep = mep_enumerator->get_Current();
            
            if (mep->Key != nullptr && mep->Key.Equals(key, System::StringComparison::InvariantCultureIgnoreCase))
            {
                mep->Value = value;
                return System::MakeSharedPtr(this);
            }
        }
    }
    this->Parameters->Add(System::MakeObject<MEP>(key, value));
    return System::MakeSharedPtr(this);
}

System::SharedPtr<AudioTrackState> AudioTrackState::Param(System::String key, bool value)
{
    return this->Param(key, (float)(value ? 1 : 0));
}

float AudioTrackState::GetParam(System::String key)
{
    
    {
        auto mep_enumerator = (this->Parameters)->GetEnumerator();
        while (mep_enumerator->MoveNext())
        {
            auto&& mep = mep_enumerator->get_Current();
            
            if (mep->Key != nullptr && mep->Key.Equals(key, System::StringComparison::InvariantCultureIgnoreCase))
            {
                return mep->Value;
            }
        }
    }
    return 0.f;
}

System::SharedPtr<AudioTrackState> AudioTrackState::Clone()
{
    System::SharedPtr<AudioTrackState> audioTrackState = System::MakeObject<AudioTrackState>();
    audioTrackState->set_Event(this->get_Event());
    
    {
        auto mep_enumerator = (this->Parameters)->GetEnumerator();
        while (mep_enumerator->MoveNext())
        {
            auto&& mep = mep_enumerator->get_Current();
            
            audioTrackState->Parameters->Add(System::MakeObject<MEP>(mep->Key, mep->Value));
        }
    }
    return audioTrackState;
}

AudioTrackState::~AudioTrackState()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void AudioTrackState::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::AudioTrackState::Parameters", this->Parameters);
}
#endif

} // namespace Celeste
