#include "FMOD/Studio/ParameterInstance.h"

#include <system/default.h>

#include "FMOD/Studio/PARAMETER_DESCRIPTION_INTERNAL.h"
#include "FMOD/Studio/PARAMETER_DESCRIPTION.h"
#include "FMOD/RESULT.h"

namespace FMOD {

namespace Studio {

RTTI_INFO_IMPL_HASH(69001388u, ::FMOD::Studio::ParameterInstance, ThisTypeBaseTypesInfo);

RESULT ParameterInstance::getDescription(PARAMETER_DESCRIPTION& description)
{
    description = System::Default<PARAMETER_DESCRIPTION>();
    PARAMETER_DESCRIPTION_INTERNAL parameter_DESCRIPTION_INTERNAL;
    RESULT result = ParameterInstance::FMOD_Studio_ParameterInstance_GetDescription(this->rawPtr, parameter_DESCRIPTION_INTERNAL);
    if (result != FMOD::RESULT::OK)
    {
        return result;
    }
    parameter_DESCRIPTION_INTERNAL.assign(description);
    return result;
}

RESULT ParameterInstance::getValue(float& value)
{
    return ParameterInstance::FMOD_Studio_ParameterInstance_GetValue(this->rawPtr, value);
}

RESULT ParameterInstance::setValue(float value)
{
    return ParameterInstance::FMOD_Studio_ParameterInstance_SetValue(this->rawPtr, value);
}

bool ParameterInstance::FMOD_Studio_ParameterInstance_IsValid(IntPtr parameter)
{
}

RESULT ParameterInstance::FMOD_Studio_ParameterInstance_GetDescription(IntPtr parameter, PARAMETER_DESCRIPTION_INTERNAL& description)
{
}

RESULT ParameterInstance::FMOD_Studio_ParameterInstance_GetValue(IntPtr parameter, float& value)
{
}

RESULT ParameterInstance::FMOD_Studio_ParameterInstance_SetValue(IntPtr parameter, float value)
{
}

ParameterInstance::ParameterInstance(IntPtr raw) : HandleBase(raw)
{
}

bool ParameterInstance::isValidInternal()
{
    return ParameterInstance::FMOD_Studio_ParameterInstance_IsValid(this->rawPtr);
}

} // namespace Studio
} // namespace FMOD
