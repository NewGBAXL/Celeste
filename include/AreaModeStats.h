#pragma once

#include <system/string.h>
#include <cstdint>

#include "EntityID.h"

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

// Token: 0x020002AB RID: 683
class AreaModeStats : public System::Object
{
    typedef AreaModeStats ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    int32_t TotalStrawberries;
    bool Completed;
    bool SingleRunCompleted;
    bool FullClear;
    int32_t Deaths;
    int64_t TimePlayed;
    int64_t BestTime;
    int64_t BestFullClearTime;
    int32_t BestDashes;
    int32_t BestDeaths;
    bool HeartGem;
    System::SharedPtr<System::Collections::Generic::HashSet<EntityID>> Strawberries;
    System::SharedPtr<System::Collections::Generic::HashSet<System::String>> Checkpoints;
    
    System::SharedPtr<AreaModeStats> Clone();
    
    AreaModeStats();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Celeste


