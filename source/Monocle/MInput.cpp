#include "Monocle/MInput.h"

#include <system/scope_guard.h>
#include <system/math.h>
#include <system/default.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator.h>

#include "Monocle/VirtualInput.h"
#include "Monocle/Engine.h"
#include "Monocle/Commands_.h"
#include "Monocle/Calc.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(1453882343u, ::Monocle::MInput::KeyboardData, ThisTypeBaseTypesInfo);

MInput::KeyboardData::KeyboardData()
{
}

MEMBER_FUNCTION_MAKE_OBJECT_DEFINITION(MInput::KeyboardData, CODEPORTING_ARGS(), CODEPORTING_ARGS());

void MInput::KeyboardData::Update()
{
    this->PreviousState = this->CurrentState;
    this->CurrentState = Microsoft::Xna::Framework::Input::Keyboard::GetState();
}

void MInput::KeyboardData::UpdateNull()
{
    this->PreviousState = this->CurrentState;
    this->CurrentState = System::Default<Microsoft::Xna::Framework::Input::KeyboardState>();
    this->CurrentState.GetPressedKeys();
}

bool MInput::KeyboardData::HasAnyInput()
{
    return this->CurrentState.GetPressedKeys()->get_Length() != 0;
}

bool MInput::KeyboardData::Check(Microsoft::Xna::Framework::Input::Keys key)
{
    return !MInput::Disabled && key != Microsoft::Xna::Framework::Input::Keys::None && this->CurrentState.IsKeyDown(key);
}

bool MInput::KeyboardData::Pressed(Microsoft::Xna::Framework::Input::Keys key)
{
    return !MInput::Disabled && (key != Microsoft::Xna::Framework::Input::Keys::None && this->CurrentState.IsKeyDown(key)) && !this->PreviousState.IsKeyDown(key);
}

bool MInput::KeyboardData::Released(Microsoft::Xna::Framework::Input::Keys key)
{
    return !MInput::Disabled && (key != Microsoft::Xna::Framework::Input::Keys::None && !this->CurrentState.IsKeyDown(key)) && this->PreviousState.IsKeyDown(key);
}

bool MInput::KeyboardData::Check(Microsoft::Xna::Framework::Input::Keys keyA, Microsoft::Xna::Framework::Input::Keys keyB)
{
    return this->Check(keyA) || this->Check(keyB);
}

bool MInput::KeyboardData::Pressed(Microsoft::Xna::Framework::Input::Keys keyA, Microsoft::Xna::Framework::Input::Keys keyB)
{
    return this->Pressed(keyA) || this->Pressed(keyB);
}

bool MInput::KeyboardData::Released(Microsoft::Xna::Framework::Input::Keys keyA, Microsoft::Xna::Framework::Input::Keys keyB)
{
    return this->Released(keyA) || this->Released(keyB);
}

bool MInput::KeyboardData::Check(Microsoft::Xna::Framework::Input::Keys keyA, Microsoft::Xna::Framework::Input::Keys keyB, Microsoft::Xna::Framework::Input::Keys keyC)
{
    return this->Check(keyA) || this->Check(keyB) || this->Check(keyC);
}

bool MInput::KeyboardData::Pressed(Microsoft::Xna::Framework::Input::Keys keyA, Microsoft::Xna::Framework::Input::Keys keyB, Microsoft::Xna::Framework::Input::Keys keyC)
{
    return this->Pressed(keyA) || this->Pressed(keyB) || this->Pressed(keyC);
}

bool MInput::KeyboardData::Released(Microsoft::Xna::Framework::Input::Keys keyA, Microsoft::Xna::Framework::Input::Keys keyB, Microsoft::Xna::Framework::Input::Keys keyC)
{
    return this->Released(keyA) || this->Released(keyB) || this->Released(keyC);
}

int32_t MInput::KeyboardData::AxisCheck(Microsoft::Xna::Framework::Input::Keys negative, Microsoft::Xna::Framework::Input::Keys positive)
{
    if (this->Check(negative))
    {
        if (this->Check(positive))
        {
            return 0;
        }
        return -1;
    }
    else
    {
        if (this->Check(positive))
        {
            return 1;
        }
        return 0;
    }
}

int32_t MInput::KeyboardData::AxisCheck(Microsoft::Xna::Framework::Input::Keys negative, Microsoft::Xna::Framework::Input::Keys positive, int32_t both)
{
    if (this->Check(negative))
    {
        if (this->Check(positive))
        {
            return both;
        }
        return -1;
    }
    else
    {
        if (this->Check(positive))
        {
            return 1;
        }
        return 0;
    }
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void MInput::KeyboardData::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Monocle::MInput::KeyboardData::PreviousState", this->PreviousState);
    result.Add("Monocle::MInput::KeyboardData::CurrentState", this->CurrentState);
}
#endif

RTTI_INFO_IMPL_HASH(3400439705u, ::Monocle::MInput::MouseData, ThisTypeBaseTypesInfo);

bool MInput::MouseData::get_CheckLeftButton()
{
    return this->CurrentState.get_LeftButton() == Microsoft::Xna::Framework::Input::ButtonState::Pressed;
}

bool MInput::MouseData::get_CheckRightButton()
{
    return this->CurrentState.get_RightButton() == Microsoft::Xna::Framework::Input::ButtonState::Pressed;
}

bool MInput::MouseData::get_CheckMiddleButton()
{
    return this->CurrentState.get_MiddleButton() == Microsoft::Xna::Framework::Input::ButtonState::Pressed;
}

bool MInput::MouseData::get_PressedLeftButton()
{
    return this->CurrentState.get_LeftButton() == Microsoft::Xna::Framework::Input::ButtonState::Pressed && this->PreviousState.get_LeftButton() == Microsoft::Xna::Framework::Input::ButtonState::Released;
}

bool MInput::MouseData::get_PressedRightButton()
{
    return this->CurrentState.get_RightButton() == Microsoft::Xna::Framework::Input::ButtonState::Pressed && this->PreviousState.get_RightButton() == Microsoft::Xna::Framework::Input::ButtonState::Released;
}

bool MInput::MouseData::get_PressedMiddleButton()
{
    return this->CurrentState.get_MiddleButton() == Microsoft::Xna::Framework::Input::ButtonState::Pressed && this->PreviousState.get_MiddleButton() == Microsoft::Xna::Framework::Input::ButtonState::Released;
}

bool MInput::MouseData::get_ReleasedLeftButton()
{
    return this->CurrentState.get_LeftButton() == Microsoft::Xna::Framework::Input::ButtonState::Released && this->PreviousState.get_LeftButton() == Microsoft::Xna::Framework::Input::ButtonState::Pressed;
}

bool MInput::MouseData::get_ReleasedRightButton()
{
    return this->CurrentState.get_RightButton() == Microsoft::Xna::Framework::Input::ButtonState::Released && this->PreviousState.get_RightButton() == Microsoft::Xna::Framework::Input::ButtonState::Pressed;
}

bool MInput::MouseData::get_ReleasedMiddleButton()
{
    return this->CurrentState.get_MiddleButton() == Microsoft::Xna::Framework::Input::ButtonState::Released && this->PreviousState.get_MiddleButton() == Microsoft::Xna::Framework::Input::ButtonState::Pressed;
}

int32_t MInput::MouseData::get_Wheel()
{
    return this->CurrentState.get_ScrollWheelValue();
}

int32_t MInput::MouseData::get_WheelDelta()
{
    return this->CurrentState.get_ScrollWheelValue() - this->PreviousState.get_ScrollWheelValue();
}

bool MInput::MouseData::get_WasMoved()
{
    return this->CurrentState.get_X() != this->PreviousState.get_X() || this->CurrentState.get_Y() != this->PreviousState.get_Y();
}

float MInput::MouseData::get_X()
{
    return this->get_Position().X;
}

void MInput::MouseData::set_X(float value)
{
    this->set_Position(Microsoft::Xna::Framework::Vector2(value, this->get_Position().Y));
}

float MInput::MouseData::get_Y()
{
    return this->get_Position().Y;
}

void MInput::MouseData::set_Y(float value)
{
    this->set_Position(Microsoft::Xna::Framework::Vector2(this->get_Position().X, value));
}

Microsoft::Xna::Framework::Vector2 MInput::MouseData::get_Position()
{
    return Microsoft::Xna::Framework::Vector2::Transform(Microsoft::Xna::Framework::Vector2((float)this->CurrentState.get_X(), (float)this->CurrentState.get_Y()), Microsoft::Xna::Framework::Matrix::Invert(Engine::ScreenMatrix));
}

void MInput::MouseData::set_Position(Microsoft::Xna::Framework::Vector2 value)
{
    Microsoft::Xna::Framework::Vector2 vector = Microsoft::Xna::Framework::Vector2::Transform(value, Engine::ScreenMatrix);
    Microsoft::Xna::Framework::Input::Mouse::SetPosition((int32_t)System::Math::Round((double)vector.X), (int32_t)System::Math::Round((double)vector.Y));
}

MInput::MouseData::MouseData()
{
    this->PreviousState = System::Default<Microsoft::Xna::Framework::Input::MouseState>();
    this->CurrentState = System::Default<Microsoft::Xna::Framework::Input::MouseState>();
}

MEMBER_FUNCTION_MAKE_OBJECT_DEFINITION(MInput::MouseData, CODEPORTING_ARGS(), CODEPORTING_ARGS());

void MInput::MouseData::Update()
{
    this->PreviousState = this->CurrentState;
    this->CurrentState = Microsoft::Xna::Framework::Input::Mouse::GetState();
}

void MInput::MouseData::UpdateNull()
{
    this->PreviousState = this->CurrentState;
    this->CurrentState = System::Default<Microsoft::Xna::Framework::Input::MouseState>();
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void MInput::MouseData::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Monocle::MInput::MouseData::PreviousState", this->PreviousState);
    result.Add("Monocle::MInput::MouseData::CurrentState", this->CurrentState);
}
#endif

RTTI_INFO_IMPL_HASH(1619315669u, ::Monocle::MInput::GamePadData, ThisTypeBaseTypesInfo);

int32_t MInput::GamePadData::get_DPadHorizontal()
{
    if (this->CurrentState.get_DPad().get_Right() == Microsoft::Xna::Framework::Input::ButtonState::Pressed)
    {
        return 1;
    }
    if (this->CurrentState.get_DPad().get_Left() != Microsoft::Xna::Framework::Input::ButtonState::Pressed)
    {
        return 0;
    }
    return -1;
}

int32_t MInput::GamePadData::get_DPadVertical()
{
    if (this->CurrentState.get_DPad().get_Down() == Microsoft::Xna::Framework::Input::ButtonState::Pressed)
    {
        return 1;
    }
    if (this->CurrentState.get_DPad().get_Up() != Microsoft::Xna::Framework::Input::ButtonState::Pressed)
    {
        return 0;
    }
    return -1;
}

Microsoft::Xna::Framework::Vector2 MInput::GamePadData::get_DPad()
{
    return Microsoft::Xna::Framework::Vector2((float)this->get_DPadHorizontal(), (float)this->get_DPadVertical());
}

bool MInput::GamePadData::get_DPadLeftCheck()
{
    return this->CurrentState.get_DPad().get_Left() == Microsoft::Xna::Framework::Input::ButtonState::Pressed;
}

bool MInput::GamePadData::get_DPadLeftPressed()
{
    return this->CurrentState.get_DPad().get_Left() == Microsoft::Xna::Framework::Input::ButtonState::Pressed && this->PreviousState.get_DPad().get_Left() == Microsoft::Xna::Framework::Input::ButtonState::Released;
}

bool MInput::GamePadData::get_DPadLeftReleased()
{
    return this->CurrentState.get_DPad().get_Left() == Microsoft::Xna::Framework::Input::ButtonState::Released && this->PreviousState.get_DPad().get_Left() == Microsoft::Xna::Framework::Input::ButtonState::Pressed;
}

bool MInput::GamePadData::get_DPadRightCheck()
{
    return this->CurrentState.get_DPad().get_Right() == Microsoft::Xna::Framework::Input::ButtonState::Pressed;
}

bool MInput::GamePadData::get_DPadRightPressed()
{
    return this->CurrentState.get_DPad().get_Right() == Microsoft::Xna::Framework::Input::ButtonState::Pressed && this->PreviousState.get_DPad().get_Right() == Microsoft::Xna::Framework::Input::ButtonState::Released;
}

bool MInput::GamePadData::get_DPadRightReleased()
{
    return this->CurrentState.get_DPad().get_Right() == Microsoft::Xna::Framework::Input::ButtonState::Released && this->PreviousState.get_DPad().get_Right() == Microsoft::Xna::Framework::Input::ButtonState::Pressed;
}

bool MInput::GamePadData::get_DPadUpCheck()
{
    return this->CurrentState.get_DPad().get_Up() == Microsoft::Xna::Framework::Input::ButtonState::Pressed;
}

bool MInput::GamePadData::get_DPadUpPressed()
{
    return this->CurrentState.get_DPad().get_Up() == Microsoft::Xna::Framework::Input::ButtonState::Pressed && this->PreviousState.get_DPad().get_Up() == Microsoft::Xna::Framework::Input::ButtonState::Released;
}

bool MInput::GamePadData::get_DPadUpReleased()
{
    return this->CurrentState.get_DPad().get_Up() == Microsoft::Xna::Framework::Input::ButtonState::Released && this->PreviousState.get_DPad().get_Up() == Microsoft::Xna::Framework::Input::ButtonState::Pressed;
}

bool MInput::GamePadData::get_DPadDownCheck()
{
    return this->CurrentState.get_DPad().get_Down() == Microsoft::Xna::Framework::Input::ButtonState::Pressed;
}

bool MInput::GamePadData::get_DPadDownPressed()
{
    return this->CurrentState.get_DPad().get_Down() == Microsoft::Xna::Framework::Input::ButtonState::Pressed && this->PreviousState.get_DPad().get_Down() == Microsoft::Xna::Framework::Input::ButtonState::Released;
}

bool MInput::GamePadData::get_DPadDownReleased()
{
    return this->CurrentState.get_DPad().get_Down() == Microsoft::Xna::Framework::Input::ButtonState::Released && this->PreviousState.get_DPad().get_Down() == Microsoft::Xna::Framework::Input::ButtonState::Pressed;
}

MInput::GamePadData::GamePadData(int32_t playerIndex) : PlayerIndex(((Microsoft::Xna::Framework::PlayerIndex)0))
    , Attached(false), HadInputThisFrame(false), rumbleStrength(0), rumbleTime(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->PlayerIndex = (Microsoft::Xna::Framework::PlayerIndex)Calc::Clamp(playerIndex, 0, 3);
}

MEMBER_FUNCTION_MAKE_OBJECT_DEFINITION(MInput::GamePadData, CODEPORTING_ARGS(int32_t playerIndex), CODEPORTING_ARGS(playerIndex));

bool MInput::GamePadData::HasAnyInput()
{
    return (!this->PreviousState.get_IsConnected() && this->CurrentState.get_IsConnected()) || this->PreviousState.get_Buttons() != this->CurrentState.get_Buttons() || this->PreviousState.get_DPad() != this->CurrentState.get_DPad() || (this->CurrentState.get_Triggers().get_Left() > 0.01f || this->CurrentState.get_Triggers().get_Right() > 0.01f) || (this->CurrentState.get_ThumbSticks().get_Left().Length() > 0.01f || this->CurrentState.get_ThumbSticks().get_Right().Length() > 0.01f);
}

void MInput::GamePadData::Update()
{
    this->PreviousState = this->CurrentState;
    this->CurrentState = Microsoft::Xna::Framework::Input::GamePad::GetState(this->PlayerIndex);
    if (!this->Attached && this->CurrentState.get_IsConnected())
    {
        MInput::IsControllerFocused = true;
    }
    this->Attached = this->CurrentState.get_IsConnected();
    if (this->rumbleTime > 0.f)
    {
        this->rumbleTime -= Engine::get_DeltaTime();
        if (this->rumbleTime <= 0.f)
        {
            Microsoft::Xna::Framework::Input::GamePad::SetVibration(this->PlayerIndex, 0.f, 0.f);
        }
    }
}

void MInput::GamePadData::UpdateNull()
{
    this->PreviousState = this->CurrentState;
    this->CurrentState = System::Default<Microsoft::Xna::Framework::Input::GamePadState>();
    this->Attached = Microsoft::Xna::Framework::Input::GamePad::GetState(this->PlayerIndex).get_IsConnected();
    if (this->rumbleTime > 0.f)
    {
        this->rumbleTime -= Engine::get_DeltaTime();
    }
    Microsoft::Xna::Framework::Input::GamePad::SetVibration(this->PlayerIndex, 0.f, 0.f);
}

void MInput::GamePadData::Rumble(float strength, float time)
{
    if (this->rumbleTime <= 0.f || strength > this->rumbleStrength || (strength == this->rumbleStrength && time > this->rumbleTime))
    {
        Microsoft::Xna::Framework::Input::GamePad::SetVibration(this->PlayerIndex, strength, strength);
        this->rumbleStrength = strength;
        this->rumbleTime = time;
    }
}

void MInput::GamePadData::StopRumble()
{
    Microsoft::Xna::Framework::Input::GamePad::SetVibration(this->PlayerIndex, 0.f, 0.f);
    this->rumbleTime = 0.f;
}

bool MInput::GamePadData::Check(Microsoft::Xna::Framework::Input::Buttons button)
{
    return !MInput::Disabled && this->CurrentState.IsButtonDown(button);
}

bool MInput::GamePadData::Pressed(Microsoft::Xna::Framework::Input::Buttons button)
{
    return !MInput::Disabled && this->CurrentState.IsButtonDown(button) && this->PreviousState.IsButtonUp(button);
}

bool MInput::GamePadData::Released(Microsoft::Xna::Framework::Input::Buttons button)
{
    return !MInput::Disabled && this->CurrentState.IsButtonUp(button) && this->PreviousState.IsButtonDown(button);
}

bool MInput::GamePadData::Check(Microsoft::Xna::Framework::Input::Buttons buttonA, Microsoft::Xna::Framework::Input::Buttons buttonB)
{
    return this->Check(buttonA) || this->Check(buttonB);
}

bool MInput::GamePadData::Pressed(Microsoft::Xna::Framework::Input::Buttons buttonA, Microsoft::Xna::Framework::Input::Buttons buttonB)
{
    return this->Pressed(buttonA) || this->Pressed(buttonB);
}

bool MInput::GamePadData::Released(Microsoft::Xna::Framework::Input::Buttons buttonA, Microsoft::Xna::Framework::Input::Buttons buttonB)
{
    return this->Released(buttonA) || this->Released(buttonB);
}

bool MInput::GamePadData::Check(Microsoft::Xna::Framework::Input::Buttons buttonA, Microsoft::Xna::Framework::Input::Buttons buttonB, Microsoft::Xna::Framework::Input::Buttons buttonC)
{
    return this->Check(buttonA) || this->Check(buttonB) || this->Check(buttonC);
}

bool MInput::GamePadData::Pressed(Microsoft::Xna::Framework::Input::Buttons buttonA, Microsoft::Xna::Framework::Input::Buttons buttonB, Microsoft::Xna::Framework::Input::Buttons buttonC)
{
    return this->Pressed(buttonA) || this->Pressed(buttonB) || this->Check(buttonC);
}

bool MInput::GamePadData::Released(Microsoft::Xna::Framework::Input::Buttons buttonA, Microsoft::Xna::Framework::Input::Buttons buttonB, Microsoft::Xna::Framework::Input::Buttons buttonC)
{
    return this->Released(buttonA) || this->Released(buttonB) || this->Check(buttonC);
}

Microsoft::Xna::Framework::Vector2 MInput::GamePadData::GetLeftStick()
{
    Microsoft::Xna::Framework::Vector2 left = this->CurrentState.get_ThumbSticks().get_Left();
    left.Y = -left.Y;
    return left;
}

Microsoft::Xna::Framework::Vector2 MInput::GamePadData::GetLeftStick(float deadzone)
{
    Microsoft::Xna::Framework::Vector2 vector = this->CurrentState.get_ThumbSticks().get_Left();
    if (vector.LengthSquared() < deadzone * deadzone)
    {
        vector = Microsoft::Xna::Framework::Vector2::get_Zero();
    }
    else
    {
        vector.Y = -vector.Y;
    }
    return vector;
}

Microsoft::Xna::Framework::Vector2 MInput::GamePadData::GetRightStick()
{
    Microsoft::Xna::Framework::Vector2 right = this->CurrentState.get_ThumbSticks().get_Right();
    right.Y = -right.Y;
    return right;
}

Microsoft::Xna::Framework::Vector2 MInput::GamePadData::GetRightStick(float deadzone)
{
    Microsoft::Xna::Framework::Vector2 vector = this->CurrentState.get_ThumbSticks().get_Right();
    if (vector.LengthSquared() < deadzone * deadzone)
    {
        vector = Microsoft::Xna::Framework::Vector2::get_Zero();
    }
    else
    {
        vector.Y = -vector.Y;
    }
    return vector;
}

bool MInput::GamePadData::LeftStickLeftCheck(float deadzone)
{
    return this->CurrentState.get_ThumbSticks().get_Left().X <= -deadzone;
}

bool MInput::GamePadData::LeftStickLeftPressed(float deadzone)
{
    return this->CurrentState.get_ThumbSticks().get_Left().X <= -deadzone && this->PreviousState.get_ThumbSticks().get_Left().X > -deadzone;
}

bool MInput::GamePadData::LeftStickLeftReleased(float deadzone)
{
    return this->CurrentState.get_ThumbSticks().get_Left().X > -deadzone && this->PreviousState.get_ThumbSticks().get_Left().X <= -deadzone;
}

bool MInput::GamePadData::LeftStickRightCheck(float deadzone)
{
    return this->CurrentState.get_ThumbSticks().get_Left().X >= deadzone;
}

bool MInput::GamePadData::LeftStickRightPressed(float deadzone)
{
    return this->CurrentState.get_ThumbSticks().get_Left().X >= deadzone && this->PreviousState.get_ThumbSticks().get_Left().X < deadzone;
}

bool MInput::GamePadData::LeftStickRightReleased(float deadzone)
{
    return this->CurrentState.get_ThumbSticks().get_Left().X < deadzone && this->PreviousState.get_ThumbSticks().get_Left().X >= deadzone;
}

bool MInput::GamePadData::LeftStickDownCheck(float deadzone)
{
    return this->CurrentState.get_ThumbSticks().get_Left().Y <= -deadzone;
}

bool MInput::GamePadData::LeftStickDownPressed(float deadzone)
{
    return this->CurrentState.get_ThumbSticks().get_Left().Y <= -deadzone && this->PreviousState.get_ThumbSticks().get_Left().Y > -deadzone;
}

bool MInput::GamePadData::LeftStickDownReleased(float deadzone)
{
    return this->CurrentState.get_ThumbSticks().get_Left().Y > -deadzone && this->PreviousState.get_ThumbSticks().get_Left().Y <= -deadzone;
}

bool MInput::GamePadData::LeftStickUpCheck(float deadzone)
{
    return this->CurrentState.get_ThumbSticks().get_Left().Y >= deadzone;
}

bool MInput::GamePadData::LeftStickUpPressed(float deadzone)
{
    return this->CurrentState.get_ThumbSticks().get_Left().Y >= deadzone && this->PreviousState.get_ThumbSticks().get_Left().Y < deadzone;
}

bool MInput::GamePadData::LeftStickUpReleased(float deadzone)
{
    return this->CurrentState.get_ThumbSticks().get_Left().Y < deadzone && this->PreviousState.get_ThumbSticks().get_Left().Y >= deadzone;
}

float MInput::GamePadData::LeftStickHorizontal(float deadzone)
{
    float x = this->CurrentState.get_ThumbSticks().get_Left().X;
    if (System::Math::Abs(x) < deadzone)
    {
        return 0.f;
    }
    return x;
}

float MInput::GamePadData::LeftStickVertical(float deadzone)
{
    float y = this->CurrentState.get_ThumbSticks().get_Left().Y;
    if (System::Math::Abs(y) < deadzone)
    {
        return 0.f;
    }
    return -y;
}

bool MInput::GamePadData::RightStickLeftCheck(float deadzone)
{
    return this->CurrentState.get_ThumbSticks().get_Right().X <= -deadzone;
}

bool MInput::GamePadData::RightStickLeftPressed(float deadzone)
{
    return this->CurrentState.get_ThumbSticks().get_Right().X <= -deadzone && this->PreviousState.get_ThumbSticks().get_Right().X > -deadzone;
}

bool MInput::GamePadData::RightStickLeftReleased(float deadzone)
{
    return this->CurrentState.get_ThumbSticks().get_Right().X > -deadzone && this->PreviousState.get_ThumbSticks().get_Right().X <= -deadzone;
}

bool MInput::GamePadData::RightStickRightCheck(float deadzone)
{
    return this->CurrentState.get_ThumbSticks().get_Right().X >= deadzone;
}

bool MInput::GamePadData::RightStickRightPressed(float deadzone)
{
    return this->CurrentState.get_ThumbSticks().get_Right().X >= deadzone && this->PreviousState.get_ThumbSticks().get_Right().X < deadzone;
}

bool MInput::GamePadData::RightStickRightReleased(float deadzone)
{
    return this->CurrentState.get_ThumbSticks().get_Right().X < deadzone && this->PreviousState.get_ThumbSticks().get_Right().X >= deadzone;
}

bool MInput::GamePadData::RightStickDownCheck(float deadzone)
{
    return this->CurrentState.get_ThumbSticks().get_Right().Y <= -deadzone;
}

bool MInput::GamePadData::RightStickDownPressed(float deadzone)
{
    return this->CurrentState.get_ThumbSticks().get_Right().Y <= -deadzone && this->PreviousState.get_ThumbSticks().get_Right().Y > -deadzone;
}

bool MInput::GamePadData::RightStickDownReleased(float deadzone)
{
    return this->CurrentState.get_ThumbSticks().get_Right().Y > -deadzone && this->PreviousState.get_ThumbSticks().get_Right().Y <= -deadzone;
}

bool MInput::GamePadData::RightStickUpCheck(float deadzone)
{
    return this->CurrentState.get_ThumbSticks().get_Right().Y >= deadzone;
}

bool MInput::GamePadData::RightStickUpPressed(float deadzone)
{
    return this->CurrentState.get_ThumbSticks().get_Right().Y >= deadzone && this->PreviousState.get_ThumbSticks().get_Right().Y < deadzone;
}

bool MInput::GamePadData::RightStickUpReleased(float deadzone)
{
    return this->CurrentState.get_ThumbSticks().get_Right().Y < deadzone && this->PreviousState.get_ThumbSticks().get_Right().Y >= deadzone;
}

float MInput::GamePadData::RightStickHorizontal(float deadzone)
{
    float x = this->CurrentState.get_ThumbSticks().get_Right().X;
    if (System::Math::Abs(x) < deadzone)
    {
        return 0.f;
    }
    return x;
}

float MInput::GamePadData::RightStickVertical(float deadzone)
{
    float y = this->CurrentState.get_ThumbSticks().get_Right().Y;
    if (System::Math::Abs(y) < deadzone)
    {
        return 0.f;
    }
    return -y;
}

bool MInput::GamePadData::LeftTriggerCheck(float threshold)
{
    return !MInput::Disabled && this->CurrentState.get_Triggers().get_Left() >= threshold;
}

bool MInput::GamePadData::LeftTriggerPressed(float threshold)
{
    return !MInput::Disabled && this->CurrentState.get_Triggers().get_Left() >= threshold && this->PreviousState.get_Triggers().get_Left() < threshold;
}

bool MInput::GamePadData::LeftTriggerReleased(float threshold)
{
    return !MInput::Disabled && this->CurrentState.get_Triggers().get_Left() < threshold && this->PreviousState.get_Triggers().get_Left() >= threshold;
}

bool MInput::GamePadData::RightTriggerCheck(float threshold)
{
    return !MInput::Disabled && this->CurrentState.get_Triggers().get_Right() >= threshold;
}

bool MInput::GamePadData::RightTriggerPressed(float threshold)
{
    return !MInput::Disabled && this->CurrentState.get_Triggers().get_Right() >= threshold && this->PreviousState.get_Triggers().get_Right() < threshold;
}

bool MInput::GamePadData::RightTriggerReleased(float threshold)
{
    return !MInput::Disabled && this->CurrentState.get_Triggers().get_Right() < threshold && this->PreviousState.get_Triggers().get_Right() >= threshold;
}

float MInput::GamePadData::Axis(Microsoft::Xna::Framework::Input::Buttons button, float threshold)
{
    if (MInput::Disabled)
    {
        return 0.f;
    }
    if (button <= Microsoft::Xna::Framework::Input::Buttons::B)
    {
        if (button <= Microsoft::Xna::Framework::Input::Buttons::Back)
        {
            if (button <= Microsoft::Xna::Framework::Input::Buttons::DPadLeft)
            {
                if (button - Microsoft::Xna::Framework::Input::Buttons::DPadUp > 1 && button != Microsoft::Xna::Framework::Input::Buttons::DPadLeft)
                {
                    goto IL_379;
                }
            }
            else if (button != Microsoft::Xna::Framework::Input::Buttons::DPadRight && button != Microsoft::Xna::Framework::Input::Buttons::Start && button != Microsoft::Xna::Framework::Input::Buttons::Back)
            {
                goto IL_379;
            }
        }
        else if (button <= Microsoft::Xna::Framework::Input::Buttons::LeftShoulder)
        {
            if (button != Microsoft::Xna::Framework::Input::Buttons::LeftStick && button != Microsoft::Xna::Framework::Input::Buttons::RightStick && button != Microsoft::Xna::Framework::Input::Buttons::LeftShoulder)
            {
                goto IL_379;
            }
        }
        else if (button != Microsoft::Xna::Framework::Input::Buttons::RightShoulder && button != Microsoft::Xna::Framework::Input::Buttons::A && button != Microsoft::Xna::Framework::Input::Buttons::B)
        {
            goto IL_379;
        }
    }
    else if (button <= Microsoft::Xna::Framework::Input::Buttons::RightThumbstickUp)
    {
        if (button <= Microsoft::Xna::Framework::Input::Buttons::LeftThumbstickLeft)
        {
            if (button != Microsoft::Xna::Framework::Input::Buttons::X && button != Microsoft::Xna::Framework::Input::Buttons::Y)
            {
                if (button != Microsoft::Xna::Framework::Input::Buttons::LeftThumbstickLeft)
                {
                    goto IL_379;
                }
                if (this->CurrentState.get_ThumbSticks().get_Left().X <= -threshold)
                {
                    return -this->CurrentState.get_ThumbSticks().get_Left().X;
                }
                goto IL_379;
            }
        }
        else if (button != Microsoft::Xna::Framework::Input::Buttons::RightTrigger)
        {
            if (button != Microsoft::Xna::Framework::Input::Buttons::LeftTrigger)
            {
                if (button != Microsoft::Xna::Framework::Input::Buttons::RightThumbstickUp)
                {
                    goto IL_379;
                }
                if (this->CurrentState.get_ThumbSticks().get_Right().Y >= threshold)
                {
                    return this->CurrentState.get_ThumbSticks().get_Right().Y;
                }
                goto IL_379;
            }
            else
            {
                if (this->CurrentState.get_Triggers().get_Left() >= threshold)
                {
                    return this->CurrentState.get_Triggers().get_Left();
                }
                goto IL_379;
            }
        }
        else
        {
            if (this->CurrentState.get_Triggers().get_Right() >= threshold)
            {
                return this->CurrentState.get_Triggers().get_Right();
            }
            goto IL_379;
        }
    }
    else if (button <= Microsoft::Xna::Framework::Input::Buttons::RightThumbstickLeft)
    {
        if (button != Microsoft::Xna::Framework::Input::Buttons::RightThumbstickDown)
        {
            if (button != Microsoft::Xna::Framework::Input::Buttons::RightThumbstickRight)
            {
                if (button != Microsoft::Xna::Framework::Input::Buttons::RightThumbstickLeft)
                {
                    goto IL_379;
                }
                if (this->CurrentState.get_ThumbSticks().get_Right().X <= -threshold)
                {
                    return -this->CurrentState.get_ThumbSticks().get_Right().X;
                }
                goto IL_379;
            }
            else
            {
                if (this->CurrentState.get_ThumbSticks().get_Right().X >= threshold)
                {
                    return this->CurrentState.get_ThumbSticks().get_Right().X;
                }
                goto IL_379;
            }
        }
        else
        {
            if (this->CurrentState.get_ThumbSticks().get_Right().Y <= -threshold)
            {
                return -this->CurrentState.get_ThumbSticks().get_Right().Y;
            }
            goto IL_379;
        }
    }
    else if (button != Microsoft::Xna::Framework::Input::Buttons::LeftThumbstickUp)
    {
        if (button != Microsoft::Xna::Framework::Input::Buttons::LeftThumbstickDown)
        {
            if (button != Microsoft::Xna::Framework::Input::Buttons::LeftThumbstickRight)
            {
                goto IL_379;
            }
            if (this->CurrentState.get_ThumbSticks().get_Left().X >= threshold)
            {
                return this->CurrentState.get_ThumbSticks().get_Left().X;
            }
            goto IL_379;
        }
        else
        {
            if (this->CurrentState.get_ThumbSticks().get_Left().Y <= -threshold)
            {
                return -this->CurrentState.get_ThumbSticks().get_Left().Y;
            }
            goto IL_379;
        }
    }
    else
    {
        if (this->CurrentState.get_ThumbSticks().get_Left().Y >= threshold)
        {
            return this->CurrentState.get_ThumbSticks().get_Left().Y;
        }
        goto IL_379;
    }
    if (this->Check(button))
    {
        return 1.f;
    }
    IL_379:
    return 0.f;
}

bool MInput::GamePadData::Check(Microsoft::Xna::Framework::Input::Buttons button, float threshold)
{
    if (MInput::Disabled)
    {
        return false;
    }
    if (button <= Microsoft::Xna::Framework::Input::Buttons::B)
    {
        if (button <= Microsoft::Xna::Framework::Input::Buttons::Back)
        {
            if (button <= Microsoft::Xna::Framework::Input::Buttons::DPadLeft)
            {
                if (button - Microsoft::Xna::Framework::Input::Buttons::DPadUp > 1 && button != Microsoft::Xna::Framework::Input::Buttons::DPadLeft)
                {
                    return false;
                }
            }
            else if (button != Microsoft::Xna::Framework::Input::Buttons::DPadRight && button != Microsoft::Xna::Framework::Input::Buttons::Start && button != Microsoft::Xna::Framework::Input::Buttons::Back)
            {
                return false;
            }
        }
        else if (button <= Microsoft::Xna::Framework::Input::Buttons::LeftShoulder)
        {
            if (button != Microsoft::Xna::Framework::Input::Buttons::LeftStick && button != Microsoft::Xna::Framework::Input::Buttons::RightStick && button != Microsoft::Xna::Framework::Input::Buttons::LeftShoulder)
            {
                return false;
            }
        }
        else if (button != Microsoft::Xna::Framework::Input::Buttons::RightShoulder && button != Microsoft::Xna::Framework::Input::Buttons::A && button != Microsoft::Xna::Framework::Input::Buttons::B)
        {
            return false;
        }
    }
    else if (button <= Microsoft::Xna::Framework::Input::Buttons::RightThumbstickUp)
    {
        if (button <= Microsoft::Xna::Framework::Input::Buttons::LeftThumbstickLeft)
        {
            if (button != Microsoft::Xna::Framework::Input::Buttons::X && button != Microsoft::Xna::Framework::Input::Buttons::Y)
            {
                if (button != Microsoft::Xna::Framework::Input::Buttons::LeftThumbstickLeft)
                {
                    return false;
                }
                if (this->LeftStickLeftCheck(threshold))
                {
                    return true;
                }
                return false;
            }
        }
        else if (button != Microsoft::Xna::Framework::Input::Buttons::RightTrigger)
        {
            if (button != Microsoft::Xna::Framework::Input::Buttons::LeftTrigger)
            {
                if (button != Microsoft::Xna::Framework::Input::Buttons::RightThumbstickUp)
                {
                    return false;
                }
                if (this->RightStickUpCheck(threshold))
                {
                    return true;
                }
                return false;
            }
            else
            {
                if (this->LeftTriggerCheck(threshold))
                {
                    return true;
                }
                return false;
            }
        }
        else
        {
            if (this->RightTriggerCheck(threshold))
            {
                return true;
            }
            return false;
        }
    }
    else if (button <= Microsoft::Xna::Framework::Input::Buttons::RightThumbstickLeft)
    {
        if (button != Microsoft::Xna::Framework::Input::Buttons::RightThumbstickDown)
        {
            if (button != Microsoft::Xna::Framework::Input::Buttons::RightThumbstickRight)
            {
                if (button != Microsoft::Xna::Framework::Input::Buttons::RightThumbstickLeft)
                {
                    return false;
                }
                if (this->RightStickLeftCheck(threshold))
                {
                    return true;
                }
                return false;
            }
            else
            {
                if (this->RightStickRightCheck(threshold))
                {
                    return true;
                }
                return false;
            }
        }
        else
        {
            if (this->RightStickDownCheck(threshold))
            {
                return true;
            }
            return false;
        }
    }
    else if (button != Microsoft::Xna::Framework::Input::Buttons::LeftThumbstickUp)
    {
        if (button != Microsoft::Xna::Framework::Input::Buttons::LeftThumbstickDown)
        {
            if (button != Microsoft::Xna::Framework::Input::Buttons::LeftThumbstickRight)
            {
                return false;
            }
            if (this->LeftStickRightCheck(threshold))
            {
                return true;
            }
            return false;
        }
        else
        {
            if (this->LeftStickDownCheck(threshold))
            {
                return true;
            }
            return false;
        }
    }
    else
    {
        if (this->LeftStickUpCheck(threshold))
        {
            return true;
        }
        return false;
    }
    if (this->Check(button))
    {
        return true;
    }
    return false;
}

bool MInput::GamePadData::Pressed(Microsoft::Xna::Framework::Input::Buttons button, float threshold)
{
    if (MInput::Disabled)
    {
        return false;
    }
    if (button <= Microsoft::Xna::Framework::Input::Buttons::B)
    {
        if (button <= Microsoft::Xna::Framework::Input::Buttons::Back)
        {
            if (button <= Microsoft::Xna::Framework::Input::Buttons::DPadLeft)
            {
                if (button - Microsoft::Xna::Framework::Input::Buttons::DPadUp > 1 && button != Microsoft::Xna::Framework::Input::Buttons::DPadLeft)
                {
                    return false;
                }
            }
            else if (button != Microsoft::Xna::Framework::Input::Buttons::DPadRight && button != Microsoft::Xna::Framework::Input::Buttons::Start && button != Microsoft::Xna::Framework::Input::Buttons::Back)
            {
                return false;
            }
        }
        else if (button <= Microsoft::Xna::Framework::Input::Buttons::LeftShoulder)
        {
            if (button != Microsoft::Xna::Framework::Input::Buttons::LeftStick && button != Microsoft::Xna::Framework::Input::Buttons::RightStick && button != Microsoft::Xna::Framework::Input::Buttons::LeftShoulder)
            {
                return false;
            }
        }
        else if (button != Microsoft::Xna::Framework::Input::Buttons::RightShoulder && button != Microsoft::Xna::Framework::Input::Buttons::A && button != Microsoft::Xna::Framework::Input::Buttons::B)
        {
            return false;
        }
    }
    else if (button <= Microsoft::Xna::Framework::Input::Buttons::RightThumbstickUp)
    {
        if (button <= Microsoft::Xna::Framework::Input::Buttons::LeftThumbstickLeft)
        {
            if (button != Microsoft::Xna::Framework::Input::Buttons::X && button != Microsoft::Xna::Framework::Input::Buttons::Y)
            {
                if (button != Microsoft::Xna::Framework::Input::Buttons::LeftThumbstickLeft)
                {
                    return false;
                }
                if (this->LeftStickLeftPressed(threshold))
                {
                    return true;
                }
                return false;
            }
        }
        else if (button != Microsoft::Xna::Framework::Input::Buttons::RightTrigger)
        {
            if (button != Microsoft::Xna::Framework::Input::Buttons::LeftTrigger)
            {
                if (button != Microsoft::Xna::Framework::Input::Buttons::RightThumbstickUp)
                {
                    return false;
                }
                if (this->RightStickUpPressed(threshold))
                {
                    return true;
                }
                return false;
            }
            else
            {
                if (this->LeftTriggerPressed(threshold))
                {
                    return true;
                }
                return false;
            }
        }
        else
        {
            if (this->RightTriggerPressed(threshold))
            {
                return true;
            }
            return false;
        }
    }
    else if (button <= Microsoft::Xna::Framework::Input::Buttons::RightThumbstickLeft)
    {
        if (button != Microsoft::Xna::Framework::Input::Buttons::RightThumbstickDown)
        {
            if (button != Microsoft::Xna::Framework::Input::Buttons::RightThumbstickRight)
            {
                if (button != Microsoft::Xna::Framework::Input::Buttons::RightThumbstickLeft)
                {
                    return false;
                }
                if (this->RightStickLeftPressed(threshold))
                {
                    return true;
                }
                return false;
            }
            else
            {
                if (this->RightStickRightPressed(threshold))
                {
                    return true;
                }
                return false;
            }
        }
        else
        {
            if (this->RightStickDownPressed(threshold))
            {
                return true;
            }
            return false;
        }
    }
    else if (button != Microsoft::Xna::Framework::Input::Buttons::LeftThumbstickUp)
    {
        if (button != Microsoft::Xna::Framework::Input::Buttons::LeftThumbstickDown)
        {
            if (button != Microsoft::Xna::Framework::Input::Buttons::LeftThumbstickRight)
            {
                return false;
            }
            if (this->LeftStickRightPressed(threshold))
            {
                return true;
            }
            return false;
        }
        else
        {
            if (this->LeftStickDownPressed(threshold))
            {
                return true;
            }
            return false;
        }
    }
    else
    {
        if (this->LeftStickUpPressed(threshold))
        {
            return true;
        }
        return false;
    }
    if (this->Pressed(button))
    {
        return true;
    }
    return false;
}

bool MInput::GamePadData::Released(Microsoft::Xna::Framework::Input::Buttons button, float threshold)
{
    if (MInput::Disabled)
    {
        return false;
    }
    if (button <= Microsoft::Xna::Framework::Input::Buttons::B)
    {
        if (button <= Microsoft::Xna::Framework::Input::Buttons::Back)
        {
            if (button <= Microsoft::Xna::Framework::Input::Buttons::DPadLeft)
            {
                if (button - Microsoft::Xna::Framework::Input::Buttons::DPadUp > 1 && button != Microsoft::Xna::Framework::Input::Buttons::DPadLeft)
                {
                    return false;
                }
            }
            else if (button != Microsoft::Xna::Framework::Input::Buttons::DPadRight && button != Microsoft::Xna::Framework::Input::Buttons::Start && button != Microsoft::Xna::Framework::Input::Buttons::Back)
            {
                return false;
            }
        }
        else if (button <= Microsoft::Xna::Framework::Input::Buttons::LeftShoulder)
        {
            if (button != Microsoft::Xna::Framework::Input::Buttons::LeftStick && button != Microsoft::Xna::Framework::Input::Buttons::RightStick && button != Microsoft::Xna::Framework::Input::Buttons::LeftShoulder)
            {
                return false;
            }
        }
        else if (button != Microsoft::Xna::Framework::Input::Buttons::RightShoulder && button != Microsoft::Xna::Framework::Input::Buttons::A && button != Microsoft::Xna::Framework::Input::Buttons::B)
        {
            return false;
        }
    }
    else if (button <= Microsoft::Xna::Framework::Input::Buttons::RightThumbstickUp)
    {
        if (button <= Microsoft::Xna::Framework::Input::Buttons::LeftThumbstickLeft)
        {
            if (button != Microsoft::Xna::Framework::Input::Buttons::X && button != Microsoft::Xna::Framework::Input::Buttons::Y)
            {
                if (button != Microsoft::Xna::Framework::Input::Buttons::LeftThumbstickLeft)
                {
                    return false;
                }
                if (this->LeftStickLeftReleased(threshold))
                {
                    return true;
                }
                return false;
            }
        }
        else if (button != Microsoft::Xna::Framework::Input::Buttons::RightTrigger)
        {
            if (button != Microsoft::Xna::Framework::Input::Buttons::LeftTrigger)
            {
                if (button != Microsoft::Xna::Framework::Input::Buttons::RightThumbstickUp)
                {
                    return false;
                }
                if (this->RightStickUpReleased(threshold))
                {
                    return true;
                }
                return false;
            }
            else
            {
                if (this->LeftTriggerReleased(threshold))
                {
                    return true;
                }
                return false;
            }
        }
        else
        {
            if (this->RightTriggerReleased(threshold))
            {
                return true;
            }
            return false;
        }
    }
    else if (button <= Microsoft::Xna::Framework::Input::Buttons::RightThumbstickLeft)
    {
        if (button != Microsoft::Xna::Framework::Input::Buttons::RightThumbstickDown)
        {
            if (button != Microsoft::Xna::Framework::Input::Buttons::RightThumbstickRight)
            {
                if (button != Microsoft::Xna::Framework::Input::Buttons::RightThumbstickLeft)
                {
                    return false;
                }
                if (this->RightStickLeftReleased(threshold))
                {
                    return true;
                }
                return false;
            }
            else
            {
                if (this->RightStickRightReleased(threshold))
                {
                    return true;
                }
                return false;
            }
        }
        else
        {
            if (this->RightStickDownReleased(threshold))
            {
                return true;
            }
            return false;
        }
    }
    else if (button != Microsoft::Xna::Framework::Input::Buttons::LeftThumbstickUp)
    {
        if (button != Microsoft::Xna::Framework::Input::Buttons::LeftThumbstickDown)
        {
            if (button != Microsoft::Xna::Framework::Input::Buttons::LeftThumbstickRight)
            {
                return false;
            }
            if (this->LeftStickRightReleased(threshold))
            {
                return true;
            }
            return false;
        }
        else
        {
            if (this->LeftStickDownReleased(threshold))
            {
                return true;
            }
            return false;
        }
    }
    else
    {
        if (this->LeftStickUpReleased(threshold))
        {
            return true;
        }
        return false;
    }
    if (this->Released(button))
    {
        return true;
    }
    return false;
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void MInput::GamePadData::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Monocle::MInput::GamePadData::PlayerIndex", this->PlayerIndex);
    result.Add("Monocle::MInput::GamePadData::PreviousState", this->PreviousState);
    result.Add("Monocle::MInput::GamePadData::CurrentState", this->CurrentState);
}
#endif


System::SharedPtr<MInput::KeyboardData> MInput::pr_Keyboard;
System::SharedPtr<MInput::MouseData> MInput::pr_Mouse;
System::ArrayPtr<System::SharedPtr<MInput::GamePadData>> MInput::pr_GamePads;
System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<VirtualInput>>> MInput::VirtualInputs;
bool MInput::Active = true;
bool MInput::Disabled = false;
bool MInput::ControllerHasFocus = false;
bool MInput::IsControllerFocused = false;

System::SharedPtr<MInput::KeyboardData> MInput::get_Keyboard()
{
    return pr_Keyboard;
}

void MInput::set_Keyboard(System::SharedPtr<MInput::KeyboardData> value)
{
    pr_Keyboard = value;
}

System::SharedPtr<MInput::MouseData> MInput::get_Mouse()
{
    return pr_Mouse;
}

void MInput::set_Mouse(System::SharedPtr<MInput::MouseData> value)
{
    pr_Mouse = value;
}

System::ArrayPtr<System::SharedPtr<MInput::GamePadData>> MInput::get_GamePads()
{
    return pr_GamePads;
}

void MInput::set_GamePads(System::ArrayPtr<System::SharedPtr<MInput::GamePadData>> value)
{
    pr_GamePads = value;
}

void MInput::Initialize()
{
    MInput::set_Keyboard(MInput::KeyboardData::MakeObject());
    MInput::set_Mouse(MInput::MouseData::MakeObject());
    MInput::set_GamePads(System::MakeArray<System::SharedPtr<Monocle::MInput::GamePadData>>(4));
    for (int32_t i = 0; i < 4; i++)
    {
        MInput::get_GamePads()[i] = MInput::GamePadData::MakeObject(i);
    }
    MInput::VirtualInputs = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<VirtualInput>>>();
}

void MInput::Shutdown()
{
    System::ArrayPtr<System::SharedPtr<MInput::GamePadData>> gamePads = MInput::get_GamePads();
    for (int32_t i = 0; i < gamePads->get_Length(); i++)
    {
        gamePads[i]->StopRumble();
    }
}

void MInput::Update()
{
    if (Engine::get_Instance()->get_IsActive() && MInput::Active)
    {
        if (Engine::get_Commands()->Open)
        {
            MInput::get_Keyboard()->UpdateNull();
            MInput::get_Mouse()->UpdateNull();
        }
        else
        {
            MInput::get_Keyboard()->Update();
            MInput::get_Mouse()->Update();
        }
        bool flag = false;
        bool flag2 = false;
        for (int32_t i = 0; i < 4; i++)
        {
            MInput::get_GamePads()[i]->Update();
            if (MInput::get_GamePads()[i]->HasAnyInput())
            {
                MInput::ControllerHasFocus = true;
                flag = true;
            }
            if (MInput::get_GamePads()[i]->Attached)
            {
                flag2 = true;
            }
        }
        if (!flag2 || (!flag && MInput::get_Keyboard()->HasAnyInput()))
        {
            MInput::ControllerHasFocus = false;
        }
    }
    else
    {
        MInput::get_Keyboard()->UpdateNull();
        MInput::get_Mouse()->UpdateNull();
        for (int32_t j = 0; j < 4; j++)
        {
            MInput::get_GamePads()[j]->UpdateNull();
        }
    }
    MInput::UpdateVirtualInputs();
}

void MInput::UpdateNull()
{
    MInput::get_Keyboard()->UpdateNull();
    MInput::get_Mouse()->UpdateNull();
    for (int32_t i = 0; i < 4; i++)
    {
        MInput::get_GamePads()[i]->UpdateNull();
    }
    MInput::UpdateVirtualInputs();
}

void MInput::UpdateVirtualInputs()
{
    auto virtualInput_enumerator = (MInput::VirtualInputs)->GetEnumerator();
    while (virtualInput_enumerator->MoveNext())
    {
        auto&& virtualInput = virtualInput_enumerator->get_Current();
        
        virtualInput->Update();
    }
}

void MInput::RumbleFirst(float strength, float time)
{
    MInput::get_GamePads()[0]->Rumble(strength, time);
}

int32_t MInput::Axis(bool negative, bool positive, int32_t bothValue)
{
    if (negative)
    {
        if (positive)
        {
            return bothValue;
        }
        return -1;
    }
    else
    {
        if (positive)
        {
            return 1;
        }
        return 0;
    }
}

int32_t MInput::Axis(float axisValue, float deadzone)
{
    if (System::Math::Abs(axisValue) >= deadzone)
    {
        return System::Math::Sign(axisValue);
    }
    return 0;
}

int32_t MInput::Axis(bool negative, bool positive, int32_t bothValue, float axisValue, float deadzone)
{
    int32_t num = MInput::Axis(axisValue, deadzone);
    if (num == 0)
    {
        num = MInput::Axis(negative, positive, bothValue);
    }
    return num;
}

} // namespace Monocle
