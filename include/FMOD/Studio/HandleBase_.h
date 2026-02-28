#pragma once

#include <system/object.h>
#include <cstdint>

namespace FMOD {

namespace Studio {

// Token: 0x020000DD RID: 221
class HandleBase : public System::Object
{
    typedef HandleBase ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
    friend bool operator ==(System::SharedPtr<HandleBase> a, System::SharedPtr<HandleBase> b);
    friend bool operator !=(System::SharedPtr<HandleBase> a, System::SharedPtr<HandleBase> b);
    
public:

    HandleBase(IntPtr newPtr);
    
    bool isValid();
    IntPtr getRaw();
    bool Equals(System::SharedPtr<System::Object> obj) override;
    bool Equals(System::SharedPtr<HandleBase> p);
    int32_t GetHashCode() const override;
    
protected:

    IntPtr rawPtr;
    
    virtual bool isValidInternal() = 0;
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

bool operator ==(System::SharedPtr<HandleBase> a, System::SharedPtr<HandleBase> b);
bool operator !=(System::SharedPtr<HandleBase> a, System::SharedPtr<HandleBase> b);

} // namespace Studio
} // namespace FMOD


