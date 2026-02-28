#include "FMOD/ERRORCALLBACK_INFO.h"

#include <system/string.h>
#include <system/runtime/interop_services/marshal.h>

#include "FMOD/RESULT.h"
#include "FMOD/ERRORCALLBACK_INSTANCETYPE.h"

namespace FMOD {

RTTI_INFO_IMPL_HASH(1346603804u, ::FMOD::ERRORCALLBACK_INFO, ThisTypeBaseTypesInfo);

System::String ERRORCALLBACK_INFO::get_functionname()
{
    return System::Runtime::InteropServices::Marshal::PtrToStringAnsi((*this).functionname_internal);
}

System::String ERRORCALLBACK_INFO::get_functionparams()
{
    return System::Runtime::InteropServices::Marshal::PtrToStringAnsi((*this).functionparams_internal);
}

ERRORCALLBACK_INFO::ERRORCALLBACK_INFO() : result(((FMOD::RESULT)0))
    , instancetype(((FMOD::ERRORCALLBACK_INSTANCETYPE)0)), instance(IntPtrZero), functionname_internal(IntPtrZero)
    , functionparams_internal(IntPtrZero)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void ERRORCALLBACK_INFO::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("FMOD::ERRORCALLBACK_INFO::result", this->result);
    result.Add("FMOD::ERRORCALLBACK_INFO::instancetype", this->instancetype);
    result.Add("FMOD::ERRORCALLBACK_INFO::instance", this->instance);
    result.Add("FMOD::ERRORCALLBACK_INFO::functionname_internal", this->functionname_internal);
    result.Add("FMOD::ERRORCALLBACK_INFO::functionparams_internal", this->functionparams_internal);
}
#endif

} // namespace FMOD
