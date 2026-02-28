#include "AreaStats.h"

#include <system/type_info.h>
#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/enum.h>
#include <system/collections/ienumerator.h>
#include <system/collections/hashset.h>

#include "ModeProperties.h"
#include "CheckpointData.h"
#include "AreaModeStats.h"
#include "AreaMode.h"
#include "AreaData.h"

namespace Celeste {

RTTI_INFO_IMPL_HASH(2561119433u, ::Celeste::AreaStats, ThisTypeBaseTypesInfo);

int32_t AreaStats::get_TotalStrawberries()
{
    int32_t num = 0;
    for (int32_t i = 0; i < this->Modes->get_Length(); i++)
    {
        num += this->Modes[i]->TotalStrawberries;
    }
    return num;
}

int32_t AreaStats::get_TotalDeaths()
{
    int32_t num = 0;
    for (int32_t i = 0; i < this->Modes->get_Length(); i++)
    {
        num += this->Modes[i]->Deaths;
    }
    return num;
}

int64_t AreaStats::get_TotalTimePlayed()
{
    int64_t num = INT64_C(0);
    for (int32_t i = 0; i < this->Modes->get_Length(); i++)
    {
        num += this->Modes[i]->TimePlayed;
    }
    return num;
}

int32_t AreaStats::get_BestTotalDeaths()
{
    int32_t num = 0;
    for (int32_t i = 0; i < this->Modes->get_Length(); i++)
    {
        num += this->Modes[i]->BestDeaths;
    }
    return num;
}

int32_t AreaStats::get_BestTotalDashes()
{
    int32_t num = 0;
    for (int32_t i = 0; i < this->Modes->get_Length(); i++)
    {
        num += this->Modes[i]->BestDashes;
    }
    return num;
}

int64_t AreaStats::get_BestTotalTime()
{
    int64_t num = INT64_C(0);
    for (int32_t i = 0; i < this->Modes->get_Length(); i++)
    {
        num += this->Modes[i]->BestTime;
    }
    return num;
}

AreaStats::AreaStats(int32_t id) : ID(0), Cassette(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->ID = id;
    int32_t length = System::Enum<AreaMode>::GetValues()->get_Length();
    this->Modes = System::MakeArray<System::SharedPtr<Celeste::AreaModeStats>>(length);
    for (int32_t i = 0; i < this->Modes->get_Length(); i++)
    {
        this->Modes[i] = System::MakeObject<AreaModeStats>();
    }
}

AreaStats::AreaStats() : ID(0), Cassette(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    int32_t length = System::Enum<AreaMode>::GetValues()->get_Length();
    this->Modes = System::MakeArray<System::SharedPtr<Celeste::AreaModeStats>>(length);
    for (int32_t i = 0; i < length; i++)
    {
        this->Modes[i] = System::MakeObject<AreaModeStats>();
    }
}

MEMBER_FUNCTION_MAKE_OBJECT_DEFINITION(AreaStats, CODEPORTING_ARGS(), CODEPORTING_ARGS());

System::SharedPtr<AreaStats> AreaStats::Clone()
{
    System::SharedPtr<AreaStats> areaStats = AreaStats::MakeObject();
    areaStats->ID = this->ID;
    areaStats->Cassette = this->Cassette;
    for (int32_t i = 0; i < this->Modes->get_Length(); i++)
    {
        areaStats->Modes[i] = this->Modes[i]->Clone();
    }
    return areaStats;
}

void AreaStats::CleanCheckpoints()
{
    auto obj_enumerator = (System::Enum<AreaMode>::GetValues())->GetEnumerator();
    while (obj_enumerator->MoveNext())
    {
        auto&& obj = obj_enumerator->get_Current();
        
        AreaMode areaMode = System::ExplicitCast<Celeste::AreaMode>(obj);
        if ((AreaMode)AreaData::Get(this->ID)->Mode->get_Length() > areaMode)
        {
            System::SharedPtr<AreaModeStats> areaModeStats = this->Modes[(int32_t)areaMode];
            System::SharedPtr<ModeProperties> modeProperties = AreaData::Get(this->ID)->Mode[(int32_t)areaMode];
            System::SharedPtr<System::Collections::Generic::HashSet<System::String>> hashSet = System::MakeObject<System::Collections::Generic::HashSet<System::String>>(areaModeStats->Checkpoints);
            areaModeStats->Checkpoints->Clear();
            if (modeProperties != nullptr && modeProperties->Checkpoints != nullptr)
            {
                for (System::SharedPtr<CheckpointData> checkpointData : modeProperties->Checkpoints)
                {
                    if (hashSet->Contains(checkpointData->Level))
                    {
                        areaModeStats->Checkpoints->TryAdd(checkpointData->Level);
                    }
                }
                
            }
        }
    }
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void AreaStats::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::AreaStats::Modes", this->Modes);
}
#endif

} // namespace Celeste
