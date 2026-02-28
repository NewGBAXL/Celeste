#pragma once

#include <system/date_time.h>
#include <system/array.h>
#include <cstdint>

#include "Assists.h"
#include "AreaKey.h"

namespace Celeste
{
class AreaStats;
class EntityID;
class Session;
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

// Token: 0x02000318 RID: 792
class SaveData : public System::Object
{
    typedef SaveData ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    int32_t get_UnlockedModes();
    int32_t get_MaxArea();
    int32_t get_MaxAssistArea();
    int32_t get_TotalHeartGems();
    int32_t get_TotalCassettes();
    int32_t get_TotalCompletions();
    bool get_HasAllFullClears();
    int32_t get_CompletionPercent();
    
    static const int32_t MaxStrawberries;
    static const int32_t MaxGoldenStrawberries;
    static const int32_t MaxStrawberriesDLC;
    static const int32_t MaxHeartGems;
    static const int32_t MaxCassettes;
    static const int32_t MaxCompletions;
    static System::SharedPtr<SaveData> Instance;
    System::String Version;
    System::String Name;
    int64_t Time;
    System::DateTime LastSave;
    bool CheatMode;
    bool AssistMode;
    bool VariantMode;
    Celeste::Assists Assists;
    System::String TheoSisterName;
    int32_t UnlockedAreas;
    int32_t TotalDeaths;
    int32_t TotalStrawberries;
    int32_t TotalGoldenStrawberries;
    int32_t TotalJumps;
    int32_t TotalWallJumps;
    int32_t TotalDashes;
    System::SharedPtr<System::Collections::Generic::HashSet<System::String>> Flags;
    System::SharedPtr<System::Collections::Generic::List<System::String>> Poem;
    System::ArrayPtr<bool> SummitGems;
    bool RevealedChapter9;
    AreaKey LastArea;
    System::SharedPtr<Session> CurrentSession;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<AreaStats>>> Areas;
    int32_t FileSlot;
    bool DoNotSave;
    bool DebugMode;
    
    static void Start(System::SharedPtr<SaveData> data, int32_t slot);
    static System::String GetFilename(int32_t slot);
    static System::String GetFilename();
    static void InitializeDebugMode(bool loadExisting = true);
    static bool TryDelete(int32_t slot);
    void AfterInitialize();
    void AssistModeChecks();
    static void NoFileAssistChecks();
    void BeforeSave();
    void StartSession(System::SharedPtr<Session> session);
    void AddDeath(AreaKey area);
    void AddStrawberry(AreaKey area, EntityID strawberry, bool golden);
    void AddStrawberry(EntityID strawberry, bool golden);
    bool CheckStrawberry(AreaKey area, EntityID strawberry);
    bool CheckStrawberry(EntityID strawberry);
    void AddTime(AreaKey area, int64_t time);
    void RegisterHeartGem(AreaKey area);
    void RegisterCassette(AreaKey area);
    bool RegisterPoemEntry(System::String id);
    void RegisterSummitGem(int32_t id);
    void RegisterCompletion(System::SharedPtr<Session> session);
    bool SetCheckpoint(AreaKey area, System::String level);
    bool HasCheckpoint(AreaKey area, System::String level);
    bool FoundAnyCheckpoints(AreaKey area);
    System::SharedPtr<System::Collections::Generic::HashSet<System::String>> GetCheckpoints(AreaKey area);
    bool HasFlag(System::String flag);
    void SetFlag(System::String flag);
    
    SaveData();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Celeste


