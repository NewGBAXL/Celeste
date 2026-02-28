#pragma once

#include <system/array.h>

#include "FMOD/Studio/HandleBase_.h"

namespace FMOD
{
enum class RESULT;
} // namespace FMOD
namespace System
{
class Guid;
} // namespace System

namespace FMOD {

namespace Studio {

// Token: 0x020000E3 RID: 227
class VCA : public HandleBase
{
    typedef VCA ThisType;
    typedef HandleBase BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    RESULT getID(System::Guid& id);
    RESULT getPath(System::String& path);
    RESULT getVolume(float& volume, float& finalvolume);
    RESULT setVolume(float volume);
    
    VCA(IntPtr raw);
    
protected:

    bool isValidInternal() override;
    
private:

    static bool FMOD_Studio_VCA_IsValid(IntPtr vca);
    static RESULT FMOD_Studio_VCA_GetID(IntPtr vca, System::Guid& id);
    static RESULT FMOD_Studio_VCA_GetPath(IntPtr vca, System::ArrayPtr<uint8_t> path, int32_t size, int32_t& retrieved);
    static RESULT FMOD_Studio_VCA_GetVolume(IntPtr vca, float& volume, float& finalvolume);
    static RESULT FMOD_Studio_VCA_SetVolume(IntPtr vca, float value);
    
};

} // namespace Studio
} // namespace FMOD


