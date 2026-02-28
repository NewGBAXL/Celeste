#pragma once

#include "FMOD/Studio/HandleBase_.h"

namespace FMOD
{
enum class RESULT;
namespace Studio
{
class PARAMETER_DESCRIPTION;
class PARAMETER_DESCRIPTION_INTERNAL;
} // namespace Studio
} // namespace FMOD

namespace FMOD {

namespace Studio {

// Token: 0x020000E1 RID: 225
class ParameterInstance : public HandleBase
{
    typedef ParameterInstance ThisType;
    typedef HandleBase BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    RESULT getDescription(PARAMETER_DESCRIPTION& description);
    RESULT getValue(float& value);
    RESULT setValue(float value);
    
    ParameterInstance(IntPtr raw);
    
protected:

    bool isValidInternal() override;
    
private:

    static bool FMOD_Studio_ParameterInstance_IsValid(IntPtr parameter);
    static RESULT FMOD_Studio_ParameterInstance_GetDescription(IntPtr parameter, PARAMETER_DESCRIPTION_INTERNAL& description);
    static RESULT FMOD_Studio_ParameterInstance_GetValue(IntPtr parameter, float& value);
    static RESULT FMOD_Studio_ParameterInstance_SetValue(IntPtr parameter, float value);
    
};

} // namespace Studio
} // namespace FMOD


