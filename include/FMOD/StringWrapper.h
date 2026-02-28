#pragma once

#include <system/string.h>

namespace FMOD {

// Token: 0x0200001F RID: 31
class StringWrapper : public System::Object, public System::Details::BoxableObjectBase
{
    typedef StringWrapper ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static System::String to_String(StringWrapper fstring);
    
    StringWrapper();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    IntPtr nativeUtf8Ptr;
    
};

} // namespace FMOD


