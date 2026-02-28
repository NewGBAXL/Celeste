#pragma once

#include <system/array.h>
#include <cstdint>

namespace Celeste
{
class AreaModeStats;
} // namespace Celeste

namespace Celeste {

// Token: 0x020002AC RID: 684
class AreaStats : public System::Object
{
    typedef AreaStats ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    int32_t get_TotalStrawberries();
    int32_t get_TotalDeaths();
    int64_t get_TotalTimePlayed();
    int32_t get_BestTotalDeaths();
    int32_t get_BestTotalDashes();
    int64_t get_BestTotalTime();
    
    int32_t ID;
    bool Cassette;
    System::ArrayPtr<System::SharedPtr<AreaModeStats>> Modes;
    
    AreaStats(int32_t id);
    
    System::SharedPtr<AreaStats> Clone();
    void CleanCheckpoints();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    AreaStats();
    
    MEMBER_FUNCTION_MAKE_OBJECT_DECLARATION(AreaStats, CODEPORTING_ARGS());
    
};

} // namespace Celeste


