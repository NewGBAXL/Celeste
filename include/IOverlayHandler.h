#pragma once

#include <system/object.h>

namespace Celeste
{
class Overlay;
} // namespace Celeste

namespace Celeste {

// Token: 0x02000245 RID: 581
class IOverlayHandler : public virtual System::Object
{
    typedef IOverlayHandler ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    virtual System::SharedPtr<Celeste::Overlay> get_Overlay() = 0;
    virtual void set_Overlay(System::SharedPtr<Celeste::Overlay> value) = 0;
    
};

} // namespace Celeste


