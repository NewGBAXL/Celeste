#pragma once

#include <system/array.h>
#include <cstdint>

#include "PlayerInventory.h"

namespace Celeste
{
class AudioState;
class CheckpointData;
class EntityData;
class MapData;
} // namespace Celeste

namespace Celeste {

// Token: 0x020002A8 RID: 680
class ModeProperties : public System::Object
{
    typedef ModeProperties ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::String PoemID;
    System::String Path;
    int32_t TotalStrawberries;
    int32_t StartStrawberries;
    System::ArrayPtr<std::vector<System::SharedPtr<EntityData>>> StrawberriesByCheckpoint;
    System::ArrayPtr<System::SharedPtr<CheckpointData>> Checkpoints;
    System::SharedPtr<Celeste::MapData> MapData;
    PlayerInventory Inventory;
    System::SharedPtr<Celeste::AudioState> AudioState;
    bool IgnoreLevelAudioLayerData;
    
    ModeProperties();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Celeste


