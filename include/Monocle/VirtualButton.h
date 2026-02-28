#pragma once

#include <system/shared_ptr.h>
#include <system/nullable.h>
#include <cstdint>

#include "Monocle/VirtualInput.h"

namespace Monocle
{
class Binding;
} // namespace Monocle

namespace Monocle {

// Token: 0x0200010E RID: 270
class VirtualButton : public VirtualInput
{
    typedef VirtualButton ThisType;
    typedef VirtualInput BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    bool get_Repeating();
    bool get_Check();
    bool get_Pressed();
    bool get_Released();
    
    System::SharedPtr<Monocle::Binding> Binding;
    float Threshold;
    float BufferTime;
    int32_t GamepadIndex;
    System::Nullable<Microsoft::Xna::Framework::Input::Keys> DebugOverridePressed;
    
    VirtualButton(System::SharedPtr<Monocle::Binding> binding, int32_t gamepadIndex, float bufferTime, float triggerThreshold);
    VirtualButton();
    
    void SetRepeat(float repeatTime);
    void SetRepeat(float firstRepeatTime, float multiRepeatTime);
    void Update() override;
    void ConsumeBuffer();
    void ConsumePress();
    
    static bool to_Boolean(System::SharedPtr<VirtualButton> button);
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool pr_Repeating;
    
    void set_Repeating(bool value);
    
    float firstRepeatTime;
    float multiRepeatTime;
    float bufferCounter;
    float repeatCounter;
    bool canRepeat;
    bool consumed;
    
};

} // namespace Monocle


