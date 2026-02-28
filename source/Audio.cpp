#include "Audio.h"

#include <system/string_comparison.h>
#include <system/object_ext.h>
#include <system/io/path.h>
#include <system/exceptions.h>
#include <system/enum_helpers.h>
#include <system/default.h>
#include <system/collections/list.h>
#include <system/collections/keyvalue_pair.h>
#include <system/collections/ienumerator.h>
#include <system/collections/dictionary.h>
#include <cstdint>

#include "Settings.h"
#include "SaveData.h"
#include "Monocle/Engine.h"
#include "Monocle/Camera.h"
#include "FMOD/VECTOR.h"
#include "FMOD/Studio/VCA.h"
#include "FMOD/Studio/System.h"
#include "FMOD/Studio/STOP_MODE.h"
#include "FMOD/Studio/PLAYBACK_STATE.h"
#include "FMOD/Studio/LOAD_BANK_FLAGS.h"
#include "FMOD/Studio/INITFLAGS_.h"
#include "FMOD/Studio/EventInstance.h"
#include "FMOD/Studio/EventDescription.h"
#include "FMOD/Studio/Bus.h"
#include "FMOD/Studio/Bank.h"
#include "FMOD/RESULT.h"
#include "FMOD/INITFLAGS.h"
#include "Assists.h"


using namespace FMOD;
using namespace FMOD::Studio;
using namespace Monocle;
namespace Celeste {

System::SharedPtr<FMOD::Studio::Bank> Audio::Banks::Master;
System::SharedPtr<FMOD::Studio::Bank> Audio::Banks::Music;
System::SharedPtr<FMOD::Studio::Bank> Audio::Banks::Sfxs;
System::SharedPtr<FMOD::Studio::Bank> Audio::Banks::UI;
System::SharedPtr<FMOD::Studio::Bank> Audio::Banks::DlcMusic;
System::SharedPtr<FMOD::Studio::Bank> Audio::Banks::DlcSfxs;

System::SharedPtr<FMOD::Studio::Bank> Audio::Banks::Load(System::String name, bool loadStrings)
{
    System::String str = System::IO::Path::Combine(Engine::get_ContentDirectory(), u"FMOD", u"Desktop", name);
    System::SharedPtr<Bank> bank;
    Audio::CheckFmod(Audio::system->loadBankFile(str + u".bank", FMOD::Studio::LOAD_BANK_FLAGS::NORMAL, bank));
    bank->loadSampleData();
    if (loadStrings)
    {
        System::SharedPtr<Bank> bank2;
        Audio::CheckFmod(Audio::system->loadBankFile(str + u".strings.bank", FMOD::Studio::LOAD_BANK_FLAGS::NORMAL, bank2));
    }
    return bank;
}


System::SharedPtr<FMOD::Studio::System> Audio::system;
FMOD::Studio::_3D_ATTRIBUTES Audio::attributes3d = System::Default<FMOD::Studio::_3D_ATTRIBUTES>();
System::SharedPtr<System::Collections::Generic::Dictionary<System::String, System::SharedPtr<FMOD::Studio::EventDescription>>> Audio::cachedEventDescriptions = System::MakeObject<System::Collections::Generic::Dictionary<System::String, System::SharedPtr<EventDescription>>>();
System::SharedPtr<Monocle::Camera> Audio::currentCamera;
bool Audio::ready = false;
System::SharedPtr<FMOD::Studio::EventInstance> Audio::currentMusicEvent;
System::SharedPtr<FMOD::Studio::EventInstance> Audio::currentAltMusicEvent;
System::SharedPtr<FMOD::Studio::EventInstance> Audio::currentAmbientEvent;
System::SharedPtr<FMOD::Studio::EventInstance> Audio::mainDownSnapshot;
System::String Audio::CurrentMusic = u"";
bool Audio::musicUnderwater = false;
System::SharedPtr<FMOD::Studio::EventInstance> Audio::musicUnderwaterSnapshot;

System::SharedPtr<FMOD::Studio::EventInstance> Audio::get_CurrentMusicEventInstance()
{
    return Audio::currentMusicEvent;
}

System::SharedPtr<FMOD::Studio::EventInstance> Audio::get_CurrentAmbienceEventInstance()
{
    return Audio::currentAmbientEvent;
}

float Audio::get_MusicVolume()
{
    return Audio::VCAVolume(u"vca:/music", nullptr);
}

void Audio::set_MusicVolume(float value)
{
    Audio::VCAVolume(u"vca:/music", System::Nullable<float>(value));
}

float Audio::get_SfxVolume()
{
    return Audio::VCAVolume(u"vca:/gameplay_sfx", nullptr);
}

void Audio::set_SfxVolume(float value)
{
    Audio::VCAVolume(u"vca:/gameplay_sfx", System::Nullable<float>(value));
    Audio::VCAVolume(u"vca:/ui_sfx", System::Nullable<float>(value));
}

bool Audio::get_PauseMusic()
{
    return Audio::BusPaused(u"bus:/music", nullptr);
}

void Audio::set_PauseMusic(bool value)
{
    Audio::BusPaused(u"bus:/music", System::Nullable<bool>(value));
}

bool Audio::get_PauseGameplaySfx()
{
    return Audio::BusPaused(u"bus:/gameplay_sfx", nullptr);
}

void Audio::set_PauseGameplaySfx(bool value)
{
    Audio::BusPaused(u"bus:/gameplay_sfx", System::Nullable<bool>(value));
    Audio::BusPaused(u"bus:/music/stings", System::Nullable<bool>(value));
}

bool Audio::get_PauseUISfx()
{
    return Audio::BusPaused(u"bus:/ui_sfx", nullptr);
}

void Audio::set_PauseUISfx(bool value)
{
    Audio::BusPaused(u"bus:/ui_sfx", System::Nullable<bool>(value));
}

bool Audio::get_MusicUnderwater()
{
    return Audio::musicUnderwater;
}

void Audio::set_MusicUnderwater(bool value)
{
    if (Audio::musicUnderwater != value)
    {
        Audio::musicUnderwater = value;
        if (Audio::musicUnderwater)
        {
            if (Audio::musicUnderwaterSnapshot == nullptr)
            {
                Audio::musicUnderwaterSnapshot = Audio::CreateSnapshot(u"snapshot:/underwater", true);
                return;
            }
            Audio::ResumeSnapshot(Audio::musicUnderwaterSnapshot);
            return;
        }
        else
        {
            Audio::EndSnapshot(Audio::musicUnderwaterSnapshot);
        }
    }
}

void Audio::Init()
{
    FMOD::Studio::INITFLAGS studioFlags = FMOD::Studio::INITFLAGS::NORMAL;
    if (Settings::Instance->LaunchWithFMODLiveUpdate)
    {
        studioFlags = FMOD::Studio::INITFLAGS::LIVEUPDATE;
    }
    Audio::CheckFmod(FMOD::Studio::System::create(Audio::system));
    Audio::CheckFmod(Audio::system->initialize(1024, studioFlags, FMOD::INITFLAGS::NORMAL, IntPtrZero));
    Audio::attributes3d.forward = [&]{ auto tmp_0 = VECTOR(); tmp_0.x = 0.f; tmp_0.y = 0.f; tmp_0.z = 1.f; return tmp_0; }();
    Audio::attributes3d.up = [&]{ auto tmp_1 = VECTOR(); tmp_1.x = 0.f; tmp_1.y = 1.f; tmp_1.z = 0.f; return tmp_1; }();
    Audio::SetListenerPosition(Microsoft::Xna::Framework::Vector3(0.f, 0.f, 1.f), Microsoft::Xna::Framework::Vector3(0.f, 1.f, 0.f), Microsoft::Xna::Framework::Vector3(0.f, 0.f, -345.f));
    Audio::ready = true;
}

void Audio::Update()
{
    if (Audio::system != nullptr && Audio::ready)
    {
        Audio::CheckFmod(Audio::system->update());
    }
}

void Audio::Unload()
{
    if (Audio::system != nullptr)
    {
        Audio::CheckFmod(Audio::system->unloadAll());
        Audio::CheckFmod(Audio::system->release());
        Audio::system.reset();
    }
}

void Audio::SetListenerPosition(Microsoft::Xna::Framework::Vector3 forward, Microsoft::Xna::Framework::Vector3 up, Microsoft::Xna::Framework::Vector3 position)
{
    FMOD::Studio::_3D_ATTRIBUTES attributes = System::Default<FMOD::Studio::_3D_ATTRIBUTES>();
    attributes.forward.x = forward.X;
    attributes.forward.z = forward.Y;
    attributes.forward.z = forward.Z;
    attributes.up.x = up.X;
    attributes.up.y = up.Y;
    attributes.up.z = up.Z;
    attributes.position.x = position.X;
    attributes.position.y = position.Y;
    attributes.position.z = position.Z;
    Audio::system->setListenerAttributes(0, attributes);
}

void Audio::SetCamera(System::SharedPtr<Monocle::Camera> camera)
{
    Audio::currentCamera = camera;
}

void Audio::CheckFmod(FMOD::RESULT result)
{
    if (result != FMOD::RESULT::OK)
    {
        throw System::Exception(System::String(u"FMOD Failed: ") + System::ObjectExt::ToString(result));
    }
}

System::SharedPtr<FMOD::Studio::EventInstance> Audio::Play(System::String path)
{
    System::SharedPtr<EventInstance> eventInstance = Audio::CreateInstance(path, nullptr);
    if (eventInstance != nullptr)
    {
        eventInstance->start();
        eventInstance->release();
    }
    return eventInstance;
}

System::SharedPtr<FMOD::Studio::EventInstance> Audio::Play(System::String path, System::String param, float value)
{
    System::SharedPtr<EventInstance> eventInstance = Audio::CreateInstance(path, nullptr);
    if (eventInstance != nullptr)
    {
        Audio::SetParameter(eventInstance, param, value);
        eventInstance->start();
        eventInstance->release();
    }
    return eventInstance;
}

System::SharedPtr<FMOD::Studio::EventInstance> Audio::Play(System::String path, Microsoft::Xna::Framework::Vector2 position)
{
    System::SharedPtr<EventInstance> eventInstance = Audio::CreateInstance(path, System::Nullable<Microsoft::Xna::Framework::Vector2>(position));
    if (eventInstance != nullptr)
    {
        eventInstance->start();
        eventInstance->release();
    }
    return eventInstance;
}

System::SharedPtr<FMOD::Studio::EventInstance> Audio::Play(System::String path, Microsoft::Xna::Framework::Vector2 position, System::String param, float value)
{
    System::SharedPtr<EventInstance> eventInstance = Audio::CreateInstance(path, System::Nullable<Microsoft::Xna::Framework::Vector2>(position));
    if (eventInstance != nullptr)
    {
        if (param != nullptr)
        {
            eventInstance->setParameterValue(param, value);
        }
        eventInstance->start();
        eventInstance->release();
    }
    return eventInstance;
}

System::SharedPtr<FMOD::Studio::EventInstance> Audio::Play(System::String path, Microsoft::Xna::Framework::Vector2 position, System::String param, float value, System::String param2, float value2)
{
    System::SharedPtr<EventInstance> eventInstance = Audio::CreateInstance(path, System::Nullable<Microsoft::Xna::Framework::Vector2>(position));
    if (eventInstance != nullptr)
    {
        if (param != nullptr)
        {
            eventInstance->setParameterValue(param, value);
        }
        if (param2 != nullptr)
        {
            eventInstance->setParameterValue(param2, value2);
        }
        eventInstance->start();
        eventInstance->release();
    }
    return eventInstance;
}

System::SharedPtr<FMOD::Studio::EventInstance> Audio::Loop(System::String path)
{
    System::SharedPtr<EventInstance> eventInstance = Audio::CreateInstance(path, nullptr);
    if (eventInstance != nullptr)
    {
        eventInstance->start();
    }
    return eventInstance;
}

System::SharedPtr<FMOD::Studio::EventInstance> Audio::Loop(System::String path, System::String param, float value)
{
    System::SharedPtr<EventInstance> eventInstance = Audio::CreateInstance(path, nullptr);
    if (eventInstance != nullptr)
    {
        eventInstance->setParameterValue(param, value);
        eventInstance->start();
    }
    return eventInstance;
}

System::SharedPtr<FMOD::Studio::EventInstance> Audio::Loop(System::String path, Microsoft::Xna::Framework::Vector2 position)
{
    System::SharedPtr<EventInstance> eventInstance = Audio::CreateInstance(path, System::Nullable<Microsoft::Xna::Framework::Vector2>(position));
    if (eventInstance != nullptr)
    {
        eventInstance->start();
    }
    return eventInstance;
}

System::SharedPtr<FMOD::Studio::EventInstance> Audio::Loop(System::String path, Microsoft::Xna::Framework::Vector2 position, System::String param, float value)
{
    System::SharedPtr<EventInstance> eventInstance = Audio::CreateInstance(path, System::Nullable<Microsoft::Xna::Framework::Vector2>(position));
    if (eventInstance != nullptr)
    {
        eventInstance->setParameterValue(param, value);
        eventInstance->start();
    }
    return eventInstance;
}

void Audio::Pause(System::SharedPtr<FMOD::Studio::EventInstance> instance)
{
    if (instance != nullptr)
    {
        instance->setPaused(true);
    }
}

void Audio::Resume(System::SharedPtr<FMOD::Studio::EventInstance> instance)
{
    if (instance != nullptr)
    {
        instance->setPaused(false);
    }
}

void Audio::Position(System::SharedPtr<FMOD::Studio::EventInstance> instance, Microsoft::Xna::Framework::Vector2 position)
{
    if (instance != nullptr)
    {
        Microsoft::Xna::Framework::Vector2 vector = Microsoft::Xna::Framework::Vector2::get_Zero();
        if (Audio::currentCamera != nullptr)
        {
            vector = Audio::currentCamera->get_Position() + Microsoft::Xna::Framework::Vector2(320.f, 180.f) / 2.f;
        }
        float num = position.X - vector.X;
        if (SaveData::Instance != nullptr && SaveData::Instance->Assists.MirrorMode)
        {
            num = -num;
        }
        Audio::attributes3d.position.x = num;
        Audio::attributes3d.position.y = position.Y - vector.Y;
        Audio::attributes3d.position.z = 0.f;
        instance->set3DAttributes(Audio::attributes3d);
    }
}

void Audio::SetParameter(System::SharedPtr<FMOD::Studio::EventInstance> instance, System::String param, float value)
{
    if (instance != nullptr)
    {
        instance->setParameterValue(param, value);
    }
}

void Audio::Stop(System::SharedPtr<FMOD::Studio::EventInstance> instance, bool allowFadeOut /* = true*/)
{
    if (instance != nullptr)
    {
        instance->stop(allowFadeOut ? FMOD::Studio::STOP_MODE::ALLOWFADEOUT : FMOD::Studio::STOP_MODE::IMMEDIATE);
        instance->release();
    }
}

System::SharedPtr<FMOD::Studio::EventInstance> Audio::CreateInstance(System::String path, System::Nullable<Microsoft::Xna::Framework::Vector2> position /* = nullptr*/)
{
    System::SharedPtr<EventDescription> eventDescription = Audio::GetEventDescription(path);
    if (eventDescription != nullptr)
    {
        System::SharedPtr<EventInstance> eventInstance;
        eventDescription->createInstance(eventInstance);
        bool flag;
        eventDescription->is3D(flag);
        if (flag && position != nullptr)
        {
            Audio::Position(eventInstance, position.get_Value());
        }
        return eventInstance;
    }
    return nullptr;
}

System::SharedPtr<FMOD::Studio::EventDescription> Audio::GetEventDescription(System::String path)
{
    System::SharedPtr<EventDescription> eventDescription;
    if (path != nullptr && !Audio::cachedEventDescriptions->TryGetValue(path, eventDescription))
    {
        RESULT event = Audio::system->getEvent(path, eventDescription);
        if (event == FMOD::RESULT::OK)
        {
            eventDescription->loadSampleData();
            Audio::cachedEventDescriptions->Add(path, eventDescription);
        }
        else if (event != FMOD::RESULT::ERR_EVENT_NOTFOUND)
        {
            throw System::Exception(System::String(u"FMOD getEvent failed: ") + System::ObjectExt::ToString(event));
        }
    }
    return eventDescription;
}

void Audio::ReleaseUnusedDescriptions()
{
    System::SharedPtr<System::Collections::Generic::List<System::String>> list = System::MakeObject<System::Collections::Generic::List<System::String>>();
    
    {
        auto keyValuePair_enumerator = (Audio::cachedEventDescriptions)->GetEnumerator();
        while (keyValuePair_enumerator->MoveNext())
        {
            auto&& keyValuePair = keyValuePair_enumerator->get_Current();
            
            int32_t num;
            keyValuePair.get_Value()->getInstanceCount(num);
            if (num <= 0)
            {
                keyValuePair.get_Value()->unloadSampleData();
                list->Add(keyValuePair.get_Key());
            }
        }
    }
    
    {
        auto key_enumerator = (list)->GetEnumerator();
        while (key_enumerator->MoveNext())
        {
            auto&& key = key_enumerator->get_Current();
            
            Audio::cachedEventDescriptions->Remove(key);
        }
    }
}

System::String Audio::GetEventName(System::SharedPtr<FMOD::Studio::EventInstance> instance)
{
    if (instance != nullptr)
    {
        System::SharedPtr<EventDescription> eventDescription;
        instance->getDescription(eventDescription);
        if (eventDescription != nullptr)
        {
            System::String result = u"";
            eventDescription->getPath(result);
            return result;
        }
    }
    return u"";
}

bool Audio::IsPlaying(System::SharedPtr<FMOD::Studio::EventInstance> instance)
{
    if (instance != nullptr)
    {
        PLAYBACK_STATE playback_STATE;
        instance->getPlaybackState(playback_STATE);
        if (playback_STATE == FMOD::Studio::PLAYBACK_STATE::PLAYING || playback_STATE == FMOD::Studio::PLAYBACK_STATE::STARTING)
        {
            return true;
        }
    }
    return false;
}

bool Audio::BusPaused(System::String path, System::Nullable<bool> pause /* = nullptr*/)
{
    bool result = false;
    System::SharedPtr<Bus> bus;
    if (Audio::system != nullptr && Audio::system->getBus(path, bus) == FMOD::RESULT::OK)
    {
        if (pause != nullptr)
        {
            bus->setPaused(pause.get_Value());
        }
        bus->getPaused(result);
    }
    return result;
}

bool Audio::BusMuted(System::String path, System::Nullable<bool> mute)
{
    bool result = false;
    System::SharedPtr<Bus> bus;
    if (Audio::system->getBus(path, bus) == FMOD::RESULT::OK)
    {
        if (mute != nullptr)
        {
            bus->setMute(mute.get_Value());
        }
        bus->getPaused(result);
    }
    return result;
}

void Audio::BusStopAll(System::String path, bool immediate /* = false*/)
{
    System::SharedPtr<Bus> bus;
    if (Audio::system != nullptr && Audio::system->getBus(path, bus) == FMOD::RESULT::OK)
    {
        bus->stopAllEvents(immediate ? FMOD::Studio::STOP_MODE::IMMEDIATE : FMOD::Studio::STOP_MODE::ALLOWFADEOUT);
    }
}

float Audio::VCAVolume(System::String path, System::Nullable<float> volume /* = nullptr*/)
{
    System::SharedPtr<VCA> vca2;
    bool vca = Audio::system->getVCA(path, vca2) != FMOD::RESULT::OK;
    float result = 1.f;
    float num = 1.f;
    if (!vca)
    {
        if (volume != nullptr)
        {
            vca2->setVolume(volume.get_Value());
        }
        vca2->getVolume(result, num);
    }
    return result;
}

System::SharedPtr<FMOD::Studio::EventInstance> Audio::CreateSnapshot(System::String name, bool start /* = true*/)
{
    System::SharedPtr<EventDescription> eventDescription;
    Audio::system->getEvent(name, eventDescription);
    if (eventDescription == nullptr)
    {
        throw System::Exception(System::String(u"Snapshot ") + name + u" doesn't exist");
    }
    System::SharedPtr<EventInstance> eventInstance;
    eventDescription->createInstance(eventInstance);
    if (start)
    {
        eventInstance->start();
    }
    return eventInstance;
}

void Audio::ResumeSnapshot(System::SharedPtr<FMOD::Studio::EventInstance> snapshot)
{
    if (snapshot != nullptr)
    {
        snapshot->start();
    }
}

bool Audio::IsSnapshotRunning(System::SharedPtr<FMOD::Studio::EventInstance> snapshot)
{
    if (snapshot != nullptr)
    {
        PLAYBACK_STATE playback_STATE;
        snapshot->getPlaybackState(playback_STATE);
        return playback_STATE == FMOD::Studio::PLAYBACK_STATE::PLAYING || playback_STATE == FMOD::Studio::PLAYBACK_STATE::STARTING || playback_STATE == FMOD::Studio::PLAYBACK_STATE::SUSTAINING;
    }
    return false;
}

void Audio::EndSnapshot(System::SharedPtr<FMOD::Studio::EventInstance> snapshot)
{
    if (snapshot != nullptr)
    {
        snapshot->stop(FMOD::Studio::STOP_MODE::ALLOWFADEOUT);
    }
}

void Audio::ReleaseSnapshot(System::SharedPtr<FMOD::Studio::EventInstance> snapshot)
{
    if (snapshot != nullptr)
    {
        snapshot->stop(FMOD::Studio::STOP_MODE::ALLOWFADEOUT);
        snapshot->release();
    }
}

bool Audio::SetMusic(System::String path, bool startPlaying /* = true*/, bool allowFadeOut /* = true*/)
{
    if (System::String::IsNullOrEmpty(path) || path == u"null")
    {
        Audio::Stop(Audio::currentMusicEvent, allowFadeOut);
        Audio::currentMusicEvent.reset();
        Audio::CurrentMusic = u"";
    }
    else if (!Audio::CurrentMusic.Equals(path, System::StringComparison::OrdinalIgnoreCase))
    {
        Audio::Stop(Audio::currentMusicEvent, allowFadeOut);
        System::SharedPtr<EventInstance> eventInstance = Audio::CreateInstance(path, nullptr);
        if (eventInstance != nullptr && startPlaying)
        {
            eventInstance->start();
        }
        Audio::currentMusicEvent = eventInstance;
        Audio::CurrentMusic = Audio::GetEventName(eventInstance);
        return true;
    }
    return false;
}

bool Audio::SetAmbience(System::String path, bool startPlaying /* = true*/)
{
    if (System::String::IsNullOrEmpty(path) || path == u"null")
    {
        Audio::Stop(Audio::currentAmbientEvent, true);
        Audio::currentAmbientEvent.reset();
    }
    else if (!Audio::GetEventName(Audio::currentAmbientEvent).Equals(path, System::StringComparison::OrdinalIgnoreCase))
    {
        Audio::Stop(Audio::currentAmbientEvent, true);
        System::SharedPtr<EventInstance> eventInstance = Audio::CreateInstance(path, nullptr);
        if (eventInstance != nullptr && startPlaying)
        {
            eventInstance->start();
        }
        Audio::currentAmbientEvent = eventInstance;
        return true;
    }
    return false;
}

void Audio::SetMusicParam(System::String path, float value)
{
    if (Audio::currentMusicEvent != nullptr)
    {
        Audio::currentMusicEvent->setParameterValue(path, value);
    }
}

void Audio::SetAltMusic(System::String path)
{
    if (System::String::IsNullOrEmpty(path))
    {
        Audio::EndSnapshot(Audio::mainDownSnapshot);
        Audio::Stop(Audio::currentAltMusicEvent, true);
        Audio::currentAltMusicEvent.reset();
        return;
    }
    if (!Audio::GetEventName(Audio::currentAltMusicEvent).Equals(path, System::StringComparison::OrdinalIgnoreCase))
    {
        Audio::StartMainDownSnapshot();
        Audio::Stop(Audio::currentAltMusicEvent, true);
        Audio::currentAltMusicEvent = Audio::Loop(path);
    }
}

void Audio::StartMainDownSnapshot()
{
    if (Audio::mainDownSnapshot == nullptr)
    {
        Audio::mainDownSnapshot = Audio::CreateSnapshot(u"snapshot:/music_mains_mute", true);
        return;
    }
    Audio::ResumeSnapshot(Audio::mainDownSnapshot);
}

void Audio::EndMainDownSnapshot()
{
    Audio::EndSnapshot(Audio::mainDownSnapshot);
}

} // namespace Celeste
