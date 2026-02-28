#include "Monocle/VirtualJoystick.h"

#include "Monocle/MInput.h"
#include "Monocle/Binding.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(2769217422u, ::Monocle::VirtualJoystick, ThisTypeBaseTypesInfo);

Microsoft::Xna::Framework::Vector2 VirtualJoystick::get_Value()
{
    return pr_Value;
}

void VirtualJoystick::set_Value(Microsoft::Xna::Framework::Vector2 value)
{
    pr_Value = value;
}

Microsoft::Xna::Framework::Vector2 VirtualJoystick::get_PreviousValue()
{
    return pr_PreviousValue;
}

void VirtualJoystick::set_PreviousValue(Microsoft::Xna::Framework::Vector2 value)
{
    pr_PreviousValue = value;
}

VirtualJoystick::VirtualJoystick(System::SharedPtr<Binding> up, System::SharedPtr<Binding> down, System::SharedPtr<Binding> left, System::SharedPtr<Binding> right, int32_t gamepadIndex, float threshold, VirtualInput::OverlapBehaviors overlapBehavior /* = Monocle::VirtualInput::OverlapBehaviors::TakeNewer*/)
    : Threshold(0), GamepadIndex(0), OverlapBehavior(((Monocle::VirtualInput::OverlapBehaviors)0)), InvertedX(false)
    , InvertedY(false), hTurned(false), vTurned(false)
{
    this->Up = up;
    this->Down = down;
    this->Left = left;
    this->Right = right;
    this->GamepadIndex = gamepadIndex;
    this->Threshold = threshold;
    this->OverlapBehavior = overlapBehavior;
}

VirtualJoystick::VirtualJoystick(System::SharedPtr<Binding> up, System::SharedPtr<Binding> upAlt, System::SharedPtr<Binding> down, System::SharedPtr<Binding> downAlt, System::SharedPtr<Binding> left, System::SharedPtr<Binding> leftAlt, System::SharedPtr<Binding> right, System::SharedPtr<Binding> rightAlt, int32_t gamepadIndex, float threshold, VirtualInput::OverlapBehaviors overlapBehavior /* = Monocle::VirtualInput::OverlapBehaviors::TakeNewer*/)
    : Threshold(0), GamepadIndex(0), OverlapBehavior(((Monocle::VirtualInput::OverlapBehaviors)0)), InvertedX(false)
    , InvertedY(false), hTurned(false), vTurned(false)
{
    this->Up = up;
    this->Down = down;
    this->Left = left;
    this->Right = right;
    this->UpAlt = upAlt;
    this->DownAlt = downAlt;
    this->LeftAlt = leftAlt;
    this->RightAlt = rightAlt;
    this->GamepadIndex = gamepadIndex;
    this->Threshold = threshold;
    this->OverlapBehavior = overlapBehavior;
}

void VirtualJoystick::Update()
{
    this->previousValue = this->value;
    if (!MInput::Disabled)
    {
        Microsoft::Xna::Framework::Vector2 zero = this->value;
        float num = this->Right->Axis(this->GamepadIndex, 0.f);
        float num2 = this->Left->Axis(this->GamepadIndex, 0.f);
        float num3 = this->Down->Axis(this->GamepadIndex, 0.f);
        float num4 = this->Up->Axis(this->GamepadIndex, 0.f);
        if (num == 0.f && this->RightAlt != nullptr)
        {
            num = this->RightAlt->Axis(this->GamepadIndex, 0.f);
        }
        if (num2 == 0.f && this->LeftAlt != nullptr)
        {
            num2 = this->LeftAlt->Axis(this->GamepadIndex, 0.f);
        }
        if (num3 == 0.f && this->DownAlt != nullptr)
        {
            num3 = this->DownAlt->Axis(this->GamepadIndex, 0.f);
        }
        if (num4 == 0.f && this->UpAlt != nullptr)
        {
            num4 = this->UpAlt->Axis(this->GamepadIndex, 0.f);
        }
        if (num > num2)
        {
            num2 = 0.f;
        }
        else if (num2 > num)
        {
            num = 0.f;
        }
        if (num3 > num4)
        {
            num4 = 0.f;
        }
        else if (num4 > num3)
        {
            num3 = 0.f;
        }
        if (num != 0.f && num2 != 0.f)
        {
            switch (this->OverlapBehavior)
            {
                case Monocle::VirtualInput::OverlapBehaviors::CancelOut:
                    zero.X = 0.f;
                    break;
                
                case Monocle::VirtualInput::OverlapBehaviors::TakeOlder:
                    if (zero.X > 0.f)
                    {
                        zero.X = num;
                    }
                    else if (zero.X < 0.f)
                    {
                        zero.X = num2;
                    }
                    break;
                
                case Monocle::VirtualInput::OverlapBehaviors::TakeNewer:
                    if (!this->hTurned)
                    {
                        if (zero.X > 0.f)
                        {
                            zero.X = -num2;
                        }
                        else if (zero.X < 0.f)
                        {
                            zero.X = num;
                        }
                        this->hTurned = true;
                    }
                    else if (zero.X > 0.f)
                    {
                        zero.X = num;
                    }
                    else if (zero.X < 0.f)
                    {
                        zero.X = -num2;
                    }
                    break;
                
            }
        }
        else if (num != 0.f)
        {
            this->hTurned = false;
            zero.X = num;
        }
        else if (num2 != 0.f)
        {
            this->hTurned = false;
            zero.X = -num2;
        }
        else
        {
            this->hTurned = false;
            zero.X = 0.f;
        }
        if (num3 != 0.f && num4 != 0.f)
        {
            switch (this->OverlapBehavior)
            {
                case Monocle::VirtualInput::OverlapBehaviors::CancelOut:
                    zero.Y = 0.f;
                    break;
                
                case Monocle::VirtualInput::OverlapBehaviors::TakeOlder:
                    if (zero.Y > 0.f)
                    {
                        zero.Y = num3;
                    }
                    else if (zero.Y < 0.f)
                    {
                        zero.Y = -num4;
                    }
                    break;
                
                case Monocle::VirtualInput::OverlapBehaviors::TakeNewer:
                    if (!this->vTurned)
                    {
                        if (zero.Y > 0.f)
                        {
                            zero.Y = -num4;
                        }
                        else if (zero.Y < 0.f)
                        {
                            zero.Y = num3;
                        }
                        this->vTurned = true;
                    }
                    else if (zero.Y > 0.f)
                    {
                        zero.Y = num3;
                    }
                    else if (zero.Y < 0.f)
                    {
                        zero.Y = -num4;
                    }
                    break;
                
            }
        }
        else if (num3 != 0.f)
        {
            this->vTurned = false;
            zero.Y = num3;
        }
        else if (num4 != 0.f)
        {
            this->vTurned = false;
            zero.Y = -num4;
        }
        else
        {
            this->vTurned = false;
            zero.Y = 0.f;
        }
        if (zero.Length() < this->Threshold)
        {
            zero = Microsoft::Xna::Framework::Vector2::get_Zero();
        }
        this->value = zero;
    }
    this->set_Value(Microsoft::Xna::Framework::Vector2(this->InvertedX ? (this->value.X * -1.f) : this->value.X, this->InvertedY ? (this->value.Y * -1.f) : this->value.Y));
    this->set_PreviousValue(Microsoft::Xna::Framework::Vector2(this->InvertedX ? (this->previousValue.X * -1.f) : this->previousValue.X, this->InvertedY ? (this->previousValue.Y * -1.f) : this->previousValue.Y));
}

Microsoft::Xna::Framework::Vector2 VirtualJoystick::to_Vector2(System::SharedPtr<VirtualJoystick> joystick)
{
    return joystick->get_Value();
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void VirtualJoystick::GetSharedMembers(System::Object::shared_members_type& result) const
{
    VirtualInput::GetSharedMembers(result);
    
    result.Add("Monocle::VirtualJoystick::Up", this->Up);
    result.Add("Monocle::VirtualJoystick::Down", this->Down);
    result.Add("Monocle::VirtualJoystick::Left", this->Left);
    result.Add("Monocle::VirtualJoystick::Right", this->Right);
    result.Add("Monocle::VirtualJoystick::UpAlt", this->UpAlt);
    result.Add("Monocle::VirtualJoystick::DownAlt", this->DownAlt);
    result.Add("Monocle::VirtualJoystick::LeftAlt", this->LeftAlt);
    result.Add("Monocle::VirtualJoystick::RightAlt", this->RightAlt);
    result.Add("Monocle::VirtualJoystick::OverlapBehavior", this->OverlapBehavior);
    result.Add("Monocle::VirtualJoystick::pr_Value", this->pr_Value);
    result.Add("Monocle::VirtualJoystick::pr_PreviousValue", this->pr_PreviousValue);
    result.Add("Monocle::VirtualJoystick::value", this->value);
    result.Add("Monocle::VirtualJoystick::previousValue", this->previousValue);
}
#endif

} // namespace Monocle
