#pragma once

#include <system/string.h>
#include <cstdint>

namespace FMOD
{
namespace Studio
{
enum class INSTANCETYPE;
} // namespace Studio
} // namespace FMOD

namespace FMOD {

namespace Studio {

// Token: 0x020000DB RID: 219
class COMMAND_INFO : public System::Object, public System::Details::BoxableObjectBase
{
    typedef COMMAND_INFO ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::String commandname;
    int32_t parentcommandindex;
    int32_t framenumber;
    float frametime;
    INSTANCETYPE instancetype;
    INSTANCETYPE outputtype;
    uint32_t instancehandle;
    uint32_t outputhandle;
    
    COMMAND_INFO();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Studio
} // namespace FMOD


