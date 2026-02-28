#pragma once

#include <system/object.h>
#include <cstdint>

namespace FMOD
{
namespace Studio
{
class COMMAND_INFO;
enum class INSTANCETYPE;
} // namespace Studio
} // namespace FMOD

namespace FMOD {

namespace Studio {

// Token: 0x020000CC RID: 204
class COMMAND_INFO_INTERNAL : public System::Object, public System::Details::BoxableObjectBase
{
    typedef COMMAND_INFO_INTERNAL ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    IntPtr commandname;
    int32_t parentcommandindex;
    int32_t framenumber;
    float frametime;
    INSTANCETYPE instancetype;
    INSTANCETYPE outputtype;
    uint32_t instancehandle;
    uint32_t outputhandle;
    
    COMMAND_INFO createPublic();
    
    COMMAND_INFO_INTERNAL();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Studio
} // namespace FMOD


