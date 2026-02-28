#include "Input.h"

#include <system/object_ext.h>
#include <system/math.h>
#include <system/details/dispose_guard.h>
#include <system/convert.h>
#include <system/collections/list.h>
#include <system/collections/dictionary.h>

#include "Settings.h"
#include "SaveData.h"
#include "RumbleAmount.h"
#include "Monocle/VirtualJoystick.h"
#include "Monocle/VirtualIntegerAxis.h"
#include "Monocle/VirtualInput.h"
#include "Monocle/VirtualButton.h"
#include "Monocle/MTexture.h"
#include "Monocle/MInput.h"
#include "Monocle/Calc.h"
#include "Monocle/Binding.h"
#include "Monocle/Atlas.h"
#include "GrabModes.h"
#include "GFX.h"
#include "CrouchDashModes.h"
#include "Assists.h"


using namespace Monocle;
namespace Celeste {

int32_t Input::gamepad = 0;
int32_t Input::MaxBindings = 8;
System::SharedPtr<Monocle::VirtualButton> Input::ESC;
System::SharedPtr<Monocle::VirtualButton> Input::Pause;
System::SharedPtr<Monocle::VirtualButton> Input::MenuLeft;
System::SharedPtr<Monocle::VirtualButton> Input::MenuRight;
System::SharedPtr<Monocle::VirtualButton> Input::MenuUp;
System::SharedPtr<Monocle::VirtualButton> Input::MenuDown;
System::SharedPtr<Monocle::VirtualButton> Input::MenuConfirm;
System::SharedPtr<Monocle::VirtualButton> Input::MenuCancel;
System::SharedPtr<Monocle::VirtualButton> Input::MenuJournal;
System::SharedPtr<Monocle::VirtualButton> Input::QuickRestart;
System::SharedPtr<Monocle::VirtualIntegerAxis> Input::MoveX;
System::SharedPtr<Monocle::VirtualIntegerAxis> Input::MoveY;
System::SharedPtr<Monocle::VirtualIntegerAxis> Input::GliderMoveY;
System::SharedPtr<Monocle::VirtualJoystick> Input::Aim;
System::SharedPtr<Monocle::VirtualJoystick> Input::Feather;
System::SharedPtr<Monocle::VirtualJoystick> Input::MountainAim;
System::SharedPtr<Monocle::VirtualButton> Input::Jump;
System::SharedPtr<Monocle::VirtualButton> Input::Dash;
System::SharedPtr<Monocle::VirtualButton> Input::Grab;
System::SharedPtr<Monocle::VirtualButton> Input::Talk;
System::SharedPtr<Monocle::VirtualButton> Input::CrouchDash;
bool Input::grabToggle = false;
Microsoft::Xna::Framework::Vector2 Input::LastAim;
System::String Input::OverrideInputPrefix;
System::SharedPtr<System::Collections::Generic::Dictionary<Microsoft::Xna::Framework::Input::Keys, System::String>> Input::keyNameLookup = System::MakeObject<System::Collections::Generic::Dictionary<Microsoft::Xna::Framework::Input::Keys, System::String>>();
System::SharedPtr<System::Collections::Generic::Dictionary<Microsoft::Xna::Framework::Input::Buttons, System::String>> Input::buttonNameLookup = System::MakeObject<System::Collections::Generic::Dictionary<Microsoft::Xna::Framework::Input::Buttons, System::String>>();
System::SharedPtr<System::Collections::Generic::Dictionary<System::String, System::SharedPtr<System::Collections::Generic::Dictionary<System::String, System::String>>>> Input::guiPathLookup = System::MakeObject<System::Collections::Generic::Dictionary<System::String, System::SharedPtr<System::Collections::Generic::Dictionary<System::String, System::String>>>>();
System::ArrayPtr<float> Input::rumbleStrengths;
System::ArrayPtr<float> Input::rumbleLengths;

Input::__StaticConstructor__ Input::s_constructor__;

int32_t Input::get_Gamepad()
{
    return Input::gamepad;
}

void Input::set_Gamepad(int32_t value)
{
    int32_t num = Calc::Clamp(value, 0, MInput::get_GamePads()->get_Length() - 1);
    if (Input::gamepad != num)
    {
        Input::gamepad = num;
        Input::Initialize();
    }
}

bool Input::get_GrabCheck()
{
    switch (Settings::Instance->GrabMode)
    {
        default: 
            return Input::Grab->get_Check();
        
        case Celeste::GrabModes::Invert:
            return !Input::Grab->get_Check();
        
        case Celeste::GrabModes::Toggle:
            return Input::grabToggle;
        
    }
}

bool Input::get_DashPressed()
{
    CrouchDashModes crouchDashMode = Settings::Instance->CrouchDashMode;
    if (crouchDashMode == Celeste::CrouchDashModes::Press || crouchDashMode != Celeste::CrouchDashModes::Hold)
    {
        return Input::Dash->get_Pressed();
    }
    return Input::Dash->get_Pressed() && !Input::CrouchDash->get_Check();
}

bool Input::get_CrouchDashPressed()
{
    CrouchDashModes crouchDashMode = Settings::Instance->CrouchDashMode;
    if (crouchDashMode == Celeste::CrouchDashModes::Press || crouchDashMode != Celeste::CrouchDashModes::Hold)
    {
        return Input::CrouchDash->get_Pressed();
    }
    return Input::Dash->get_Pressed() && Input::CrouchDash->get_Check();
}

void Input::Initialize()
{
    bool flag = false;
    if (Input::MoveX != nullptr)
    {
        flag = Input::MoveX->Inverted;
    }
    Input::Deregister();
    Input::MoveX = System::MakeObject<VirtualIntegerAxis>(Settings::Instance->Left, Settings::Instance->LeftMoveOnly, Settings::Instance->Right, Settings::Instance->RightMoveOnly, Input::get_Gamepad(), 0.3f, Monocle::VirtualInput::OverlapBehaviors::TakeNewer);
    Input::MoveX->Inverted = flag;
    Input::MoveY = System::MakeObject<VirtualIntegerAxis>(Settings::Instance->Up, Settings::Instance->UpMoveOnly, Settings::Instance->Down, Settings::Instance->DownMoveOnly, Input::get_Gamepad(), 0.7f, Monocle::VirtualInput::OverlapBehaviors::TakeNewer);
    Input::GliderMoveY = System::MakeObject<VirtualIntegerAxis>(Settings::Instance->Up, Settings::Instance->UpMoveOnly, Settings::Instance->Down, Settings::Instance->DownMoveOnly, Input::get_Gamepad(), 0.3f, Monocle::VirtualInput::OverlapBehaviors::TakeNewer);
    Input::Aim = System::MakeObject<VirtualJoystick>(Settings::Instance->Up, Settings::Instance->UpDashOnly, Settings::Instance->Down, Settings::Instance->DownDashOnly, Settings::Instance->Left, Settings::Instance->LeftDashOnly, Settings::Instance->Right, Settings::Instance->RightDashOnly, Input::get_Gamepad(), 0.25f, Monocle::VirtualInput::OverlapBehaviors::TakeNewer);
    Input::Aim->InvertedX = flag;
    Input::Feather = System::MakeObject<VirtualJoystick>(Settings::Instance->Up, Settings::Instance->UpMoveOnly, Settings::Instance->Down, Settings::Instance->DownMoveOnly, Settings::Instance->Left, Settings::Instance->LeftMoveOnly, Settings::Instance->Right, Settings::Instance->RightMoveOnly, Input::get_Gamepad(), 0.25f, Monocle::VirtualInput::OverlapBehaviors::TakeNewer);
    Input::Feather->InvertedX = flag;
    Input::Jump = System::MakeObject<VirtualButton>(Settings::Instance->Jump, Input::get_Gamepad(), 0.08f, 0.2f);
    Input::Dash = System::MakeObject<VirtualButton>(Settings::Instance->Dash, Input::get_Gamepad(), 0.08f, 0.2f);
    Input::Talk = System::MakeObject<VirtualButton>(Settings::Instance->Talk, Input::get_Gamepad(), 0.08f, 0.2f);
    Input::Grab = System::MakeObject<VirtualButton>(Settings::Instance->Grab, Input::get_Gamepad(), 0.f, 0.2f);
    Input::CrouchDash = System::MakeObject<VirtualButton>(Settings::Instance->DemoDash, Input::get_Gamepad(), 0.08f, 0.2f);
    System::SharedPtr<Binding> binding = System::MakeObject<Binding>();
    binding->Add(System::MakeArray<Microsoft::Xna::Framework::Input::Keys>({Microsoft::Xna::Framework::Input::Keys::A}));
    binding->Add(System::MakeArray<Microsoft::Xna::Framework::Input::Buttons>({Microsoft::Xna::Framework::Input::Buttons::RightThumbstickLeft}));
    System::SharedPtr<Binding> binding2 = System::MakeObject<Binding>();
    binding2->Add(System::MakeArray<Microsoft::Xna::Framework::Input::Keys>({Microsoft::Xna::Framework::Input::Keys::D}));
    binding2->Add(System::MakeArray<Microsoft::Xna::Framework::Input::Buttons>({Microsoft::Xna::Framework::Input::Buttons::RightThumbstickRight}));
    System::SharedPtr<Binding> binding3 = System::MakeObject<Binding>();
    binding3->Add(System::MakeArray<Microsoft::Xna::Framework::Input::Keys>({Microsoft::Xna::Framework::Input::Keys::W}));
    binding3->Add(System::MakeArray<Microsoft::Xna::Framework::Input::Buttons>({Microsoft::Xna::Framework::Input::Buttons::RightThumbstickUp}));
    System::SharedPtr<Binding> binding4 = System::MakeObject<Binding>();
    binding4->Add(System::MakeArray<Microsoft::Xna::Framework::Input::Keys>({Microsoft::Xna::Framework::Input::Keys::S}));
    binding4->Add(System::MakeArray<Microsoft::Xna::Framework::Input::Buttons>({Microsoft::Xna::Framework::Input::Buttons::RightThumbstickDown}));
    Input::MountainAim = System::MakeObject<VirtualJoystick>(binding3, binding4, binding, binding2, Input::get_Gamepad(), 0.1f, Monocle::VirtualInput::OverlapBehaviors::TakeNewer);
    System::SharedPtr<Binding> binding5 = System::MakeObject<Binding>();
    binding5->Add(System::MakeArray<Microsoft::Xna::Framework::Input::Keys>({Microsoft::Xna::Framework::Input::Keys::Escape}));
    Input::ESC = System::MakeObject<VirtualButton>(binding5, Input::get_Gamepad(), 0.1f, 0.2f);
    Input::Pause = System::MakeObject<VirtualButton>(Settings::Instance->Pause, Input::get_Gamepad(), 0.1f, 0.2f);
    Input::QuickRestart = System::MakeObject<VirtualButton>(Settings::Instance->QuickRestart, Input::get_Gamepad(), 0.1f, 0.2f);
    Input::MenuLeft = System::MakeObject<VirtualButton>(Settings::Instance->MenuLeft, Input::get_Gamepad(), 0.f, 0.4f);
    Input::MenuLeft->SetRepeat(0.4f, 0.1f);
    Input::MenuRight = System::MakeObject<VirtualButton>(Settings::Instance->MenuRight, Input::get_Gamepad(), 0.f, 0.4f);
    Input::MenuRight->SetRepeat(0.4f, 0.1f);
    Input::MenuUp = System::MakeObject<VirtualButton>(Settings::Instance->MenuUp, Input::get_Gamepad(), 0.f, 0.4f);
    Input::MenuUp->SetRepeat(0.4f, 0.1f);
    Input::MenuDown = System::MakeObject<VirtualButton>(Settings::Instance->MenuDown, Input::get_Gamepad(), 0.f, 0.4f);
    Input::MenuDown->SetRepeat(0.4f, 0.1f);
    Input::MenuJournal = System::MakeObject<VirtualButton>(Settings::Instance->Journal, Input::get_Gamepad(), 0.f, 0.2f);
    Input::MenuConfirm = System::MakeObject<VirtualButton>(Settings::Instance->Confirm, Input::get_Gamepad(), 0.f, 0.2f);
    Input::MenuCancel = System::MakeObject<VirtualButton>(Settings::Instance->Cancel, Input::get_Gamepad(), 0.f, 0.2f);
}

void Input::Deregister()
{
    if (Input::ESC != nullptr)
    {
        Input::ESC->Deregister();
    }
    if (Input::Pause != nullptr)
    {
        Input::Pause->Deregister();
    }
    if (Input::MenuLeft != nullptr)
    {
        Input::MenuLeft->Deregister();
    }
    if (Input::MenuRight != nullptr)
    {
        Input::MenuRight->Deregister();
    }
    if (Input::MenuUp != nullptr)
    {
        Input::MenuUp->Deregister();
    }
    if (Input::MenuDown != nullptr)
    {
        Input::MenuDown->Deregister();
    }
    if (Input::MenuConfirm != nullptr)
    {
        Input::MenuConfirm->Deregister();
    }
    if (Input::MenuCancel != nullptr)
    {
        Input::MenuCancel->Deregister();
    }
    if (Input::MenuJournal != nullptr)
    {
        Input::MenuJournal->Deregister();
    }
    if (Input::QuickRestart != nullptr)
    {
        Input::QuickRestart->Deregister();
    }
    if (Input::MoveX != nullptr)
    {
        Input::MoveX->Deregister();
    }
    if (Input::MoveY != nullptr)
    {
        Input::MoveY->Deregister();
    }
    if (Input::GliderMoveY != nullptr)
    {
        Input::GliderMoveY->Deregister();
    }
    if (Input::Aim != nullptr)
    {
        Input::Aim->Deregister();
    }
    if (Input::MountainAim != nullptr)
    {
        Input::MountainAim->Deregister();
    }
    if (Input::Jump != nullptr)
    {
        Input::Jump->Deregister();
    }
    if (Input::Dash != nullptr)
    {
        Input::Dash->Deregister();
    }
    if (Input::Grab != nullptr)
    {
        Input::Grab->Deregister();
    }
    if (Input::Talk != nullptr)
    {
        Input::Talk->Deregister();
    }
    if (Input::CrouchDash != nullptr)
    {
        Input::CrouchDash->Deregister();
    }
}

bool Input::AnyGamepadConfirmPressed(int32_t& gamepadIndex)
{
    bool result = false;
    gamepadIndex = -1;
    int32_t gamepadIndex2 = Input::MenuConfirm->GamepadIndex;
    for (int32_t i = 0; i < MInput::get_GamePads()->get_Length(); i++)
    {
        Input::MenuConfirm->GamepadIndex = i;
        if (Input::MenuConfirm->get_Pressed())
        {
            result = true;
            gamepadIndex = i;
            break;
        }
    }
    Input::MenuConfirm->GamepadIndex = gamepadIndex2;
    return result;
}

void Input::Rumble(RumbleStrength strength, RumbleLength length)
{
    float num = 1.f;
    if (Settings::Instance->Rumble == Celeste::RumbleAmount::Half)
    {
        num = 0.5f;
    }
    if (Settings::Instance->Rumble != Celeste::RumbleAmount::Off && MInput::get_GamePads()->get_Length() != 0 && !MInput::Disabled)
    {
        MInput::get_GamePads()[Input::get_Gamepad()]->Rumble(Input::rumbleStrengths[(int32_t)strength] * num, Input::rumbleLengths[(int32_t)length]);
    }
}

void Input::RumbleSpecific(float strength, float time)
{
    float num = 1.f;
    if (Settings::Instance->Rumble == Celeste::RumbleAmount::Half)
    {
        num = 0.5f;
    }
    if (Settings::Instance->Rumble != Celeste::RumbleAmount::Off && MInput::get_GamePads()->get_Length() != 0 && !MInput::Disabled)
    {
        MInput::get_GamePads()[Input::get_Gamepad()]->Rumble(strength * num, time);
    }
}

void Input::UpdateGrab()
{
    if (Settings::Instance->GrabMode == Celeste::GrabModes::Toggle && Input::Grab->get_Pressed())
    {
        Input::grabToggle = !Input::grabToggle;
    }
}

void Input::ResetGrab()
{
    Input::grabToggle = false;
}

Microsoft::Xna::Framework::Vector2 Input::GetAimVector(Facings defaultFacing /* = Celeste::Facings::Right*/)
{
    Microsoft::Xna::Framework::Vector2 value = Input::Aim->get_Value();
    if (value == Microsoft::Xna::Framework::Vector2::get_Zero())
    {
        if (SaveData::Instance != nullptr && SaveData::Instance->Assists.DashAssist)
        {
            return Input::LastAim;
        }
        Input::LastAim = Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)defaultFacing;
    }
    else if (SaveData::Instance != nullptr && SaveData::Instance->Assists.ThreeSixtyDashing)
    {
        Input::LastAim = Calc::SafeNormalize(value);
    }
    else
    {
        float num = Calc::Angle(value);
        int32_t num2 = (num < 0.f) ? 1 : 0;
        float num3 = 0.3926991f - (float)num2 * 0.08726646f;
        if (Calc::AbsAngleDiff(num, 0.f) < num3)
        {
            Input::LastAim = Microsoft::Xna::Framework::Vector2(1.f, 0.f);
        }
        else if (Calc::AbsAngleDiff(num, 3.1415927f) < num3)
        {
            Input::LastAim = Microsoft::Xna::Framework::Vector2(-1.f, 0.f);
        }
        else if (Calc::AbsAngleDiff(num, -1.5707964f) < num3)
        {
            Input::LastAim = Microsoft::Xna::Framework::Vector2(0.f, -1.f);
        }
        else if (Calc::AbsAngleDiff(num, 1.5707964f) < num3)
        {
            Input::LastAim = Microsoft::Xna::Framework::Vector2(0.f, 1.f);
        }
        else
        {
            Input::LastAim = Calc::SafeNormalize(Microsoft::Xna::Framework::Vector2((float)System::Math::Sign(value.X), (float)System::Math::Sign(value.Y)));
        }
    }
    return Input::LastAim;
}

System::String Input::GuiInputPrefix(Input::PrefixMode mode /* = Celeste::Input::PrefixMode::Latest*/)
{
    if (!System::String::IsNullOrEmpty(Input::OverrideInputPrefix))
    {
        return Input::OverrideInputPrefix;
    }
    bool flag;
    if (mode == Celeste::Input::PrefixMode::Latest)
    {
        flag = MInput::ControllerHasFocus;
    }
    else
    {
        flag = MInput::get_GamePads()[Input::get_Gamepad()]->Attached;
    }
    if (flag)
    {
        return u"xb1";
    }
    return u"keyboard";
}

bool Input::GuiInputController(Input::PrefixMode mode /* = Celeste::Input::PrefixMode::Latest*/)
{
    return !System::ObjectExt::Equals(Input::GuiInputPrefix(mode), u"keyboard");
}

// Using statement is translated using System::Details::DisposeGuard class which may store exception and then throw from destructor.
// We block the warnings related as these are false alarms (the exception, if caught, will be re-thrown from the destructor).
#if defined(__MSVC__)
#pragma warning( push )
#pragma warning(disable : 4715)
#pragma warning(disable : 4700)
#pragma warning(disable : 4701)
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wreturn-type"
#endif
System::SharedPtr<Monocle::MTexture> Input::GuiButton(System::SharedPtr<Monocle::VirtualButton> button, Input::PrefixMode mode /* = Celeste::Input::PrefixMode::Latest*/, System::String fallback /* = u"controls/keyboard/oemquestion"*/)
{
    System::String prefix = Input::GuiInputPrefix(mode);
    bool flag = Input::GuiInputController(mode);
    System::String input = u"";
    if (flag)
    {
        {
            System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Input::Buttons>::Enumerator> enumerator = System::ExplicitCast<System::Collections::Generic::List<Microsoft::Xna::Framework::Input::Buttons>::Enumerator>(button->Binding->Controller->GetEnumerator());
            // Clearing resources under 'using' statement
            System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator});
            // ------------------------------------------
            
            try
            {
                if (enumerator->MoveNext())
                {
                    Microsoft::Xna::Framework::Input::Buttons key = enumerator->get_Current();
                    if (!Input::buttonNameLookup->TryGetValue(key, input))
                    {
                        Input::buttonNameLookup->Add(key, input = System::ObjectExt::ToString(key));
                    }
                }
                goto IL_AA;
            }
            catch(...)
            {
                __dispose_guard_0.SetCurrentException(std::current_exception());
            }
        }
    }
    Microsoft::Xna::Framework::Input::Keys key2 = Input::FirstKey(button);
    if (!Input::keyNameLookup->TryGetValue(key2, input))
    {
        Input::keyNameLookup->Add(key2, input = System::ObjectExt::ToString(key2));
    }
    IL_AA:
    System::SharedPtr<MTexture> mtexture = Input::GuiTexture(prefix, input);
    if (mtexture == nullptr && fallback != nullptr)
    {
        return GFX::Gui->idx_get(fallback);
    }
    return mtexture;
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

System::SharedPtr<Monocle::MTexture> Input::GuiSingleButton(Microsoft::Xna::Framework::Input::Buttons button, Input::PrefixMode mode /* = Celeste::Input::PrefixMode::Latest*/, System::String fallback /* = u"controls/keyboard/oemquestion"*/)
{
    System::String prefix;
    if (Input::GuiInputController(mode))
    {
        prefix = Input::GuiInputPrefix(mode);
    }
    else
    {
        prefix = u"xb1";
    }
    System::String input = u"";
    if (!Input::buttonNameLookup->TryGetValue(button, input))
    {
        Input::buttonNameLookup->Add(button, input = System::ObjectExt::ToString(button));
    }
    System::SharedPtr<MTexture> mtexture = Input::GuiTexture(prefix, input);
    if (mtexture == nullptr && fallback != nullptr)
    {
        return GFX::Gui->idx_get(fallback);
    }
    return mtexture;
}

System::SharedPtr<Monocle::MTexture> Input::GuiKey(Microsoft::Xna::Framework::Input::Keys key, System::String fallback /* = u"controls/keyboard/oemquestion"*/)
{
    System::String input;
    if (!Input::keyNameLookup->TryGetValue(key, input))
    {
        Input::keyNameLookup->Add(key, input = System::ObjectExt::ToString(key));
    }
    System::SharedPtr<MTexture> mtexture = Input::GuiTexture(u"keyboard", input);
    if (mtexture == nullptr && fallback != nullptr)
    {
        return GFX::Gui->idx_get(fallback);
    }
    return mtexture;
}

// Using statement is translated using System::Details::DisposeGuard class which may store exception and then throw from destructor.
// We block the warnings related as these are false alarms (the exception, if caught, will be re-thrown from the destructor).
#if defined(__MSVC__)
#pragma warning( push )
#pragma warning(disable : 4715)
#pragma warning(disable : 4700)
#pragma warning(disable : 4701)
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wreturn-type"
#endif
Microsoft::Xna::Framework::Input::Buttons Input::FirstButton(System::SharedPtr<Monocle::VirtualButton> button)
{
    {
        System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Input::Buttons>::Enumerator> enumerator = System::ExplicitCast<System::Collections::Generic::List<Microsoft::Xna::Framework::Input::Buttons>::Enumerator>(button->Binding->Controller->GetEnumerator());
        // Clearing resources under 'using' statement
        System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator});
        // ------------------------------------------
        
        try
        {
            if (enumerator->MoveNext())
            {
                return enumerator->get_Current();
            }
        }
        catch(...)
        {
            __dispose_guard_0.SetCurrentException(std::current_exception());
        }
    }
    return Microsoft::Xna::Framework::Input::Buttons::A;
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

Microsoft::Xna::Framework::Input::Keys Input::FirstKey(System::SharedPtr<Monocle::VirtualButton> button)
{
    
    {
        auto keys_enumerator = (button->Binding->Keyboard)->GetEnumerator();
        while (keys_enumerator->MoveNext())
        {
            auto&& keys = keys_enumerator->get_Current();
            
            if (keys != Microsoft::Xna::Framework::Input::Keys::None)
            {
                return keys;
            }
        }
    }
    return Microsoft::Xna::Framework::Input::Keys::None;
}

System::SharedPtr<Monocle::MTexture> Input::GuiDirection(Microsoft::Xna::Framework::Vector2 direction)
{
    int32_t num = System::Math::Sign(direction.X);
    int32_t num2 = System::Math::Sign(direction.Y);
    System::String input = System::Convert::ToString(num) + u"x" + num2;
    return Input::GuiTexture(u"directions", input);
}

System::SharedPtr<Monocle::MTexture> Input::GuiTexture(System::String prefix, System::String input)
{
    System::SharedPtr<System::Collections::Generic::Dictionary<System::String, System::String>> dictionary;
    if (!Input::guiPathLookup->TryGetValue(prefix, dictionary))
    {
        Input::guiPathLookup->Add(prefix, dictionary = System::MakeObject<System::Collections::Generic::Dictionary<System::String, System::String>>());
    }
    System::String id;
    if (!dictionary->TryGetValue(input, id))
    {
        dictionary->Add(input, id = System::String(u"controls/") + prefix + u"/" + input);
    }
    if (GFX::Gui->Has(id))
    {
        return GFX::Gui->idx_get(id);
    }
    if (prefix != u"fallback")
    {
        return Input::GuiTexture(u"fallback", input);
    }
    return nullptr;
}

void Input::SetLightbarColor(Microsoft::Xna::Framework::Color color)
{
}

Input::__StaticConstructor__::__StaticConstructor__()
{
    rumbleStrengths = System::MakeArray<float>({0.15f, 0.4f, 1.f, 0.05f});
    rumbleLengths = System::MakeArray<float>({0.1f, 0.25f, 0.5f, 1.f, 2.f});
}

} // namespace Celeste
