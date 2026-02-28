#pragma once

#include <system/string.h>
#include <system/nullable.h>

#include "FMOD/Studio/_3D_ATTRIBUTES.h"

namespace FMOD
{
enum class RESULT;
namespace Studio
{
class Bank;
class EventDescription;
class EventInstance;
class System;
} // namespace Studio
} // namespace FMOD
namespace Microsoft
{
namespace Xna
{
namespace Framework
{
class Vector3;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Camera;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename, typename> class Dictionary;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x0200030E RID: 782
class Audio
{
    typedef Audio ThisType;
    
public:

    class Banks
    {
        typedef Banks ThisType;
        
    public:
    
        static System::SharedPtr<FMOD::Studio::Bank> Master;
        static System::SharedPtr<FMOD::Studio::Bank> Music;
        static System::SharedPtr<FMOD::Studio::Bank> Sfxs;
        static System::SharedPtr<FMOD::Studio::Bank> UI;
        static System::SharedPtr<FMOD::Studio::Bank> DlcMusic;
        static System::SharedPtr<FMOD::Studio::Bank> DlcSfxs;
        
        static System::SharedPtr<FMOD::Studio::Bank> Load(System::String name, bool loadStrings);
        
    public:
        Banks() = delete;
    };
    
    
public:

    static System::SharedPtr<FMOD::Studio::EventInstance> get_CurrentMusicEventInstance();
    static System::SharedPtr<FMOD::Studio::EventInstance> get_CurrentAmbienceEventInstance();
    static float get_MusicVolume();
    static void set_MusicVolume(float value);
    static float get_SfxVolume();
    static void set_SfxVolume(float value);
    static bool get_PauseMusic();
    static void set_PauseMusic(bool value);
    static bool get_PauseGameplaySfx();
    static void set_PauseGameplaySfx(bool value);
    static bool get_PauseUISfx();
    static void set_PauseUISfx(bool value);
    static bool get_MusicUnderwater();
    static void set_MusicUnderwater(bool value);
    
    static System::SharedPtr<System::Collections::Generic::Dictionary<System::String, System::SharedPtr<FMOD::Studio::EventDescription>>> cachedEventDescriptions;
    static System::String CurrentMusic;
    
    static void Init();
    static void Update();
    static void Unload();
    static void SetListenerPosition(Microsoft::Xna::Framework::Vector3 forward, Microsoft::Xna::Framework::Vector3 up, Microsoft::Xna::Framework::Vector3 position);
    static void SetCamera(System::SharedPtr<Monocle::Camera> camera);
    static System::SharedPtr<FMOD::Studio::EventInstance> Play(System::String path);
    static System::SharedPtr<FMOD::Studio::EventInstance> Play(System::String path, System::String param, float value);
    static System::SharedPtr<FMOD::Studio::EventInstance> Play(System::String path, Microsoft::Xna::Framework::Vector2 position);
    static System::SharedPtr<FMOD::Studio::EventInstance> Play(System::String path, Microsoft::Xna::Framework::Vector2 position, System::String param, float value);
    static System::SharedPtr<FMOD::Studio::EventInstance> Play(System::String path, Microsoft::Xna::Framework::Vector2 position, System::String param, float value, System::String param2, float value2);
    static System::SharedPtr<FMOD::Studio::EventInstance> Loop(System::String path);
    static System::SharedPtr<FMOD::Studio::EventInstance> Loop(System::String path, System::String param, float value);
    static System::SharedPtr<FMOD::Studio::EventInstance> Loop(System::String path, Microsoft::Xna::Framework::Vector2 position);
    static System::SharedPtr<FMOD::Studio::EventInstance> Loop(System::String path, Microsoft::Xna::Framework::Vector2 position, System::String param, float value);
    static void Pause(System::SharedPtr<FMOD::Studio::EventInstance> instance);
    static void Resume(System::SharedPtr<FMOD::Studio::EventInstance> instance);
    static void Position(System::SharedPtr<FMOD::Studio::EventInstance> instance, Microsoft::Xna::Framework::Vector2 position);
    static void SetParameter(System::SharedPtr<FMOD::Studio::EventInstance> instance, System::String param, float value);
    static void Stop(System::SharedPtr<FMOD::Studio::EventInstance> instance, bool allowFadeOut = true);
    static System::SharedPtr<FMOD::Studio::EventInstance> CreateInstance(System::String path, System::Nullable<Microsoft::Xna::Framework::Vector2> position = nullptr);
    static System::SharedPtr<FMOD::Studio::EventDescription> GetEventDescription(System::String path);
    static void ReleaseUnusedDescriptions();
    static System::String GetEventName(System::SharedPtr<FMOD::Studio::EventInstance> instance);
    static bool IsPlaying(System::SharedPtr<FMOD::Studio::EventInstance> instance);
    static bool BusPaused(System::String path, System::Nullable<bool> pause = nullptr);
    static bool BusMuted(System::String path, System::Nullable<bool> mute);
    static void BusStopAll(System::String path, bool immediate = false);
    static float VCAVolume(System::String path, System::Nullable<float> volume = nullptr);
    static System::SharedPtr<FMOD::Studio::EventInstance> CreateSnapshot(System::String name, bool start = true);
    static void ResumeSnapshot(System::SharedPtr<FMOD::Studio::EventInstance> snapshot);
    static bool IsSnapshotRunning(System::SharedPtr<FMOD::Studio::EventInstance> snapshot);
    static void EndSnapshot(System::SharedPtr<FMOD::Studio::EventInstance> snapshot);
    static void ReleaseSnapshot(System::SharedPtr<FMOD::Studio::EventInstance> snapshot);
    static bool SetMusic(System::String path, bool startPlaying = true, bool allowFadeOut = true);
    static bool SetAmbience(System::String path, bool startPlaying = true);
    static void SetMusicParam(System::String path, float value);
    static void SetAltMusic(System::String path);
    
protected:

    static void CheckFmod(FMOD::RESULT result);
    
private:

    static System::SharedPtr<FMOD::Studio::System> system;
    static FMOD::Studio::_3D_ATTRIBUTES attributes3d;
    static System::SharedPtr<Monocle::Camera> currentCamera;
    static bool ready;
    static System::SharedPtr<FMOD::Studio::EventInstance> currentMusicEvent;
    static System::SharedPtr<FMOD::Studio::EventInstance> currentAltMusicEvent;
    static System::SharedPtr<FMOD::Studio::EventInstance> currentAmbientEvent;
    static System::SharedPtr<FMOD::Studio::EventInstance> mainDownSnapshot;
    static bool musicUnderwater;
    static System::SharedPtr<FMOD::Studio::EventInstance> musicUnderwaterSnapshot;
    
    static void StartMainDownSnapshot();
    static void EndMainDownSnapshot();
    
public:
    Audio() = delete;
};

} // namespace Celeste


