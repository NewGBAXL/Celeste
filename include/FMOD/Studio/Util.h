#pragma once

#include <system/array.h>
#include <cstdint>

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

// Token: 0x020000DC RID: 220
class Util : public System::Object
{
    typedef Util ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static RESULT ParseID(System::String idString, System::Guid& id);
    
private:

    static RESULT FMOD_Studio_ParseID(System::ArrayPtr<uint8_t> idString, System::Guid& id);
    
};

} // namespace Studio
} // namespace FMOD


