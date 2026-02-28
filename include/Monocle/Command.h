#pragma once

#include <system/string.h>
#include <system/attribute.h>

namespace Monocle {

// Token: 0x02000128 RID: 296
class Command : public System::Attribute
{
    typedef Command ThisType;
    typedef System::Attribute BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::String Name;
    System::String Help;
    
    Command(System::String name, System::String help);
    
};

} // namespace Monocle


