#pragma once

#include <system/string.h>
#include <system/nullable.h>
#include <cstdint>

#include "Session.h"
#include "PlayerInventory.h"

namespace Celeste
{
class AudioState;
class Session;
} // namespace Celeste
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class HashSet;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x020002AA RID: 682
class CheckpointData : public System::Object
{
    typedef CheckpointData ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::String Level;
    System::String Name;
    bool Dreaming;
    int32_t Strawberries;
    System::String ColorGrade;
    System::Nullable<PlayerInventory> Inventory;
    System::SharedPtr<Celeste::AudioState> AudioState;
    System::SharedPtr<System::Collections::Generic::HashSet<System::String>> Flags;
    System::Nullable<Session::CoreModes> CoreMode;
    
    CheckpointData(System::String level, System::String name, System::Nullable<PlayerInventory> inventory = nullptr, bool dreaming = false, System::SharedPtr<Celeste::AudioState> audioState = nullptr);
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Celeste


