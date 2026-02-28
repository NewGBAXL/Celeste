#pragma once

#include <system/array.h>
#include <system/action.h>
#include <cstdint>

#include "Session.h"
#include "Player.h"
#include "MountainCamera.h"
#include "Monocle/Scene.h"
#include "Level.h"
#include "AreaMode.h"

namespace Celeste
{
class AreaKey;
class AudioState;
class CheckpointData;
class ModeProperties;
class Player;
class PlayerInventory;
class Session;
} // namespace Celeste
namespace Monocle
{
class Scene;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class List;
} // namespace Generic
} // namespace Collections
namespace Xml
{
class XmlElement;
} // namespace Xml
} // namespace System

namespace Celeste {

// Token: 0x020002A9 RID: 681
class AreaData : public System::Object
{
    typedef AreaData ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::SharedPtr<System::Xml::XmlElement> get_CompleteScreenXml();
    
    static System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<AreaData>>> Areas;
    System::String Name;
    System::String Icon;
    int32_t ID;
    bool Interlude;
    bool CanFullClear;
    bool IsFinal;
    System::String CompleteScreenName;
    System::ArrayPtr<System::SharedPtr<ModeProperties>> Mode;
    int32_t CassetteCheckpointIndex;
    Microsoft::Xna::Framework::Color TitleBaseColor;
    Microsoft::Xna::Framework::Color TitleAccentColor;
    Microsoft::Xna::Framework::Color TitleTextColor;
    Player::IntroTypes IntroType;
    bool Dreaming;
    System::String ColorGrade;
    System::Action<System::SharedPtr<Monocle::Scene>, bool, System::Action<>> Wipe;
    float DarknessAlpha;
    float BloomBase;
    float BloomStrength;
    System::Action<System::SharedPtr<Level>> OnLevelBegin;
    System::String Jumpthru;
    System::String Spike;
    System::String CrumbleBlock;
    System::String WoodPlatform;
    Microsoft::Xna::Framework::Color CassseteNoteColor;
    System::ArrayPtr<Microsoft::Xna::Framework::Color> CobwebColor;
    System::String CassetteSong;
    Session::CoreModes CoreMode;
    int32_t MountainState;
    MountainCamera MountainIdle;
    MountainCamera MountainSelect;
    MountainCamera MountainZoom;
    Microsoft::Xna::Framework::Vector3 MountainCursor;
    float MountainCursorScale;
    
    static System::SharedPtr<ModeProperties> GetMode(AreaKey area);
    static System::SharedPtr<ModeProperties> GetMode(int32_t id, AreaMode mode = Celeste::AreaMode::Normal);
    static void _anonymous_method_0(System::SharedPtr<Monocle::Scene> scene, bool wipeIn, System::Action<> onComplete);
    static void _anonymous_method_1(System::SharedPtr<Monocle::Scene> scene, bool wipeIn, System::Action<> onComplete);
    static void _anonymous_method_2(System::SharedPtr<Monocle::Scene> scene, bool wipeIn, System::Action<> onComplete);
    static void _anonymous_method_3(System::SharedPtr<Level> level);
    static void _anonymous_method_4(System::SharedPtr<Monocle::Scene> scene, bool wipeIn, System::Action<> onComplete);
    static void _anonymous_method_5(System::SharedPtr<Monocle::Scene> scene, bool wipeIn, System::Action<> onComplete);
    static void _anonymous_method_6(System::SharedPtr<Monocle::Scene> scene, bool wipeIn, System::Action<> onComplete);
    static void _anonymous_method_7(System::SharedPtr<Level> level);
    static void _anonymous_method_8(System::SharedPtr<Monocle::Scene> scene, bool wipeIn, System::Action<> onComplete);
    static void _anonymous_method_9(System::SharedPtr<Monocle::Scene> scene, bool wipeIn, System::Action<> onComplete);
    static void _anonymous_method_10(System::SharedPtr<Monocle::Scene> scene, bool wipeIn, System::Action<> onComplete);
    static void _anonymous_method_11(System::SharedPtr<Monocle::Scene> scene, bool wipeIn, System::Action<> onComplete);
    static void _anonymous_method_12(System::SharedPtr<Monocle::Scene> scene, bool wipeIn, System::Action<> onComplete);
    static void Load();
    static void ReloadMountainViews();
    static bool IsPoemRemix(System::String id);
    static int32_t GetCheckpointID(AreaKey area, System::String level);
    static System::SharedPtr<CheckpointData> GetCheckpoint(AreaKey area, System::String level);
    static System::String GetCheckpointName(AreaKey area, System::String level);
    static PlayerInventory GetCheckpointInventory(AreaKey area, System::String level);
    static bool GetCheckpointDreaming(AreaKey area, System::String level);
    static Session::CoreModes GetCheckpointCoreMode(AreaKey area, System::String level);
    static System::SharedPtr<AudioState> GetCheckpointAudioState(AreaKey area, System::String level);
    static System::String GetCheckpointColorGrading(AreaKey area, System::String level);
    static void Unload();
    static System::SharedPtr<AreaData> Get(System::SharedPtr<Monocle::Scene> scene);
    static System::SharedPtr<AreaData> Get(System::SharedPtr<Session> session);
    static System::SharedPtr<AreaData> Get(AreaKey area);
    static System::SharedPtr<AreaData> Get(int32_t id);
    void DoScreenWipe(System::SharedPtr<Monocle::Scene> scene, bool wipeIn, System::Action<> onComplete = nullptr);
    bool HasMode(AreaMode mode);
    
    AreaData();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Celeste


