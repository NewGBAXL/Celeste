#include "Monocle/VirtualButton.h"

#include "Monocle/MInput.h"
#include "Monocle/Engine.h"
#include "Monocle/Binding.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(1078099044u, ::Monocle::VirtualButton, ThisTypeBaseTypesInfo);

bool VirtualButton::get_Repeating()
{
    return pr_Repeating;
}

void VirtualButton::set_Repeating(bool value)
{
    pr_Repeating = value;
}

bool VirtualButton::get_Check()
{
    return !MInput::Disabled && this->Binding->Check(this->GamepadIndex, this->Threshold);
}

bool VirtualButton::get_Pressed()
{
    return (this->DebugOverridePressed != nullptr && MInput::get_Keyboard()->Check(this->DebugOverridePressed.get_Value())) || (!MInput::Disabled && !this->consumed && (this->bufferCounter > 0.f || this->get_Repeating() || this->Binding->Pressed(this->GamepadIndex, this->Threshold)));
}

bool VirtualButton::get_Released()
{
    return !MInput::Disabled && this->Binding->Released(this->GamepadIndex, this->Threshold);
}

VirtualButton::VirtualButton(System::SharedPtr<Monocle::Binding> binding, int32_t gamepadIndex, float bufferTime, float triggerThreshold)
    : pr_Repeating(false), Threshold(0), BufferTime(0), GamepadIndex(0), firstRepeatTime(0), multiRepeatTime(0)
    , bufferCounter(0), repeatCounter(0), canRepeat(false), consumed(false)
{
    this->Binding = binding;
    this->GamepadIndex = gamepadIndex;
    this->BufferTime = bufferTime;
    this->Threshold = triggerThreshold;
}

VirtualButton::VirtualButton() : pr_Repeating(false), Threshold(0), BufferTime(0), GamepadIndex(0), firstRepeatTime(0)
    , multiRepeatTime(0), bufferCounter(0), repeatCounter(0), canRepeat(false), consumed(false)
{
}

void VirtualButton::SetRepeat(float repeatTime)
{
    this->SetRepeat(repeatTime, repeatTime);
}

void VirtualButton::SetRepeat(float firstRepeatTime, float multiRepeatTime)
{
    this->firstRepeatTime = firstRepeatTime;
    this->multiRepeatTime = multiRepeatTime;
    this->canRepeat = (this->firstRepeatTime > 0.f);
    if (!this->canRepeat)
    {
        this->set_Repeating(false);
    }
}

void VirtualButton::Update()
{
    this->consumed = false;
    this->bufferCounter -= Engine::get_DeltaTime();
    bool flag = false;
    if (this->Binding->Pressed(this->GamepadIndex, this->Threshold))
    {
        this->bufferCounter = this->BufferTime;
        flag = true;
    }
    else if (this->Binding->Check(this->GamepadIndex, this->Threshold))
    {
        flag = true;
    }
    if (!flag)
    {
        this->set_Repeating(false);
        this->repeatCounter = 0.f;
        this->bufferCounter = 0.f;
        return;
    }
    if (this->canRepeat)
    {
        this->set_Repeating(false);
        if (this->repeatCounter == 0.f)
        {
            this->repeatCounter = this->firstRepeatTime;
            return;
        }
        this->repeatCounter -= Engine::get_DeltaTime();
        if (this->repeatCounter <= 0.f)
        {
            this->set_Repeating(true);
            this->repeatCounter = this->multiRepeatTime;
        }
    }
}

void VirtualButton::ConsumeBuffer()
{
    this->bufferCounter = 0.f;
}

void VirtualButton::ConsumePress()
{
    this->bufferCounter = 0.f;
    this->consumed = true;
}

bool VirtualButton::to_Boolean(System::SharedPtr<VirtualButton> button)
{
    return button->get_Check();
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void VirtualButton::GetSharedMembers(System::Object::shared_members_type& result) const
{
    VirtualInput::GetSharedMembers(result);
    
    result.Add("Monocle::VirtualButton::Binding", this->Binding);
    result.Add("Monocle::VirtualButton::DebugOverridePressed", this->DebugOverridePressed);
}
#endif

} // namespace Monocle
