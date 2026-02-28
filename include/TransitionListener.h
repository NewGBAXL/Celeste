#pragma once

#include "Monocle/Component.h"

namespace Monocle
{
class Component;
} // namespace Monocle

namespace Celeste {

// Token: 0x020002BE RID: 702
class TransitionListener : public Monocle::Component
{
    typedef TransitionListener ThisType;
    typedef Monocle::Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::Action<> OnInBegin;
    System::Action<> OnInEnd;
    System::Action<float> OnIn;
    System::Action<> OnOutBegin;
    System::Action<float> OnOut;
    
    TransitionListener();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Celeste


