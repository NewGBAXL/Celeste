#pragma once

#include <system/string.h>
#include <cstdint>

#include "TextMenu.h"

namespace Celeste
{
class TextMenu;
} // namespace Celeste
namespace FMOD
{
namespace Studio
{
class EventInstance;
} // namespace Studio
} // namespace FMOD

namespace Celeste {

// Token: 0x02000314 RID: 788
class MenuOptions
{
    typedef MenuOptions ThisType;
    
public:

    static void _anonymous_method_0();
    static void _anonymous_method_1(bool b);
    static System::String _anonymous_method_2(int32_t i);
    static void _anonymous_method_3(int32_t i);
    static System::String _anonymous_method_4(int32_t i);
    static System::SharedPtr<TextMenu> Create(bool inGame = false, System::SharedPtr<FMOD::Studio::EventInstance> snapshot = nullptr);
    static System::String _anonymous_method_5(int32_t i);
    static void _anonymous_method_6(int32_t i);
    static System::String _anonymous_method_7(int32_t i);
    static void _anonymous_method_8(int32_t i);
    static System::String _anonymous_method_9(int32_t i);
    static void _anonymous_method_10(int32_t i);
    static void _anonymous_method_11();
    static void _anonymous_method_12();
    static void _anonymous_method_13();
    static void _anonymous_method_14();
    static void _anonymous_method_15();
    static void _anonymous_method_16();
    static void _anonymous_method_17();
    static void _anonymous_method_18();
    static void UpdateCrouchDashModeVisibility();
    
private:

    static System::SharedPtr<TextMenu> menu;
    static bool inGame;
    static System::SharedPtr<TextMenu::Item> crouchDashMode;
    static System::SharedPtr<TextMenu::Item> window;
    static System::SharedPtr<TextMenu::Item> viewport;
    static System::SharedPtr<FMOD::Studio::EventInstance> snapshot;
    
    static void CreateRumble(System::SharedPtr<TextMenu> menu);
    static void CreateGrabMode(System::SharedPtr<TextMenu> menu);
    static System::SharedPtr<TextMenu::Item> CreateCrouchDashMode(System::SharedPtr<TextMenu> menu);
    static void SetFullscreen(bool on);
    static void SetVSync(bool on);
    static void SetWindow(int32_t scale);
    static void SetMusic(int32_t volume);
    static void SetSfx(int32_t volume);
    static void SetSpeedrunClock(int32_t val);
    static void OpenViewportAdjustment();
    static void SelectLanguage();
    static void OpenKeyboardConfig();
    static void OpenButtonConfig();
    static void EnterSound();
    static void LeaveSound();
    
public:
    MenuOptions() = delete;
};

} // namespace Celeste


