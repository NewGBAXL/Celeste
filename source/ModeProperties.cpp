#include "ModeProperties.h"

namespace Celeste {

RTTI_INFO_IMPL_HASH(2566127135u, ::Celeste::ModeProperties, ThisTypeBaseTypesInfo);

ModeProperties::ModeProperties() : TotalStrawberries(0), StartStrawberries(0), IgnoreLevelAudioLayerData(false)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void ModeProperties::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::ModeProperties::StrawberriesByCheckpoint", this->StrawberriesByCheckpoint);
    result.Add("Celeste::ModeProperties::Checkpoints", this->Checkpoints);
    result.Add("Celeste::ModeProperties::MapData", this->MapData);
    result.Add("Celeste::ModeProperties::Inventory", this->Inventory);
    result.Add("Celeste::ModeProperties::AudioState", this->AudioState);
}
#endif

} // namespace Celeste
