#pragma once

#include <system/object.h>

namespace FMOD
{
enum class PLUGINTYPE;
} // namespace FMOD

namespace FMOD {

// Token: 0x02000013 RID: 19
class PLUGINLIST : public System::Object, public System::Details::BoxableObjectBase
{
    typedef PLUGINLIST ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    PLUGINLIST();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    PLUGINTYPE type;
    IntPtr description;
    
};

} // namespace FMOD


