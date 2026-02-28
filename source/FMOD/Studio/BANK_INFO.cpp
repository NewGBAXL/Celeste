#include "FMOD/Studio/BANK_INFO.h"

namespace FMOD {

namespace Studio {

RTTI_INFO_IMPL_HASH(3168399391u, ::FMOD::Studio::BANK_INFO, ThisTypeBaseTypesInfo);

BANK_INFO::BANK_INFO() : size(0), userdata(IntPtrZero), userdatalength(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void BANK_INFO::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("FMOD::Studio::BANK_INFO::userdata", this->userdata);
    result.Add("FMOD::Studio::BANK_INFO::opencallback", this->opencallback);
    result.Add("FMOD::Studio::BANK_INFO::closecallback", this->closecallback);
    result.Add("FMOD::Studio::BANK_INFO::readcallback", this->readcallback);
    result.Add("FMOD::Studio::BANK_INFO::seekcallback", this->seekcallback);
}
#endif

} // namespace Studio
} // namespace FMOD
