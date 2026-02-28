#include "FMOD/TAG.h"

#include <system/string.h>
#include <system/runtime/interop_services/marshal.h>

#include "FMOD/TAGTYPE.h"
#include "FMOD/TAGDATATYPE.h"

namespace FMOD {

RTTI_INFO_IMPL_HASH(3625767262u, ::FMOD::TAG, ThisTypeBaseTypesInfo);

System::String TAG::get_name()
{
    return System::Runtime::InteropServices::Marshal::PtrToStringAnsi((*this).name_internal);
}

TAG::TAG() : type(((FMOD::TAGTYPE)0)), datatype(((FMOD::TAGDATATYPE)0)), data(IntPtrZero), datalen(0), updated(false)
    , name_internal(IntPtrZero)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void TAG::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("FMOD::TAG::type", this->type);
    result.Add("FMOD::TAG::datatype", this->datatype);
    result.Add("FMOD::TAG::data", this->data);
    result.Add("FMOD::TAG::name_internal", this->name_internal);
}
#endif

} // namespace FMOD
