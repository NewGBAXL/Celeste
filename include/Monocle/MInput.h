#pragma once

#include <system/enum_helpers.h>
#include <system/array.h>
#include <cstdint>

namespace Microsoft
{
namespace Xna
{
namespace Framework
{
namespace Input
{
enum class Buttons;
enum class Keys;
} // namespace Input
enum class PlayerIndex;
class Vector2;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Engine;
class VirtualInput;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class List;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Monocle {

// Token: 0x0200010D RID: 269
class MInput
{
    typedef MInput ThisType;
    
    friend class Engine;
    friend class VirtualInput;
    
public:

    class KeyboardData : public System::Object
    {
        typedef KeyboardData ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
        friend class MInput;
        
    public:
    
        Microsoft::Xna::Framework::Input::KeyboardState PreviousState;
        Microsoft::Xna::Framework::Input::KeyboardState CurrentState;
        
        bool HasAnyInput();
        bool Check(Microsoft::Xna::Framework::Input::Keys key);
        bool Pressed(Microsoft::Xna::Framework::Input::Keys key);
        bool Released(Microsoft::Xna::Framework::Input::Keys key);
        bool Check(Microsoft::Xna::Framework::Input::Keys keyA, Microsoft::Xna::Framework::Input::Keys keyB);
        bool Pressed(Microsoft::Xna::Framework::Input::Keys keyA, Microsoft::Xna::Framework::Input::Keys keyB);
        bool Released(Microsoft::Xna::Framework::Input::Keys keyA, Microsoft::Xna::Framework::Input::Keys keyB);
        bool Check(Microsoft::Xna::Framework::Input::Keys keyA, Microsoft::Xna::Framework::Input::Keys keyB, Microsoft::Xna::Framework::Input::Keys keyC);
        bool Pressed(Microsoft::Xna::Framework::Input::Keys keyA, Microsoft::Xna::Framework::Input::Keys keyB, Microsoft::Xna::Framework::Input::Keys keyC);
        bool Released(Microsoft::Xna::Framework::Input::Keys keyA, Microsoft::Xna::Framework::Input::Keys keyB, Microsoft::Xna::Framework::Input::Keys keyC);
        int32_t AxisCheck(Microsoft::Xna::Framework::Input::Keys negative, Microsoft::Xna::Framework::Input::Keys positive);
        int32_t AxisCheck(Microsoft::Xna::Framework::Input::Keys negative, Microsoft::Xna::Framework::Input::Keys positive, int32_t both);
        
    protected:
    
        KeyboardData();
        
        MEMBER_FUNCTION_MAKE_OBJECT_DECLARATION(KeyboardData, CODEPORTING_ARGS());
        void Update();
        void UpdateNull();
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    class MouseData : public System::Object
    {
        typedef MouseData ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
        friend class MInput;
        
    public:
    
        bool get_CheckLeftButton();
        bool get_CheckRightButton();
        bool get_CheckMiddleButton();
        bool get_PressedLeftButton();
        bool get_PressedRightButton();
        bool get_PressedMiddleButton();
        bool get_ReleasedLeftButton();
        bool get_ReleasedRightButton();
        bool get_ReleasedMiddleButton();
        int32_t get_Wheel();
        int32_t get_WheelDelta();
        bool get_WasMoved();
        float get_X();
        void set_X(float value);
        float get_Y();
        void set_Y(float value);
        Microsoft::Xna::Framework::Vector2 get_Position();
        void set_Position(Microsoft::Xna::Framework::Vector2 value);
        
        Microsoft::Xna::Framework::Input::MouseState PreviousState;
        Microsoft::Xna::Framework::Input::MouseState CurrentState;
        
    protected:
    
        MouseData();
        
        MEMBER_FUNCTION_MAKE_OBJECT_DECLARATION(MouseData, CODEPORTING_ARGS());
        void Update();
        void UpdateNull();
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    class GamePadData : public System::Object
    {
        typedef GamePadData ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
        friend class MInput;
        
    public:
    
        int32_t get_DPadHorizontal();
        int32_t get_DPadVertical();
        Microsoft::Xna::Framework::Vector2 get_DPad();
        bool get_DPadLeftCheck();
        bool get_DPadLeftPressed();
        bool get_DPadLeftReleased();
        bool get_DPadRightCheck();
        bool get_DPadRightPressed();
        bool get_DPadRightReleased();
        bool get_DPadUpCheck();
        bool get_DPadUpPressed();
        bool get_DPadUpReleased();
        bool get_DPadDownCheck();
        bool get_DPadDownPressed();
        bool get_DPadDownReleased();
        
        Microsoft::Xna::Framework::PlayerIndex PlayerIndex;
        Microsoft::Xna::Framework::Input::GamePadState PreviousState;
        Microsoft::Xna::Framework::Input::GamePadState CurrentState;
        bool Attached;
        bool HadInputThisFrame;
        
        bool HasAnyInput();
        void Update();
        void UpdateNull();
        void Rumble(float strength, float time);
        void StopRumble();
        bool Check(Microsoft::Xna::Framework::Input::Buttons button);
        bool Pressed(Microsoft::Xna::Framework::Input::Buttons button);
        bool Released(Microsoft::Xna::Framework::Input::Buttons button);
        bool Check(Microsoft::Xna::Framework::Input::Buttons buttonA, Microsoft::Xna::Framework::Input::Buttons buttonB);
        bool Pressed(Microsoft::Xna::Framework::Input::Buttons buttonA, Microsoft::Xna::Framework::Input::Buttons buttonB);
        bool Released(Microsoft::Xna::Framework::Input::Buttons buttonA, Microsoft::Xna::Framework::Input::Buttons buttonB);
        bool Check(Microsoft::Xna::Framework::Input::Buttons buttonA, Microsoft::Xna::Framework::Input::Buttons buttonB, Microsoft::Xna::Framework::Input::Buttons buttonC);
        bool Pressed(Microsoft::Xna::Framework::Input::Buttons buttonA, Microsoft::Xna::Framework::Input::Buttons buttonB, Microsoft::Xna::Framework::Input::Buttons buttonC);
        bool Released(Microsoft::Xna::Framework::Input::Buttons buttonA, Microsoft::Xna::Framework::Input::Buttons buttonB, Microsoft::Xna::Framework::Input::Buttons buttonC);
        Microsoft::Xna::Framework::Vector2 GetLeftStick();
        Microsoft::Xna::Framework::Vector2 GetLeftStick(float deadzone);
        Microsoft::Xna::Framework::Vector2 GetRightStick();
        Microsoft::Xna::Framework::Vector2 GetRightStick(float deadzone);
        bool LeftStickLeftCheck(float deadzone);
        bool LeftStickLeftPressed(float deadzone);
        bool LeftStickLeftReleased(float deadzone);
        bool LeftStickRightCheck(float deadzone);
        bool LeftStickRightPressed(float deadzone);
        bool LeftStickRightReleased(float deadzone);
        bool LeftStickDownCheck(float deadzone);
        bool LeftStickDownPressed(float deadzone);
        bool LeftStickDownReleased(float deadzone);
        bool LeftStickUpCheck(float deadzone);
        bool LeftStickUpPressed(float deadzone);
        bool LeftStickUpReleased(float deadzone);
        float LeftStickHorizontal(float deadzone);
        float LeftStickVertical(float deadzone);
        bool RightStickLeftCheck(float deadzone);
        bool RightStickLeftPressed(float deadzone);
        bool RightStickLeftReleased(float deadzone);
        bool RightStickRightCheck(float deadzone);
        bool RightStickRightPressed(float deadzone);
        bool RightStickRightReleased(float deadzone);
        bool RightStickDownCheck(float deadzone);
        bool RightStickDownPressed(float deadzone);
        bool RightStickDownReleased(float deadzone);
        bool RightStickUpCheck(float deadzone);
        bool RightStickUpPressed(float deadzone);
        bool RightStickUpReleased(float deadzone);
        float RightStickHorizontal(float deadzone);
        float RightStickVertical(float deadzone);
        bool LeftTriggerCheck(float threshold);
        bool LeftTriggerPressed(float threshold);
        bool LeftTriggerReleased(float threshold);
        bool RightTriggerCheck(float threshold);
        bool RightTriggerPressed(float threshold);
        bool RightTriggerReleased(float threshold);
        float Axis(Microsoft::Xna::Framework::Input::Buttons button, float threshold);
        bool Check(Microsoft::Xna::Framework::Input::Buttons button, float threshold);
        bool Pressed(Microsoft::Xna::Framework::Input::Buttons button, float threshold);
        bool Released(Microsoft::Xna::Framework::Input::Buttons button, float threshold);
        
    protected:
    
        GamePadData(int32_t playerIndex);
        
        MEMBER_FUNCTION_MAKE_OBJECT_DECLARATION(GamePadData, CODEPORTING_ARGS(int32_t playerIndex));
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    private:
    
        float rumbleStrength;
        float rumbleTime;
        
    };
    
    
public:

    static System::SharedPtr<MInput::KeyboardData> get_Keyboard();
    static System::SharedPtr<MInput::MouseData> get_Mouse();
    static System::ArrayPtr<System::SharedPtr<MInput::GamePadData>> get_GamePads();
    
    static bool Active;
    static bool Disabled;
    static bool ControllerHasFocus;
    static bool IsControllerFocused;
    
    static void UpdateNull();
    static void RumbleFirst(float strength, float time);
    static int32_t Axis(bool negative, bool positive, int32_t bothValue);
    static int32_t Axis(float axisValue, float deadzone);
    static int32_t Axis(bool negative, bool positive, int32_t bothValue, float axisValue, float deadzone);
    
protected:

    static System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<VirtualInput>>> VirtualInputs;
    
    static void Initialize();
    static void Shutdown();
    static void Update();
    
private:

    static System::SharedPtr<MInput::KeyboardData> pr_Keyboard;
    
    static void set_Keyboard(System::SharedPtr<MInput::KeyboardData> value);
    
    static System::SharedPtr<MInput::MouseData> pr_Mouse;
    
    static void set_Mouse(System::SharedPtr<MInput::MouseData> value);
    
    static System::ArrayPtr<System::SharedPtr<MInput::GamePadData>> pr_GamePads;
    
    static void set_GamePads(System::ArrayPtr<System::SharedPtr<MInput::GamePadData>> value);
    
    static void UpdateVirtualInputs();
    
public:
    MInput() = delete;
};

} // namespace Monocle


