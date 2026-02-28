#include "AudioState.h"

#include <system/scope_guard.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator.h>

#include "MEP.h"
#include "FMOD/Studio/EventInstance.h"
#include "FMOD/RESULT.h"
#include "AudioTrackState.h"
#include "Audio.h"

namespace Celeste {

RTTI_INFO_IMPL_HASH(3282261444u, ::Celeste::AudioState, ThisTypeBaseTypesInfo);

System::ArrayPtr<System::String> AudioState::LayerParameters;

AudioState::__StaticConstructor__ AudioState::s_constructor__;

AudioState::AudioState() : Music(System::MakeObject<AudioTrackState>())
    , Ambience(System::MakeObject<AudioTrackState>())
{
}

AudioState::AudioState(System::SharedPtr<AudioTrackState> music, System::SharedPtr<AudioTrackState> ambience)
    : Music(System::MakeObject<AudioTrackState>()), Ambience(System::MakeObject<AudioTrackState>())
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    if (music != nullptr)
    {
        this->Music = music->Clone();
    }
    if (ambience != nullptr)
    {
        this->Ambience = ambience->Clone();
    }
}

AudioState::AudioState(System::String music, System::String ambience) : Music(System::MakeObject<AudioTrackState>())
    , Ambience(System::MakeObject<AudioTrackState>())
{
    this->Music->set_Event(music);
    this->Ambience->set_Event(ambience);
}

void AudioState::Apply(bool forceSixteenthNoteHack /* = false*/)
{
    bool flag = Audio::SetMusic(this->Music->get_Event(), false, true);
    if (Audio::get_CurrentMusicEventInstance() != nullptr)
    {
        
        {
            auto mep_enumerator = (this->Music->Parameters)->GetEnumerator();
            while (mep_enumerator->MoveNext())
            {
                auto&& mep = mep_enumerator->get_Current();
                
                if (!(mep->Key == u"sixteenth_note") || forceSixteenthNoteHack)
                {
                    Audio::SetParameter(Audio::get_CurrentMusicEventInstance(), mep->Key, mep->Value);
                }
            }
        }
        if (flag)
        {
            Audio::get_CurrentMusicEventInstance()->start();
        }
    }
    flag = Audio::SetAmbience(this->Ambience->get_Event(), false);
    if (Audio::get_CurrentAmbienceEventInstance() != nullptr)
    {
        
        {
            auto mep2_enumerator = (this->Ambience->Parameters)->GetEnumerator();
            while (mep2_enumerator->MoveNext())
            {
                auto&& mep2 = mep2_enumerator->get_Current();
                
                Audio::SetParameter(Audio::get_CurrentAmbienceEventInstance(), mep2->Key, mep2->Value);
            }
        }
        if (flag)
        {
            Audio::get_CurrentAmbienceEventInstance()->start();
        }
    }
}

void AudioState::Stop(bool allowFadeOut /* = true*/)
{
    Audio::SetMusic(nullptr, false, allowFadeOut);
    Audio::SetAmbience(nullptr, true);
}

System::SharedPtr<AudioState> AudioState::Clone()
{
    return [&]{ auto tmp_0 = System::MakeObject<AudioState>(); tmp_0->Music = this->Music->Clone(); tmp_0->Ambience = this->Ambience->Clone(); return tmp_0; }();
}

AudioState::__StaticConstructor__::__StaticConstructor__()
{
    LayerParameters = System::MakeArray<System::String>({u"layer0", u"layer1", u"layer2", u"layer3", u"layer4", u"layer5", u"layer6", u"layer7", u"layer8", u"layer9"});
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void AudioState::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::AudioState::Music", this->Music);
    result.Add("Celeste::AudioState::Ambience", this->Ambience);
}
#endif

} // namespace Celeste
