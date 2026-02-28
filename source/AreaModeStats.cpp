#include "AreaModeStats.h"

#include <system/collections/hashset.h>

namespace Celeste {

RTTI_INFO_IMPL_HASH(1759578918u, ::Celeste::AreaModeStats, ThisTypeBaseTypesInfo);

System::SharedPtr<AreaModeStats> AreaModeStats::Clone()
{
    return [&]{ auto tmp_0 = System::MakeObject<AreaModeStats>(); tmp_0->TotalStrawberries = this->TotalStrawberries; tmp_0->Strawberries = System::MakeObject<System::Collections::Generic::HashSet<EntityID>>(this->Strawberries); tmp_0->Completed = this->Completed; tmp_0->SingleRunCompleted = this->SingleRunCompleted; tmp_0->FullClear = this->FullClear; tmp_0->Deaths = this->Deaths; tmp_0->TimePlayed = this->TimePlayed; tmp_0->BestTime = this->BestTime; tmp_0->BestFullClearTime = this->BestFullClearTime; tmp_0->BestDashes = this->BestDashes; tmp_0->BestDeaths = this->BestDeaths; tmp_0->HeartGem = this->HeartGem; tmp_0->Checkpoints = System::MakeObject<System::Collections::Generic::HashSet<System::String>>(this->Checkpoints); return tmp_0; }();
}

AreaModeStats::AreaModeStats() : TotalStrawberries(0), Completed(false), SingleRunCompleted(false), FullClear(false)
    , Deaths(0), TimePlayed(0), BestTime(0), BestFullClearTime(0), BestDashes(0), BestDeaths(0), HeartGem(false)
    , Strawberries(System::MakeObject<System::Collections::Generic::HashSet<EntityID>>())
    , Checkpoints(System::MakeObject<System::Collections::Generic::HashSet<System::String>>())
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void AreaModeStats::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::AreaModeStats::Strawberries", this->Strawberries);
    result.Add("Celeste::AreaModeStats::Checkpoints", this->Checkpoints);
}
#endif

} // namespace Celeste
