#include "CheckpointData.h"

#include "AudioState.h"

namespace Celeste {

RTTI_INFO_IMPL_HASH(2368328315u, ::Celeste::CheckpointData, ThisTypeBaseTypesInfo);

CheckpointData::CheckpointData(System::String level, System::String name, System::Nullable<PlayerInventory> inventory /* = nullptr*/, bool dreaming /* = false*/, System::SharedPtr<Celeste::AudioState> audioState /* = nullptr*/)
    : Dreaming(false), Strawberries(0)
{
    this->Level = level;
    this->Name = name;
    this->Inventory = inventory;
    this->Dreaming = dreaming;
    this->AudioState = audioState;
    this->CoreMode.reset();
    this->ColorGrade.reset();
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CheckpointData::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::CheckpointData::Inventory", this->Inventory);
    result.Add("Celeste::CheckpointData::AudioState", this->AudioState);
    result.Add("Celeste::CheckpointData::Flags", this->Flags);
    result.Add("Celeste::CheckpointData::CoreMode", this->CoreMode);
}
#endif

} // namespace Celeste
