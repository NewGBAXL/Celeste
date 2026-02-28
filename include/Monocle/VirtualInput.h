#pragma once

#include <system/object.h>

namespace Monocle {

// Token: 0x0200010F RID: 271
class VirtualInput : public System::Object
{
    typedef VirtualInput ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    enum class OverlapBehaviors
    {
        CancelOut,
        TakeOlder,
        TakeNewer
    };
    
    enum class ThresholdModes
    {
        LargerThan,
        LessThan,
        EqualTo
    };
    
    
public:

    VirtualInput();
    
    void Deregister();
    virtual void Update() = 0;
    
protected:

    virtual ~VirtualInput();
    
};

} // namespace Monocle


