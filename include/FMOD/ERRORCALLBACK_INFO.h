#pragma once

#include <system/object.h>

namespace FMOD
{
enum class ERRORCALLBACK_INSTANCETYPE;
enum class RESULT;
} // namespace FMOD
namespace System
{
class String;
} // namespace System

namespace FMOD {

// Token: 0x0200001D RID: 29
class ERRORCALLBACK_INFO : public System::Object, public System::Details::BoxableObjectBase
{
    typedef ERRORCALLBACK_INFO ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::String get_functionname();
    System::String get_functionparams();
    
    RESULT result;
    ERRORCALLBACK_INSTANCETYPE instancetype;
    IntPtr instance;
    
    ERRORCALLBACK_INFO();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    IntPtr functionname_internal;
    IntPtr functionparams_internal;
    
};

} // namespace FMOD


