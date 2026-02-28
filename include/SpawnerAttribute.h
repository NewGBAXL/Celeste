#pragma once

#include <system/string.h>
#include <system/attribute.h>

namespace Celeste {

// Token: 0x020001BB RID: 443
class SpawnerAttribute : public System::Attribute
{
    typedef SpawnerAttribute ThisType;
    typedef System::Attribute BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::String Name;
    
    SpawnerAttribute(System::String name = nullptr);
    
};

} // namespace Celeste


