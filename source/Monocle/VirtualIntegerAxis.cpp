#include "Monocle/VirtualIntegerAxis.h"

#include "Monocle/MInput.h"
#include "Monocle/Binding.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(864695213u, ::Monocle::VirtualIntegerAxis, ThisTypeBaseTypesInfo);

VirtualIntegerAxis::VirtualIntegerAxis() : Threshold(0), GamepadIndex(0)
    , OverlapBehavior(((Monocle::VirtualInput::OverlapBehaviors)0)), Inverted(false), Value(0), PreviousValue(0)
    , turned(false)
{
}

VirtualIntegerAxis::VirtualIntegerAxis(System::SharedPtr<Binding> negative, System::SharedPtr<Binding> positive, int32_t gamepadIndex, float threshold, VirtualInput::OverlapBehaviors overlapBehavior /* = Monocle::VirtualInput::OverlapBehaviors::TakeNewer*/)
    : Threshold(0), GamepadIndex(0), OverlapBehavior(((Monocle::VirtualInput::OverlapBehaviors)0)), Inverted(false)
    , Value(0), PreviousValue(0), turned(false)
{
    this->Positive = positive;
    this->Negative = negative;
    this->Threshold = threshold;
    this->GamepadIndex = gamepadIndex;
    this->OverlapBehavior = overlapBehavior;
}

VirtualIntegerAxis::VirtualIntegerAxis(System::SharedPtr<Binding> negative, System::SharedPtr<Binding> negativeAlt, System::SharedPtr<Binding> positive, System::SharedPtr<Binding> positiveAlt, int32_t gamepadIndex, float threshold, VirtualInput::OverlapBehaviors overlapBehavior /* = Monocle::VirtualInput::OverlapBehaviors::TakeNewer*/)
    : Threshold(0), GamepadIndex(0), OverlapBehavior(((Monocle::VirtualInput::OverlapBehaviors)0)), Inverted(false)
    , Value(0), PreviousValue(0), turned(false)
{
    this->Positive = positive;
    this->Negative = negative;
    this->PositiveAlt = positiveAlt;
    this->NegativeAlt = negativeAlt;
    this->Threshold = threshold;
    this->GamepadIndex = gamepadIndex;
    this->OverlapBehavior = overlapBehavior;
}

void VirtualIntegerAxis::Update()
{
    this->PreviousValue = this->Value;
    if (!MInput::Disabled)
    {
        bool flag = this->Positive->Axis(this->GamepadIndex, this->Threshold) > 0.f || (this->PositiveAlt != nullptr && this->PositiveAlt->Axis(this->GamepadIndex, this->Threshold) > 0.f);
        bool flag2 = this->Negative->Axis(this->GamepadIndex, this->Threshold) > 0.f || (this->NegativeAlt != nullptr && this->NegativeAlt->Axis(this->GamepadIndex, this->Threshold) > 0.f);
        if (flag && flag2)
        {
            switch (this->OverlapBehavior)
            {
                case Monocle::VirtualInput::OverlapBehaviors::CancelOut:
                    this->Value = 0;
                    break;
                
                case Monocle::VirtualInput::OverlapBehaviors::TakeOlder:
                    this->Value = this->PreviousValue;
                    break;
                
                case Monocle::VirtualInput::OverlapBehaviors::TakeNewer:
                    if (!this->turned)
                    {
                        this->Value *= -1;
                        this->turned = true;
                    }
                    break;
                
            }
        }
        else if (flag)
        {
            this->turned = false;
            this->Value = 1;
        }
        else if (flag2)
        {
            this->turned = false;
            this->Value = -1;
        }
        else
        {
            this->turned = false;
            this->Value = 0;
        }
        if (this->Inverted)
        {
            this->Value = -this->Value;
        }
    }
}

float VirtualIntegerAxis::to_Single(System::SharedPtr<VirtualIntegerAxis> axis)
{
    return (float)axis->Value;
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void VirtualIntegerAxis::GetSharedMembers(System::Object::shared_members_type& result) const
{
    VirtualInput::GetSharedMembers(result);
    
    result.Add("Monocle::VirtualIntegerAxis::Positive", this->Positive);
    result.Add("Monocle::VirtualIntegerAxis::Negative", this->Negative);
    result.Add("Monocle::VirtualIntegerAxis::PositiveAlt", this->PositiveAlt);
    result.Add("Monocle::VirtualIntegerAxis::NegativeAlt", this->NegativeAlt);
    result.Add("Monocle::VirtualIntegerAxis::OverlapBehavior", this->OverlapBehavior);
}
#endif

} // namespace Monocle
