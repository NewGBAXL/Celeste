#pragma once

#include <system/shared_ptr.h>
#include <cstdint>

#include "Monocle/VirtualInput.h"

namespace Monocle
{
class Binding;
} // namespace Monocle

namespace Monocle {

// Token: 0x02000111 RID: 273
class VirtualIntegerAxis : public VirtualInput
{
    typedef VirtualIntegerAxis ThisType;
    typedef VirtualInput BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::SharedPtr<Binding> Positive;
    System::SharedPtr<Binding> Negative;
    System::SharedPtr<Binding> PositiveAlt;
    System::SharedPtr<Binding> NegativeAlt;
    float Threshold;
    int32_t GamepadIndex;
    VirtualInput::OverlapBehaviors OverlapBehavior;
    bool Inverted;
    int32_t Value;
    int32_t PreviousValue;
    
    VirtualIntegerAxis();
    VirtualIntegerAxis(System::SharedPtr<Binding> negative, System::SharedPtr<Binding> positive, int32_t gamepadIndex, float threshold, VirtualInput::OverlapBehaviors overlapBehavior = Monocle::VirtualInput::OverlapBehaviors::TakeNewer);
    VirtualIntegerAxis(System::SharedPtr<Binding> negative, System::SharedPtr<Binding> negativeAlt, System::SharedPtr<Binding> positive, System::SharedPtr<Binding> positiveAlt, int32_t gamepadIndex, float threshold, VirtualInput::OverlapBehaviors overlapBehavior = Monocle::VirtualInput::OverlapBehaviors::TakeNewer);
    
    void Update() override;
    
    static float to_Single(System::SharedPtr<VirtualIntegerAxis> axis);
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool turned;
    
};

} // namespace Monocle


