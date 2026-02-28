#include "FMOD/ASYNCREADINFO.h"

namespace FMOD {

RTTI_INFO_IMPL_HASH(120177604u, ::FMOD::ASYNCREADINFO, ThisTypeBaseTypesInfo);

ASYNCREADINFO::ASYNCREADINFO() : handle(IntPtrZero), offset(0), sizebytes(0), priority(0), userdata(IntPtrZero)
    , buffer(IntPtrZero), bytesread(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void ASYNCREADINFO::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("FMOD::ASYNCREADINFO::handle", this->handle);
    result.Add("FMOD::ASYNCREADINFO::userdata", this->userdata);
    result.Add("FMOD::ASYNCREADINFO::buffer", this->buffer);
    result.Add("FMOD::ASYNCREADINFO::done", this->done);
}
#endif

} // namespace FMOD
