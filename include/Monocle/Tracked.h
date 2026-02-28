#pragma once

#include <system/attribute.h>

namespace Monocle {

// Token: 0x02000139 RID: 313
class Tracked : public System::Attribute
{
    typedef Tracked ThisType;
    typedef System::Attribute BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    bool Inherited;
    
    Tracked(bool inherited = false);
    
};

} // namespace Monocle


