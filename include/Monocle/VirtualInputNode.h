#pragma once

#include <system/object.h>

namespace Monocle {

// Token: 0x02000110 RID: 272
class VirtualInputNode : public System::Object
{
    typedef VirtualInputNode ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    virtual void Update();
    
};

} // namespace Monocle


