#pragma once

#include <system/enum_helpers.h>
#include <system/array.h>
#include <cstdint>

#include "Facings.h"

namespace Celeste
{
enum class RumbleLength;
enum class RumbleStrength;
} // namespace Celeste
namespace Microsoft
{
namespace Xna
{
namespace Framework
{
class Color;
namespace Input
{
enum class Buttons;
enum class Keys;
} // namespace Input
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class MTexture;
class VirtualButton;
class VirtualIntegerAxis;
class VirtualJoystick;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename, typename> class Dictionary;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x0200035C RID: 860
class Input
{
    typedef Input ThisType;
    
public:

    enum class PrefixMode
    {
        Latest,
        Attached
    };
    
    
public:

    static int32_t get_Gamepad();
    static void set_Gamepad(int32_t value);
    static bool get_GrabCheck();
    static bool get_DashPressed();
    static bool get_CrouchDashPressed();
    
    static int32_t MaxBindings;
    static System::SharedPtr<Monocle::VirtualButton> ESC;
    static System::SharedPtr<Monocle::VirtualButton> Pause;
    static System::SharedPtr<Monocle::VirtualButton> MenuLeft;
    static System::SharedPtr<Monocle::VirtualButton> MenuRight;
    static System::SharedPtr<Monocle::VirtualButton> MenuUp;
    static System::SharedPtr<Monocle::VirtualButton> MenuDown;
    static System::SharedPtr<Monocle::VirtualButton> MenuConfirm;
    static System::SharedPtr<Monocle::VirtualButton> MenuCancel;
    static System::SharedPtr<Monocle::VirtualButton> MenuJournal;
    static System::SharedPtr<Monocle::VirtualButton> QuickRestart;
    static System::SharedPtr<Monocle::VirtualIntegerAxis> MoveX;
    static System::SharedPtr<Monocle::VirtualIntegerAxis> MoveY;
    static System::SharedPtr<Monocle::VirtualIntegerAxis> GliderMoveY;
    static System::SharedPtr<Monocle::VirtualJoystick> Aim;
    static System::SharedPtr<Monocle::VirtualJoystick> Feather;
    static System::SharedPtr<Monocle::VirtualJoystick> MountainAim;
    static System::SharedPtr<Monocle::VirtualButton> Jump;
    static System::SharedPtr<Monocle::VirtualButton> Dash;
    static System::SharedPtr<Monocle::VirtualButton> Grab;
    static System::SharedPtr<Monocle::VirtualButton> Talk;
    static System::SharedPtr<Monocle::VirtualButton> CrouchDash;
    static Microsoft::Xna::Framework::Vector2 LastAim;
    static System::String OverrideInputPrefix;
    
    static void Initialize();
    static void Deregister();
    static bool AnyGamepadConfirmPressed(int32_t& gamepadIndex);
    static void Rumble(RumbleStrength strength, RumbleLength length);
    static void RumbleSpecific(float strength, float time);
    static void UpdateGrab();
    static void ResetGrab();
    static Microsoft::Xna::Framework::Vector2 GetAimVector(Facings defaultFacing = Celeste::Facings::Right);
    static System::String GuiInputPrefix(Input::PrefixMode mode = Celeste::Input::PrefixMode::Latest);
    static bool GuiInputController(Input::PrefixMode mode = Celeste::Input::PrefixMode::Latest);
    static System::SharedPtr<Monocle::MTexture> GuiButton(System::SharedPtr<Monocle::VirtualButton> button, Input::PrefixMode mode = Celeste::Input::PrefixMode::Latest, System::String fallback = u"controls/keyboard/oemquestion");
    static System::SharedPtr<Monocle::MTexture> GuiSingleButton(Microsoft::Xna::Framework::Input::Buttons button, Input::PrefixMode mode = Celeste::Input::PrefixMode::Latest, System::String fallback = u"controls/keyboard/oemquestion");
    static System::SharedPtr<Monocle::MTexture> GuiKey(Microsoft::Xna::Framework::Input::Keys key, System::String fallback = u"controls/keyboard/oemquestion");
    static Microsoft::Xna::Framework::Input::Buttons FirstButton(System::SharedPtr<Monocle::VirtualButton> button);
    static Microsoft::Xna::Framework::Input::Keys FirstKey(System::SharedPtr<Monocle::VirtualButton> button);
    static System::SharedPtr<Monocle::MTexture> GuiDirection(Microsoft::Xna::Framework::Vector2 direction);
    static void SetLightbarColor(Microsoft::Xna::Framework::Color color);
    
private:

    static int32_t gamepad;
    static bool grabToggle;
    static System::SharedPtr<System::Collections::Generic::Dictionary<Microsoft::Xna::Framework::Input::Keys, System::String>> keyNameLookup;
    static System::SharedPtr<System::Collections::Generic::Dictionary<Microsoft::Xna::Framework::Input::Buttons, System::String>> buttonNameLookup;
    static System::SharedPtr<System::Collections::Generic::Dictionary<System::String, System::SharedPtr<System::Collections::Generic::Dictionary<System::String, System::String>>>> guiPathLookup;
    static System::ArrayPtr<float> rumbleStrengths;
    static System::ArrayPtr<float> rumbleLengths;
    
    static System::SharedPtr<Monocle::MTexture> GuiTexture(System::String prefix, System::String input);
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
public:
    Input() = delete;
};

} // namespace Celeste


