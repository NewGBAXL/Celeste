#pragma once

#include <system/shared_ptr.h>
#include <cstdint>

#include "Monocle/VirtualInput.h"

namespace Monocle
{
class Binding;
} // namespace Monocle

namespace Monocle {

// Token: 0x02000112 RID: 274
class VirtualJoystick : public VirtualInput
{
    typedef VirtualJoystick ThisType;
    typedef VirtualInput BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    Microsoft::Xna::Framework::Vector2 get_Value();
    Microsoft::Xna::Framework::Vector2 get_PreviousValue();
    
    System::SharedPtr<Binding> Up;
    System::SharedPtr<Binding> Down;
    System::SharedPtr<Binding> Left;
    System::SharedPtr<Binding> Right;
    System::SharedPtr<Binding> UpAlt;
    System::SharedPtr<Binding> DownAlt;
    System::SharedPtr<Binding> LeftAlt;
    System::SharedPtr<Binding> RightAlt;
    float Threshold;
    int32_t GamepadIndex;
    VirtualInput::OverlapBehaviors OverlapBehavior;
    bool InvertedX;
    bool InvertedY;
    
    VirtualJoystick(System::SharedPtr<Binding> up, System::SharedPtr<Binding> down, System::SharedPtr<Binding> left, System::SharedPtr<Binding> right, int32_t gamepadIndex, float threshold, VirtualInput::OverlapBehaviors overlapBehavior = Monocle::VirtualInput::OverlapBehaviors::TakeNewer);
    VirtualJoystick(System::SharedPtr<Binding> up, System::SharedPtr<Binding> upAlt, System::SharedPtr<Binding> down, System::SharedPtr<Binding> downAlt, System::SharedPtr<Binding> left, System::SharedPtr<Binding> leftAlt, System::SharedPtr<Binding> right, System::SharedPtr<Binding> rightAlt, int32_t gamepadIndex, float threshold, VirtualInput::OverlapBehaviors overlapBehavior = Monocle::VirtualInput::OverlapBehaviors::TakeNewer);
    
    void Update() override;
    
    static Microsoft::Xna::Framework::Vector2 to_Vector2(System::SharedPtr<VirtualJoystick> joystick);
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    Microsoft::Xna::Framework::Vector2 pr_Value;
    
    void set_Value(Microsoft::Xna::Framework::Vector2 value);
    
    Microsoft::Xna::Framework::Vector2 pr_PreviousValue;
    
    void set_PreviousValue(Microsoft::Xna::Framework::Vector2 value);
    
    Microsoft::Xna::Framework::Vector2 value;
    Microsoft::Xna::Framework::Vector2 previousValue;
    bool hTurned;
    bool vTurned;
    
};

} // namespace Monocle


