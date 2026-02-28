#include "USER_PROPERTY_INTERNAL.h"

#include <system/default.h>

#include "FMOD/Studio/USER_PROPERTY_TYPE.h"
#include "FMOD/Studio/USER_PROPERTY.h"
#include "FMOD/Studio/MarshallingHelper.h"

namespace FMOD {

namespace Studio {

RTTI_INFO_IMPL_HASH(677432197u, ::FMOD::Studio::USER_PROPERTY_INTERNAL, ThisTypeBaseTypesInfo);

USER_PROPERTY USER_PROPERTY_INTERNAL::createPublic()
{
    USER_PROPERTY result = System::Default<USER_PROPERTY>();
    result.name = MarshallingHelper::stringFromNativeUtf8((*this).name);
    result.type = (*this).type;
    switch ((*this).type)
    {
        case FMOD::Studio::USER_PROPERTY_TYPE::INTEGER:
            result.intvalue = (*this).value.intvalue;
            break;
        
        case FMOD::Studio::USER_PROPERTY_TYPE::BOOLEAN:
            result.boolvalue = (*this).value.boolvalue;
            break;
        
        case FMOD::Studio::USER_PROPERTY_TYPE::FLOAT:
            result.floatvalue = (*this).value.floatvalue;
            break;
        
        case FMOD::Studio::USER_PROPERTY_TYPE::STRING:
            result.stringvalue = MarshallingHelper::stringFromNativeUtf8((*this).value.stringvalue);
            break;
        
    }
    return result;
}

USER_PROPERTY_INTERNAL::USER_PROPERTY_INTERNAL() : name(IntPtrZero), type(((FMOD::Studio::USER_PROPERTY_TYPE)0))
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void USER_PROPERTY_INTERNAL::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("FMOD::Studio::USER_PROPERTY_INTERNAL::name", this->name);
    result.Add("FMOD::Studio::USER_PROPERTY_INTERNAL::type", this->type);
    result.Add("FMOD::Studio::USER_PROPERTY_INTERNAL::value", this->value);
}
#endif

} // namespace Studio
} // namespace FMOD
