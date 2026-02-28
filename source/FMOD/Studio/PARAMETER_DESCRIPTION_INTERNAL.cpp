#include "PARAMETER_DESCRIPTION_INTERNAL.h"

#include "FMOD/Studio/PARAMETER_TYPE.h"
#include "FMOD/Studio/PARAMETER_DESCRIPTION.h"
#include "FMOD/Studio/MarshallingHelper.h"

namespace FMOD {

namespace Studio {

RTTI_INFO_IMPL_HASH(2913411112u, ::FMOD::Studio::PARAMETER_DESCRIPTION_INTERNAL, ThisTypeBaseTypesInfo);

void PARAMETER_DESCRIPTION_INTERNAL::assign(PARAMETER_DESCRIPTION& publicDesc)
{
    publicDesc.name = MarshallingHelper::stringFromNativeUtf8((*this).name);
    publicDesc.index = (*this).index;
    publicDesc.minimum = (*this).minimum;
    publicDesc.maximum = (*this).maximum;
    publicDesc.defaultvalue = (*this).defaultvalue;
    publicDesc.type = (*this).type;
}

PARAMETER_DESCRIPTION_INTERNAL::PARAMETER_DESCRIPTION_INTERNAL() : name(IntPtrZero), index(0), minimum(0), maximum(0)
    , defaultvalue(0), type(((FMOD::Studio::PARAMETER_TYPE)0))
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void PARAMETER_DESCRIPTION_INTERNAL::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("FMOD::Studio::PARAMETER_DESCRIPTION_INTERNAL::name", this->name);
    result.Add("FMOD::Studio::PARAMETER_DESCRIPTION_INTERNAL::type", this->type);
}
#endif

} // namespace Studio
} // namespace FMOD
