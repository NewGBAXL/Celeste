#include "SaveData.h"

#include <system/string_comparison.h>
#include <system/convert.h>
#include <system/collections/list.h>

#include "UserIO.h"
#include "StatsForStadia.h"
#include "Stats.h"
#include "Stat.h"
#include "StadiaStat.h"
#include "Session.h"
#include "Monocle/VirtualJoystick.h"
#include "Monocle/VirtualIntegerAxis.h"
#include "ModeProperties.h"
#include "Language.h"
#include "Input.h"
#include "EntityID.h"
#include "Dialog.h"
#include "CheckpointData.h"
#include "Celeste.h"
#include "AreaStats.h"
#include "AreaModeStats.h"
#include "AreaMode.h"
#include "AreaData.h"
#include "Achievements.h"
#include "Achievement.h"

namespace Celeste {

RTTI_INFO_IMPL_HASH(3243914000u, ::Celeste::SaveData, ThisTypeBaseTypesInfo);

const int32_t SaveData::MaxStrawberries = 175;
const int32_t SaveData::MaxGoldenStrawberries = 25;
const int32_t SaveData::MaxStrawberriesDLC = 202;
const int32_t SaveData::MaxHeartGems = 24;
const int32_t SaveData::MaxCassettes = 8;
const int32_t SaveData::MaxCompletions = 8;
System::SharedPtr<SaveData> SaveData::Instance;

int32_t SaveData::get_UnlockedModes()
{
    if (this->DebugMode || this->CheatMode)
    {
        return 3;
    }
    if (this->get_TotalHeartGems() >= 16)
    {
        return 3;
    }
    for (int32_t i = 1; i <= this->get_MaxArea(); i++)
    {
        if (this->Areas->idx_get(i)->Cassette)
        {
            return 2;
        }
    }
    return 1;
}

int32_t SaveData::get_MaxArea()
{
    if (Celeste::Celeste::PlayMode == Celeste::Celeste::PlayModes::Event)
    {
        return 2;
    }
    return AreaData::Areas->get_Count() - 1;
}

int32_t SaveData::get_MaxAssistArea()
{
    return AreaData::Areas->get_Count() - 1;
}

int32_t SaveData::get_TotalHeartGems()
{
    int32_t num = 0;
    
    {
        auto areaStats_enumerator = (this->Areas)->GetEnumerator();
        while (areaStats_enumerator->MoveNext())
        {
            auto&& areaStats = areaStats_enumerator->get_Current();
            
            for (int32_t i = 0; i < areaStats->Modes->get_Length(); i++)
            {
                if (areaStats->Modes[i] != nullptr && areaStats->Modes[i]->HeartGem)
                {
                    num++;
                }
            }
        }
    }
    return num;
}

int32_t SaveData::get_TotalCassettes()
{
    int32_t num = 0;
    for (int32_t i = 0; i <= this->get_MaxArea(); i++)
    {
        if (!AreaData::Get(i)->Interlude && this->Areas->idx_get(i)->Cassette)
        {
            num++;
        }
    }
    return num;
}

int32_t SaveData::get_TotalCompletions()
{
    int32_t num = 0;
    for (int32_t i = 0; i <= this->get_MaxArea(); i++)
    {
        if (!AreaData::Get(i)->Interlude && this->Areas->idx_get(i)->Modes[0]->Completed)
        {
            num++;
        }
    }
    return num;
}

bool SaveData::get_HasAllFullClears()
{
    for (int32_t i = 0; i <= this->get_MaxArea(); i++)
    {
        if (AreaData::Get(i)->CanFullClear && !this->Areas->idx_get(i)->Modes[0]->FullClear)
        {
            return false;
        }
    }
    return true;
}

int32_t SaveData::get_CompletionPercent()
{
    float num = 0.f;
    if (this->get_TotalHeartGems() >= 24)
    {
        num += 24.f;
    }
    else
    {
        num += (float)this->get_TotalHeartGems() / 24.f * 24.f;
    }
    if (this->TotalStrawberries >= 175)
    {
        num += 55.f;
    }
    else
    {
        num += (float)this->TotalStrawberries / 175.f * 55.f;
    }
    if (this->get_TotalCassettes() >= 8)
    {
        num += 7.f;
    }
    else
    {
        num += (float)this->get_TotalCassettes() / 8.f * 7.f;
    }
    if (this->get_TotalCompletions() >= 8)
    {
        num += 14.f;
    }
    else
    {
        num += (float)this->get_TotalCompletions() / 8.f * 14.f;
    }
    if (num < 0.f)
    {
        num = 0.f;
    }
    else if (num > 100.f)
    {
        num = 100.f;
    }
    return (int32_t)num;
}

void SaveData::Start(System::SharedPtr<SaveData> data, int32_t slot)
{
    SaveData::Instance = data;
    SaveData::Instance->FileSlot = slot;
    SaveData::Instance->AfterInitialize();
}

System::String SaveData::GetFilename(int32_t slot)
{
    if (slot == 4)
    {
        return u"debug";
    }
    return System::Convert::ToString(slot);
}

System::String SaveData::GetFilename()
{
    return SaveData::GetFilename(SaveData::Instance->FileSlot);
}

void SaveData::InitializeDebugMode(bool loadExisting /* = true*/)
{
    System::SharedPtr<SaveData> saveData;
    if (loadExisting && UserIO::Open(Celeste::UserIO::Mode::Read))
    {
        saveData = UserIO::Load<System::SharedPtr<SaveData> >(SaveData::GetFilename(4), false);
        UserIO::Close();
    }
    if (saveData == nullptr)
    {
        saveData = System::MakeObject<SaveData>();
    }
    saveData->DebugMode = true;
    saveData->CurrentSession.reset();
    SaveData::Start(saveData, 4);
}

bool SaveData::TryDelete(int32_t slot)
{
    return UserIO::Delete(SaveData::GetFilename(slot));
}

void SaveData::AfterInitialize()
{
    while (this->Areas->get_Count() < AreaData::Areas->get_Count())
    {
        this->Areas->Add(System::MakeObject<AreaStats>(this->Areas->get_Count()));
    }
    while (this->Areas->get_Count() > AreaData::Areas->get_Count())
    {
        this->Areas->RemoveAt(this->Areas->get_Count() - 1);
    }
    int32_t num = -1;
    for (int32_t i = 0; i < this->Areas->get_Count(); i++)
    {
        if (this->Areas->idx_get(i)->Modes[0]->Completed || (this->Areas->idx_get(i)->Modes->get_Length() > 1 && this->Areas->idx_get(i)->Modes[1]->Completed))
        {
            num = i;
        }
    }
    if (this->UnlockedAreas < num + 1 && this->get_MaxArea() >= num + 1)
    {
        this->UnlockedAreas = num + 1;
    }
    if (this->DebugMode)
    {
        this->CurrentSession.reset();
        this->RevealedChapter9 = true;
        this->UnlockedAreas = this->get_MaxArea();
    }
    if (this->CheatMode)
    {
        this->UnlockedAreas = this->get_MaxArea();
    }
    if (System::String::IsNullOrEmpty(this->TheoSisterName))
    {
        this->TheoSisterName = Dialog::Clean(u"THEO_SISTER_NAME", nullptr);
        if (this->Name.IndexOf(this->TheoSisterName, System::StringComparison::InvariantCultureIgnoreCase) >= 0)
        {
            this->TheoSisterName = Dialog::Clean(u"THEO_SISTER_ALT_NAME", nullptr);
        }
    }
    this->AssistModeChecks();
    
    {
        auto areaStats_enumerator = (this->Areas)->GetEnumerator();
        while (areaStats_enumerator->MoveNext())
        {
            auto&& areaStats = areaStats_enumerator->get_Current();
            
            areaStats->CleanCheckpoints();
        }
    }
    if (this->Version != nullptr && System::Version(this->Version) < System::Version(1, 2, 1, 1))
    {
        for (int32_t j = 0; j < this->Areas->get_Count(); j++)
        {
            if (this->Areas->idx_get(j) != nullptr)
            {
                for (int32_t k = 0; k < this->Areas->idx_get(j)->Modes->get_Length(); k++)
                {
                    if (this->Areas->idx_get(j)->Modes[k] != nullptr)
                    {
                        if (this->Areas->idx_get(j)->Modes[k]->BestTime > INT64_C(0))
                        {
                            this->Areas->idx_get(j)->Modes[k]->SingleRunCompleted = true;
                        }
                        this->Areas->idx_get(j)->Modes[k]->BestTime = INT64_C(0);
                        this->Areas->idx_get(j)->Modes[k]->BestFullClearTime = INT64_C(0);
                    }
                }
            }
        }
    }
}

void SaveData::AssistModeChecks()
{
    if (!this->VariantMode && !this->AssistMode)
    {
        this->Assists = System::Default<Celeste::Assists>();
    }
    else if (!this->VariantMode)
    {
        this->Assists.EnfornceAssistMode();
    }
    if (this->Assists.GameSpeed < 5 || this->Assists.GameSpeed > 20)
    {
        this->Assists.GameSpeed = 10;
    }
    Input::MoveX->Inverted = (Input::Aim->InvertedX = (Input::Feather->InvertedX = this->Assists.MirrorMode));
}

void SaveData::NoFileAssistChecks()
{
    Input::MoveX->Inverted = (Input::Aim->InvertedX = (Input::Feather->InvertedX = false));
}

void SaveData::BeforeSave()
{
    SaveData::Instance->Version = System::ObjectExt::ToString(Celeste::Celeste::Instance->Version);
}

void SaveData::StartSession(System::SharedPtr<Session> session)
{
    this->LastArea = session->Area;
    this->CurrentSession = session;
    if (this->DebugMode)
    {
        System::SharedPtr<AreaModeStats> areaModeStats = this->Areas->idx_get(session->Area.ID)->Modes[(int32_t)session->Area.Mode];
        System::SharedPtr<AreaModeStats> areaModeStats2 = session->OldStats->Modes[(int32_t)session->Area.Mode];
        SaveData::Instance->TotalStrawberries -= areaModeStats->TotalStrawberries;
        areaModeStats->Strawberries->Clear();
        areaModeStats->TotalStrawberries = 0;
        areaModeStats2->Strawberries->Clear();
        areaModeStats2->TotalStrawberries = 0;
    }
}

void SaveData::AddDeath(AreaKey area)
{
    this->TotalDeaths++;
    this->Areas->idx_get(area.ID)->Modes[(int32_t)area.Mode]->Deaths++;
    Stats::Increment(Celeste::Stat::DEATHS, 1);
    StatsForStadia::Increment(Celeste::StadiaStat::DEATHS, 1);
}

void SaveData::AddStrawberry(AreaKey area, EntityID strawberry, bool golden)
{
    System::SharedPtr<AreaModeStats> areaModeStats = this->Areas->idx_get(area.ID)->Modes[(int32_t)area.Mode];
    if (!areaModeStats->Strawberries->Contains(strawberry))
    {
        areaModeStats->Strawberries->TryAdd(strawberry);
        areaModeStats->TotalStrawberries++;
        this->TotalStrawberries++;
        if (golden)
        {
            this->TotalGoldenStrawberries++;
        }
        if (this->TotalStrawberries >= 30)
        {
            Achievements::Register(Celeste::Achievement::STRB1);
        }
        if (this->TotalStrawberries >= 80)
        {
            Achievements::Register(Celeste::Achievement::STRB2);
        }
        if (this->TotalStrawberries >= 175)
        {
            Achievements::Register(Celeste::Achievement::STRB3);
        }
        StatsForStadia::SetIfLarger(Celeste::StadiaStat::BERRIES, this->TotalStrawberries);
    }
    Stats::Increment(golden ? Celeste::Stat::GOLDBERRIES : Celeste::Stat::BERRIES, 1);
}

void SaveData::AddStrawberry(EntityID strawberry, bool golden)
{
    this->AddStrawberry(this->CurrentSession->Area, strawberry, golden);
}

bool SaveData::CheckStrawberry(AreaKey area, EntityID strawberry)
{
    return this->Areas->idx_get(area.ID)->Modes[(int32_t)area.Mode]->Strawberries->Contains(strawberry);
}

bool SaveData::CheckStrawberry(EntityID strawberry)
{
    return this->CheckStrawberry(this->CurrentSession->Area, strawberry);
}

void SaveData::AddTime(AreaKey area, int64_t time)
{
    this->Time += time;
    this->Areas->idx_get(area.ID)->Modes[(int32_t)area.Mode]->TimePlayed += time;
}

void SaveData::RegisterHeartGem(AreaKey area)
{
    this->Areas->idx_get(area.ID)->Modes[(int32_t)area.Mode]->HeartGem = true;
    if (area.Mode == Celeste::AreaMode::Normal)
    {
        if (area.ID == 1)
        {
            Achievements::Register(Celeste::Achievement::HEART1);
        }
        else if (area.ID == 2)
        {
            Achievements::Register(Celeste::Achievement::HEART2);
        }
        else if (area.ID == 3)
        {
            Achievements::Register(Celeste::Achievement::HEART3);
        }
        else if (area.ID == 4)
        {
            Achievements::Register(Celeste::Achievement::HEART4);
        }
        else if (area.ID == 5)
        {
            Achievements::Register(Celeste::Achievement::HEART5);
        }
        else if (area.ID == 6)
        {
            Achievements::Register(Celeste::Achievement::HEART6);
        }
        else if (area.ID == 7)
        {
            Achievements::Register(Celeste::Achievement::HEART7);
        }
        else if (area.ID == 9)
        {
            Achievements::Register(Celeste::Achievement::HEART8);
        }
    }
    else if (area.Mode == Celeste::AreaMode::BSide)
    {
        if (area.ID == 1)
        {
            Achievements::Register(Celeste::Achievement::BSIDE1);
        }
        else if (area.ID == 2)
        {
            Achievements::Register(Celeste::Achievement::BSIDE2);
        }
        else if (area.ID == 3)
        {
            Achievements::Register(Celeste::Achievement::BSIDE3);
        }
        else if (area.ID == 4)
        {
            Achievements::Register(Celeste::Achievement::BSIDE4);
        }
        else if (area.ID == 5)
        {
            Achievements::Register(Celeste::Achievement::BSIDE5);
        }
        else if (area.ID == 6)
        {
            Achievements::Register(Celeste::Achievement::BSIDE6);
        }
        else if (area.ID == 7)
        {
            Achievements::Register(Celeste::Achievement::BSIDE7);
        }
        else if (area.ID == 9)
        {
            Achievements::Register(Celeste::Achievement::BSIDE8);
        }
    }
    StatsForStadia::SetIfLarger(Celeste::StadiaStat::HEARTS, this->get_TotalHeartGems());
}

void SaveData::RegisterCassette(AreaKey area)
{
    this->Areas->idx_get(area.ID)->Cassette = true;
    Achievements::Register(Celeste::Achievement::CASS);
}

bool SaveData::RegisterPoemEntry(System::String id)
{
    id = id.ToLower();
    if (this->Poem->Contains(id))
    {
        return false;
    }
    this->Poem->Add(id);
    return true;
}

void SaveData::RegisterSummitGem(int32_t id)
{
    if (this->SummitGems == nullptr)
    {
        this->SummitGems = System::MakeArray<bool>(6, false);
    }
    this->SummitGems[id] = true;
}

void SaveData::RegisterCompletion(System::SharedPtr<Session> session)
{
    AreaKey area = session->Area;
    System::SharedPtr<AreaModeStats> areaModeStats = this->Areas->idx_get(area.ID)->Modes[(int32_t)area.Mode];
    if (session->GrabbedGolden)
    {
        areaModeStats->BestDeaths = 0;
    }
    if (session->StartedFromBeginning)
    {
        areaModeStats->SingleRunCompleted = true;
        if (areaModeStats->BestTime <= INT64_C(0) || session->Deaths < areaModeStats->BestDeaths)
        {
            areaModeStats->BestDeaths = session->Deaths;
        }
        if (areaModeStats->BestTime <= INT64_C(0) || session->Dashes < areaModeStats->BestDashes)
        {
            areaModeStats->BestDashes = session->Dashes;
        }
        if (areaModeStats->BestTime <= INT64_C(0) || session->Time < areaModeStats->BestTime)
        {
            if (areaModeStats->BestTime > INT64_C(0))
            {
                session->BeatBestTime = true;
            }
            areaModeStats->BestTime = session->Time;
        }
        if (area.Mode == Celeste::AreaMode::Normal && session->get_FullClear())
        {
            areaModeStats->FullClear = true;
            if (session->StartedFromBeginning && (areaModeStats->BestFullClearTime <= INT64_C(0) || session->Time < areaModeStats->BestFullClearTime))
            {
                areaModeStats->BestFullClearTime = session->Time;
            }
        }
    }
    if (area.ID + 1 > this->UnlockedAreas && area.ID < this->get_MaxArea())
    {
        this->UnlockedAreas = area.ID + 1;
    }
    areaModeStats->Completed = true;
    session->InArea = false;
}

bool SaveData::SetCheckpoint(AreaKey area, System::String level)
{
    System::SharedPtr<AreaModeStats> areaModeStats = this->Areas->idx_get(area.ID)->Modes[(int32_t)area.Mode];
    if (!areaModeStats->Checkpoints->Contains(level))
    {
        areaModeStats->Checkpoints->TryAdd(level);
        return true;
    }
    return false;
}

bool SaveData::HasCheckpoint(AreaKey area, System::String level)
{
    return this->Areas->idx_get(area.ID)->Modes[(int32_t)area.Mode]->Checkpoints->Contains(level);
}

bool SaveData::FoundAnyCheckpoints(AreaKey area)
{
    if (Celeste::Celeste::PlayMode == Celeste::Celeste::PlayModes::Event)
    {
        return false;
    }
    if (this->DebugMode || this->CheatMode)
    {
        System::SharedPtr<ModeProperties> modeProperties = AreaData::Areas->idx_get(area.ID)->Mode[(int32_t)area.Mode];
        return modeProperties != nullptr && modeProperties->Checkpoints != nullptr && modeProperties->Checkpoints->get_Length() != 0;
    }
    return this->Areas->idx_get(area.ID)->Modes[(int32_t)area.Mode]->Checkpoints->get_Count() > 0;
}

System::SharedPtr<System::Collections::Generic::HashSet<System::String>> SaveData::GetCheckpoints(AreaKey area)
{
    if (Celeste::Celeste::PlayMode == Celeste::Celeste::PlayModes::Event)
    {
        return System::MakeObject<System::Collections::Generic::HashSet<System::String>>();
    }
    if (this->DebugMode || this->CheatMode)
    {
        System::SharedPtr<System::Collections::Generic::HashSet<System::String>> hashSet = System::MakeObject<System::Collections::Generic::HashSet<System::String>>();
        System::SharedPtr<ModeProperties> modeProperties = AreaData::Areas->idx_get(area.ID)->Mode[(int32_t)area.Mode];
        if (modeProperties->Checkpoints != nullptr)
        {
            for (System::SharedPtr<CheckpointData> checkpointData : modeProperties->Checkpoints)
            {
                hashSet->TryAdd(checkpointData->Level);
            }
            
        }
        return hashSet;
    }
    return this->Areas->idx_get(area.ID)->Modes[(int32_t)area.Mode]->Checkpoints;
}

bool SaveData::HasFlag(System::String flag)
{
    return this->Flags->Contains(flag);
}

void SaveData::SetFlag(System::String flag)
{
    if (!this->HasFlag(flag))
    {
        this->Flags->TryAdd(flag);
    }
}

SaveData::SaveData() : Name(u"Madeline"), Time(0), CheatMode(false), AssistMode(false), VariantMode(false)
    , Assists(Celeste::Assists::get_Default()), UnlockedAreas(0), TotalDeaths(0), TotalStrawberries(0)
    , TotalGoldenStrawberries(0), TotalJumps(0), TotalWallJumps(0), TotalDashes(0)
    , Flags(System::MakeObject<System::Collections::Generic::HashSet<System::String>>())
    , Poem(System::MakeObject<System::Collections::Generic::List<System::String>>()), RevealedChapter9(false)
    , Areas(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<AreaStats>>>()), FileSlot(0)
    , DoNotSave(false), DebugMode(false)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void SaveData::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::SaveData::LastSave", this->LastSave);
    result.Add("Celeste::SaveData::Assists", this->Assists);
    result.Add("Celeste::SaveData::Flags", this->Flags);
    result.Add("Celeste::SaveData::Poem", this->Poem);
    result.Add("Celeste::SaveData::SummitGems", this->SummitGems);
    result.Add("Celeste::SaveData::LastArea", this->LastArea);
    result.Add("Celeste::SaveData::CurrentSession", this->CurrentSession);
    result.Add("Celeste::SaveData::Areas", this->Areas);
}
#endif

} // namespace Celeste
