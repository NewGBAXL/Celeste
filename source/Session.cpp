#include "Session.h"

#include <system/scope_guard.h>

#include "SaveData.h"
#include "Monocle/Calc.h"
#include "ModeProperties.h"
#include "MapData.h"
#include "LevelData.h"
#include "CheckpointData.h"
#include "AudioTrackState.h"
#include "AudioState.h"
#include "AreaStats.h"
#include "AreaModeStats.h"
#include "AreaMode.h"
#include "AreaData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(171506959u, ::Celeste::Session::Counter, ThisTypeBaseTypesInfo);

Session::Counter::Counter() : Value(0)
{
}


RTTI_INFO_IMPL_HASH(3683992845u, ::Celeste::Session, ThisTypeBaseTypesInfo);

System::SharedPtr<Celeste::MapData> Session::get_MapData()
{
    return AreaData::Areas->idx_get(this->Area.ID)->Mode[(int32_t)this->Area.Mode]->MapData;
}

System::SharedPtr<Celeste::LevelData> Session::get_LevelData()
{
    return this->get_MapData()->Get(this->Level);
}

bool Session::get_FullClear()
{
    return this->Area.Mode == Celeste::AreaMode::Normal && this->Cassette && this->HeartGem && this->Strawberries->get_Count() >= this->get_MapData()->DetectedStrawberries && (this->Area.ID != 7 || this->get_HasAllSummitGems());
}

bool Session::get_ShouldAdvance()
{
    return this->Area.Mode == Celeste::AreaMode::Normal && !this->OldStats->Modes[0]->Completed && this->Area.ID < SaveData::Instance->get_MaxArea();
}

bool Session::get_HasAllSummitGems()
{
    for (int32_t i = 0; i < this->SummitGems->get_Length(); i++)
    {
        if (!this->SummitGems[i])
        {
            return false;
        }
    }
    return true;
}

Session::Session() : Audio(System::MakeObject<AudioState>())
    , Flags(System::MakeObject<System::Collections::Generic::HashSet<System::String>>())
    , LevelFlags(System::MakeObject<System::Collections::Generic::HashSet<System::String>>())
    , Strawberries(System::MakeObject<System::Collections::Generic::HashSet<EntityID>>())
    , DoNotLoad(System::MakeObject<System::Collections::Generic::HashSet<EntityID>>())
    , Keys(System::MakeObject<System::Collections::Generic::HashSet<EntityID>>())
    , Counters(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Session::Counter>>>())
    , UnlockedCSide(false), BeatBestTime(false), Time(0), StartedFromBeginning(false), Deaths(0), Dashes(0)
    , DashesAtLevelStart(0), DeathsInCurrentLevel(0), InArea(false), FirstLevel(true), Cassette(false)
    , HeartGem(false), Dreaming(false), LightingAlphaAdd(0), BloomBaseAdd(0), DarkRoomAlpha(0.75f)
    , CoreMode(((Celeste::Session::CoreModes)0)), GrabbedGolden(false), HitCheckpoint(false), JustStarted(false)
{
    this->SummitGems = System::MakeArray<bool>(6, false);
    
    this->JustStarted = true;
    this->InArea = true;
}

MEMBER_FUNCTION_MAKE_OBJECT_DEFINITION(Session, CODEPORTING_ARGS(), CODEPORTING_ARGS());

Session::Session(AreaKey area, System::String checkpoint /* = nullptr*/, System::SharedPtr<AreaStats> oldStats /* = nullptr*/)
    : Session()
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Area = area;
    this->StartCheckpoint = checkpoint;
    this->ColorGrade = this->get_MapData()->Data->ColorGrade;
    this->Dreaming = AreaData::Areas->idx_get(area.ID)->Dreaming;
    this->Inventory = AreaData::GetCheckpointInventory(area, checkpoint);
    this->CoreMode = AreaData::Areas->idx_get(area.ID)->CoreMode;
    this->FirstLevel = true;
    this->Audio = this->get_MapData()->ModeData->AudioState->Clone();
    if (this->StartCheckpoint == nullptr)
    {
        this->Level = this->get_MapData()->StartLevel()->Name;
        this->StartedFromBeginning = true;
    }
    else
    {
        this->Level = this->StartCheckpoint;
        this->StartedFromBeginning = false;
        this->Dreaming = AreaData::GetCheckpointDreaming(area, checkpoint);
        this->CoreMode = AreaData::GetCheckpointCoreMode(area, checkpoint);
        System::SharedPtr<AudioState> checkpointAudioState = AreaData::GetCheckpointAudioState(area, checkpoint);
        if (checkpointAudioState != nullptr)
        {
            if (checkpointAudioState->Music != nullptr)
            {
                this->Audio->Music = checkpointAudioState->Music->Clone();
            }
            if (checkpointAudioState->Ambience != nullptr)
            {
                this->Audio->Ambience = checkpointAudioState->Ambience->Clone();
            }
        }
        System::String checkpointColorGrading = AreaData::GetCheckpointColorGrading(area, checkpoint);
        if (checkpointColorGrading != nullptr)
        {
            this->ColorGrade = checkpointColorGrading;
        }
        System::SharedPtr<CheckpointData> checkpoint2 = AreaData::GetCheckpoint(area, checkpoint);
        if (checkpoint2 != nullptr && checkpoint2->Flags != nullptr)
        {
            auto flag_enumerator = (checkpoint2->Flags)->GetEnumerator();
            while (flag_enumerator->MoveNext())
            {
                auto&& flag = flag_enumerator->get_Current();
                
                this->SetFlag(flag, true);
            }
        }
    }
    if (oldStats != nullptr)
    {
        this->OldStats = oldStats;
        return;
    }
    this->OldStats = SaveData::Instance->Areas->idx_get(this->Area.ID)->Clone();
}

System::SharedPtr<Session> Session::Restart(System::String intoLevel /* = nullptr*/)
{
    System::SharedPtr<Session> session = System::MakeObject<Session>(this->Area, this->StartCheckpoint, this->OldStats);
    session->UnlockedCSide = this->UnlockedCSide;
    if (intoLevel != nullptr)
    {
        session->Level = intoLevel;
        if (intoLevel != this->get_MapData()->StartLevel()->Name)
        {
            session->StartedFromBeginning = false;
        }
    }
    return session;
}

void Session::UpdateLevelStartDashes()
{
    this->DashesAtLevelStart = this->Dashes;
}

Microsoft::Xna::Framework::Vector2 Session::GetSpawnPoint(Microsoft::Xna::Framework::Vector2 from)
{
    return Calc::ClosestTo(this->get_LevelData()->Spawns, from);
}

bool Session::GetFlag(System::String flag)
{
    return this->Flags->Contains(flag);
}

void Session::SetFlag(System::String flag, bool setTo /* = true*/)
{
    if (setTo)
    {
        this->Flags->TryAdd(flag);
        return;
    }
    this->Flags->Remove(flag);
}

int32_t Session::GetCounter(System::String counter)
{
    for (int32_t i = 0; i < this->Counters->get_Count(); i++)
    {
        if (System::ObjectExt::Equals(this->Counters->idx_get(i)->Key, counter))
        {
            return this->Counters->idx_get(i)->Value;
        }
    }
    return 0;
}

void Session::SetCounter(System::String counter, int32_t value)
{
    for (int32_t i = 0; i < this->Counters->get_Count(); i++)
    {
        if (System::ObjectExt::Equals(this->Counters->idx_get(i)->Key, counter))
        {
            this->Counters->idx_get(i)->Value = value;
            return;
        }
    }
    this->Counters->Add([&]{ auto tmp_0 = System::MakeObject<Session::Counter>(); tmp_0->Key = counter; tmp_0->Value = value; return tmp_0; }());
}

void Session::IncrementCounter(System::String counter)
{
    for (int32_t i = 0; i < this->Counters->get_Count(); i++)
    {
        if (System::ObjectExt::Equals(this->Counters->idx_get(i)->Key, counter))
        {
            this->Counters->idx_get(i)->Value++;
            return;
        }
    }
    this->Counters->Add([&]{ auto tmp_1 = System::MakeObject<Session::Counter>(); tmp_1->Key = counter; tmp_1->Value = 1; return tmp_1; }());
}

bool Session::GetLevelFlag(System::String level)
{
    return this->LevelFlags->Contains(level);
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Session::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::Session::Area", this->Area);
    result.Add("Celeste::Session::RespawnPoint", this->RespawnPoint);
    result.Add("Celeste::Session::Audio", this->Audio);
    result.Add("Celeste::Session::Inventory", this->Inventory);
    result.Add("Celeste::Session::Flags", this->Flags);
    result.Add("Celeste::Session::LevelFlags", this->LevelFlags);
    result.Add("Celeste::Session::Strawberries", this->Strawberries);
    result.Add("Celeste::Session::DoNotLoad", this->DoNotLoad);
    result.Add("Celeste::Session::Keys", this->Keys);
    result.Add("Celeste::Session::Counters", this->Counters);
    result.Add("Celeste::Session::SummitGems", this->SummitGems);
    result.Add("Celeste::Session::OldStats", this->OldStats);
    result.Add("Celeste::Session::CoreMode", this->CoreMode);
}
#endif

} // namespace Celeste
