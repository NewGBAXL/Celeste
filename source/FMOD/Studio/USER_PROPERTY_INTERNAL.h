#pragma once

#include <system/object.h>

#include "FMOD/Studio/Union_IntBoolFloatString.h"

namespace FMOD
{
namespace Studio
{
class USER_PROPERTY;
enum class USER_PROPERTY_TYPE;
} // namespace Studio
} // namespace FMOD

namespace FMOD {

namespace Studio {

// Token: 0x020000CB RID: 203
class USER_PROPERTY_INTERNAL : public System::Object, public System::Details::BoxableObjectBase
{
    typedef USER_PROPERTY_INTERNAL ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    USER_PROPERTY createPublic();
    
    USER_PROPERTY_INTERNAL();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    IntPtr name;
    USER_PROPERTY_TYPE type;
    Union_IntBoolFloatString value;
    
};

} // namespace Studio
} // namespace FMOD


