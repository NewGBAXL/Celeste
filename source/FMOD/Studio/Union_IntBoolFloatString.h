#pragma once

#include <system/object.h>
#include <cstdint>

namespace FMOD {

namespace Studio {

// Token: 0x020000CD RID: 205
class Union_IntBoolFloatString : public System::Object, public System::Details::BoxableObjectBase
{
    typedef Union_IntBoolFloatString ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    int32_t intvalue;
    bool boolvalue;
    float floatvalue;
    IntPtr stringvalue;
    
    Union_IntBoolFloatString();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Studio
} // namespace FMOD


