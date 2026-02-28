#pragma once

#include <system/nullable.h>
#include <system/array.h>

#include "PlayerInventory.h"
#include "EntityID.h"
#include "AreaKey.h"

namespace Celeste
{
class AreaStats;
class AudioState;
class LevelData;
class MapData;
} // namespace Celeste
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class HashSet;
template <typename> class List;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000319 RID: 793
class Session : public System::Object
{
    typedef Session ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    enum class CoreModes
    {
        None,
        Hot,
        Cold
    };
    
    
public:

    class Counter : public System::Object
    {
        typedef Counter ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        System::String Key;
        int32_t Value;
        
        Counter();
        
    };
    
    
public:

    System::SharedPtr<Celeste::MapData> get_MapData();
    System::SharedPtr<Celeste::LevelData> get_LevelData();
    bool get_FullClear();
    bool get_ShouldAdvance();
    bool get_HasAllSummitGems();
    
    AreaKey Area;
    System::Nullable<Microsoft::Xna::Framework::Vector2> RespawnPoint;
    System::SharedPtr<AudioState> Audio;
    PlayerInventory Inventory;
    System::SharedPtr<System::Collections::Generic::HashSet<System::String>> Flags;
    System::SharedPtr<System::Collections::Generic::HashSet<System::String>> LevelFlags;
    System::SharedPtr<System::Collections::Generic::HashSet<EntityID>> Strawberries;
    System::SharedPtr<System::Collections::Generic::HashSet<EntityID>> DoNotLoad;
    System::SharedPtr<System::Collections::Generic::HashSet<EntityID>> Keys;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Session::Counter>>> Counters;
    System::ArrayPtr<bool> SummitGems;
    System::SharedPtr<AreaStats> OldStats;
    bool UnlockedCSide;
    System::String FurthestSeenLevel;
    bool BeatBestTime;
    System::String Level;
    int64_t Time;
    bool StartedFromBeginning;
    int32_t Deaths;
    int32_t Dashes;
    int32_t DashesAtLevelStart;
    int32_t DeathsInCurrentLevel;
    bool InArea;
    System::String StartCheckpoint;
    bool FirstLevel;
    bool Cassette;
    bool HeartGem;
    bool Dreaming;
    System::String ColorGrade;
    float LightingAlphaAdd;
    float BloomBaseAdd;
    float DarkRoomAlpha;
    Session::CoreModes CoreMode;
    bool GrabbedGolden;
    bool HitCheckpoint;
    bool JustStarted;
    
    Session(AreaKey area, System::String checkpoint = nullptr, System::SharedPtr<AreaStats> oldStats = nullptr);
    
    System::SharedPtr<Session> Restart(System::String intoLevel = nullptr);
    void UpdateLevelStartDashes();
    Microsoft::Xna::Framework::Vector2 GetSpawnPoint(Microsoft::Xna::Framework::Vector2 from);
    bool GetFlag(System::String flag);
    void SetFlag(System::String flag, bool setTo = true);
    int32_t GetCounter(System::String counter);
    void SetCounter(System::String counter, int32_t value);
    void IncrementCounter(System::String counter);
    bool GetLevelFlag(System::String level);
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    Session();
    
    MEMBER_FUNCTION_MAKE_OBJECT_DECLARATION(Session, CODEPORTING_ARGS());
    
};

} // namespace Celeste


