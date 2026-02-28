#include "MenuOptions.h"

#include <system/object_ext.h>
#include <system/func.h>
#include <system/convert.h>
#include <system/collections/dictionary.h>
#include <system/action.h>
#include <functional>

#include "ViewportAdjustmentUI.h"
#include "SpeedrunType.h"
#include "Settings.h"
#include "ScreenshakeAmount.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "RumbleAmount.h"
#include "Overworld.h"
#include "Monocle/VirtualButton.h"
#include "Monocle/Scene.h"
#include "Monocle/EntityList.h"
#include "Monocle/Engine.h"
#include "Monocle/Binding.h"
#include "LanguageSelectUI.h"
#include "Language.h"
#include "KeyboardConfigUI.h"
#include "Input.h"
#include "GrabModes.h"
#include "FMOD/Studio/EventInstance.h"
#include "Dialog.h"
#include "CrouchDashModes.h"
#include "ButtonConfigUI.h"
#include "Audio.h"


using namespace FMOD::Studio;
using namespace Monocle;
namespace Celeste {

System::SharedPtr<TextMenu> MenuOptions::menu;
bool MenuOptions::inGame = false;
System::SharedPtr<TextMenu::Item> MenuOptions::crouchDashMode;
System::SharedPtr<TextMenu::Item> MenuOptions::window;
System::SharedPtr<TextMenu::Item> MenuOptions::viewport;
System::SharedPtr<FMOD::Studio::EventInstance> MenuOptions::snapshot;

void MenuOptions::_anonymous_method_0()
{
    MenuOptions::crouchDashMode.reset();
}

void MenuOptions::_anonymous_method_1(bool b)
{
    Settings::Instance->DisableFlashes = b;
}

System::String MenuOptions::_anonymous_method_2(int32_t i)
{
    if (i == 2)
    {
        return Dialog::Clean(u"OPTIONS_RUMBLE_ON", nullptr);
    }
    if (i == 1)
    {
        return Dialog::Clean(u"OPTIONS_RUMBLE_HALF", nullptr);
    }
    return Dialog::Clean(u"OPTIONS_RUMBLE_OFF", nullptr);
}

void MenuOptions::_anonymous_method_3(int32_t i)
{
    Settings::Instance->ScreenShake = (ScreenshakeAmount)i;
}

System::String MenuOptions::_anonymous_method_4(int32_t i)
{
    if (i == 0)
    {
        return Dialog::Get(u"OPTIONS_OFF", nullptr);
    }
    if (i == 1)
    {
        return Dialog::Get(u"OPTIONS_SPEEDRUN_CHAPTER", nullptr);
    }
    return Dialog::Get(u"OPTIONS_SPEEDRUN_FILE", nullptr);
}

System::SharedPtr<TextMenu> MenuOptions::Create(bool inGame /* = false*/, System::SharedPtr<FMOD::Studio::EventInstance> snapshot /* = nullptr*/)
{
    MenuOptions::inGame = inGame;
    MenuOptions::snapshot = snapshot;
    MenuOptions::menu = System::MakeObject<TextMenu>();
    MenuOptions::menu->Add(System::MakeObject<TextMenu::Header>(Dialog::Clean(u"options_title", nullptr)));
    MenuOptions::menu->OnClose = &MenuOptions::_anonymous_method_0;
    if (!inGame && Dialog::Languages->get_Count() > 1)
    {
        MenuOptions::menu->Add(System::MakeObject<TextMenu::SubHeader>(u"", true));
        System::SharedPtr<TextMenu::LanguageButton> languageButton = System::MakeObject<TextMenu::LanguageButton>(Dialog::Clean(u"options_language", nullptr), Dialog::Language);
        languageButton->Pressed(static_cast<System::Action<>>(MenuOptions::SelectLanguage));
        MenuOptions::menu->Add(languageButton);
    }
    MenuOptions::menu->Add(System::MakeObject<TextMenu::SubHeader>(Dialog::Clean(u"options_controls", nullptr), true));
    MenuOptions::CreateRumble(MenuOptions::menu);
    MenuOptions::CreateGrabMode(MenuOptions::menu);
    MenuOptions::crouchDashMode = MenuOptions::CreateCrouchDashMode(MenuOptions::menu);
    MenuOptions::menu->Add(System::MakeObject<TextMenu::Button>(Dialog::Clean(u"options_keyconfig", nullptr))->Pressed(static_cast<System::Action<>>(MenuOptions::OpenKeyboardConfig)));
    MenuOptions::menu->Add(System::MakeObject<TextMenu::Button>(Dialog::Clean(u"options_btnconfig", nullptr))->Pressed(static_cast<System::Action<>>(MenuOptions::OpenButtonConfig)));
    MenuOptions::menu->Add(System::MakeObject<TextMenu::SubHeader>(Dialog::Clean(u"options_video", nullptr), true));
    MenuOptions::menu->Add(System::MakeObject<TextMenu::OnOff>(Dialog::Clean(u"options_fullscreen", nullptr), Settings::Instance->Fullscreen)->Change(static_cast<System::Action<bool>>(MenuOptions::SetFullscreen)));
    MenuOptions::menu->Add(MenuOptions::window = System::MakeObject<TextMenu::Slider>(Dialog::Clean(u"options_window", nullptr), static_cast<System::Func<int32_t, System::String>>(static_cast<std::function<System::String(int32_t i)>>([](int32_t i) -> System::String
    {
        return System::Convert::ToString(i) + u"x";
    })), 3, 10, Settings::Instance->WindowScale)->Change(static_cast<System::Action<int32_t>>(MenuOptions::SetWindow)));
    MenuOptions::menu->Add(System::MakeObject<TextMenu::OnOff>(Dialog::Clean(u"options_vsync", nullptr), Settings::Instance->VSync)->Change(static_cast<System::Action<bool>>(MenuOptions::SetVSync)));
    MenuOptions::menu->Add(System::MakeObject<TextMenu::OnOff>(Dialog::Clean(u"OPTIONS_DISABLE_FLASH", nullptr), Settings::Instance->DisableFlashes)->Change(static_cast<System::Action<bool>>(&MenuOptions::_anonymous_method_1)));
    MenuOptions::menu->Add(System::MakeObject<TextMenu::Slider>(Dialog::Clean(u"OPTIONS_DISABLE_SHAKE", nullptr), static_cast<System::Func<int32_t, System::String>>(&MenuOptions::_anonymous_method_2), 0, 2, (int32_t)Settings::Instance->ScreenShake)->Change(static_cast<System::Action<int32_t>>(&MenuOptions::_anonymous_method_3)));
    MenuOptions::menu->Add(MenuOptions::viewport = System::MakeObject<TextMenu::Button>(Dialog::Clean(u"OPTIONS_VIEWPORT_PC", nullptr))->Pressed(static_cast<System::Action<>>(MenuOptions::OpenViewportAdjustment)));
    MenuOptions::menu->Add(System::MakeObject<TextMenu::SubHeader>(Dialog::Clean(u"options_audio", nullptr), true));
    MenuOptions::menu->Add(System::MakeObject<TextMenu::Slider>(Dialog::Clean(u"options_music", nullptr), static_cast<System::Func<int32_t, System::String>>(static_cast<std::function<System::String(int32_t i)>>([](int32_t i) -> System::String
    {
        return System::Convert::ToString(i);
    })), 0, 10, Settings::Instance->MusicVolume)->Change(static_cast<System::Action<int32_t>>(MenuOptions::SetMusic))->Enter(static_cast<System::Action<>>(MenuOptions::EnterSound))->Leave(static_cast<System::Action<>>(MenuOptions::LeaveSound)));
    MenuOptions::menu->Add(System::MakeObject<TextMenu::Slider>(Dialog::Clean(u"options_sounds", nullptr), static_cast<System::Func<int32_t, System::String>>(static_cast<std::function<System::String(int32_t i)>>([](int32_t i) -> System::String
    {
        return System::Convert::ToString(i);
    })), 0, 10, Settings::Instance->SFXVolume)->Change(static_cast<System::Action<int32_t>>(MenuOptions::SetSfx))->Enter(static_cast<System::Action<>>(MenuOptions::EnterSound))->Leave(static_cast<System::Action<>>(MenuOptions::LeaveSound)));
    MenuOptions::menu->Add(System::MakeObject<TextMenu::SubHeader>(Dialog::Clean(u"options_gameplay", nullptr), true));
    MenuOptions::menu->Add(System::MakeObject<TextMenu::Slider>(Dialog::Clean(u"options_speedrun", nullptr), static_cast<System::Func<int32_t, System::String>>(&MenuOptions::_anonymous_method_4), 0, 2, (int32_t)Settings::Instance->SpeedrunClock)->Change(static_cast<System::Action<int32_t>>(MenuOptions::SetSpeedrunClock)));
    MenuOptions::viewport->Visible = Settings::Instance->Fullscreen;
    if (MenuOptions::window != nullptr)
    {
        MenuOptions::window->Visible = !Settings::Instance->Fullscreen;
    }
    if (MenuOptions::menu->get_Height() > MenuOptions::menu->get_ScrollableMinSize())
    {
        MenuOptions::menu->Position.Y = MenuOptions::menu->get_ScrollTargetY();
    }
    return MenuOptions::menu;
}

System::String MenuOptions::_anonymous_method_5(int32_t i)
{
    if (i == 2)
    {
        return Dialog::Clean(u"OPTIONS_RUMBLE_ON", nullptr);
    }
    if (i == 1)
    {
        return Dialog::Clean(u"OPTIONS_RUMBLE_HALF", nullptr);
    }
    return Dialog::Clean(u"OPTIONS_RUMBLE_OFF", nullptr);
}

void MenuOptions::_anonymous_method_6(int32_t i)
{
    Settings::Instance->Rumble = (RumbleAmount)i;
    Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Medium);
}

void MenuOptions::CreateRumble(System::SharedPtr<TextMenu> menu)
{
    menu->Add(System::MakeObject<TextMenu::Slider>(Dialog::Clean(u"options_rumble_PC", nullptr), static_cast<System::Func<int32_t, System::String>>(&MenuOptions::_anonymous_method_5), 0, 2, (int32_t)Settings::Instance->Rumble)->Change(static_cast<System::Action<int32_t>>(&MenuOptions::_anonymous_method_6)));
}

System::String MenuOptions::_anonymous_method_7(int32_t i)
{
    if (i == 0)
    {
        return Dialog::Clean(u"OPTIONS_BUTTON_HOLD", nullptr);
    }
    if (i == 1)
    {
        return Dialog::Clean(u"OPTIONS_BUTTON_INVERT", nullptr);
    }
    return Dialog::Clean(u"OPTIONS_BUTTON_TOGGLE", nullptr);
}

void MenuOptions::_anonymous_method_8(int32_t i)
{
    Settings::Instance->GrabMode = (GrabModes)i;
    Input::ResetGrab();
}

void MenuOptions::CreateGrabMode(System::SharedPtr<TextMenu> menu)
{
    menu->Add(System::MakeObject<TextMenu::Slider>(Dialog::Clean(u"OPTIONS_GRAB_MODE", nullptr), static_cast<System::Func<int32_t, System::String>>(&MenuOptions::_anonymous_method_7), 0, 2, (int32_t)Settings::Instance->GrabMode)->Change(static_cast<System::Action<int32_t>>(&MenuOptions::_anonymous_method_8)));
}

System::String MenuOptions::_anonymous_method_9(int32_t i)
{
    if (i == 0)
    {
        return Dialog::Clean(u"OPTIONS_BUTTON_PRESS", nullptr);
    }
    return Dialog::Clean(u"OPTIONS_BUTTON_HOLD", nullptr);
}

void MenuOptions::_anonymous_method_10(int32_t i)
{
    Settings::Instance->CrouchDashMode = (CrouchDashModes)i;
}

System::SharedPtr<TextMenu::Item> MenuOptions::CreateCrouchDashMode(System::SharedPtr<TextMenu> menu)
{
    System::SharedPtr<TextMenu::Option<int32_t>> option = System::MakeObject<TextMenu::Slider>(Dialog::Clean(u"OPTIONS_CROUCH_DASH_MODE", nullptr), static_cast<System::Func<int32_t, System::String>>(&MenuOptions::_anonymous_method_9), 0, 1, (int32_t)Settings::Instance->CrouchDashMode)->Change(static_cast<System::Action<int32_t>>(&MenuOptions::_anonymous_method_10));
    option->Visible = Input::CrouchDash->Binding->get_HasInput();
    menu->Add(option);
    return option;
}

void MenuOptions::SetFullscreen(bool on)
{
    Settings::Instance->Fullscreen = on;
    Settings::Instance->ApplyScreen();
    if (MenuOptions::window != nullptr)
    {
        MenuOptions::window->Visible = !on;
    }
    if (MenuOptions::viewport != nullptr)
    {
        MenuOptions::viewport->Visible = on;
    }
}

void MenuOptions::SetVSync(bool on)
{
    Settings::Instance->VSync = on;
    Engine::get_Graphics()->set_SynchronizeWithVerticalRetrace(Settings::Instance->VSync);
    Engine::get_Graphics()->ApplyChanges();
}

void MenuOptions::SetWindow(int32_t scale)
{
    Settings::Instance->WindowScale = scale;
    Settings::Instance->ApplyScreen();
}

void MenuOptions::SetMusic(int32_t volume)
{
    Settings::Instance->MusicVolume = volume;
    Settings::Instance->ApplyMusicVolume();
}

void MenuOptions::SetSfx(int32_t volume)
{
    Settings::Instance->SFXVolume = volume;
    Settings::Instance->ApplySFXVolume();
}

void MenuOptions::SetSpeedrunClock(int32_t val)
{
    Settings::Instance->SpeedrunClock = (SpeedrunType)val;
}

void MenuOptions::_anonymous_method_11()
{
    MenuOptions::menu->Visible = true;
    MenuOptions::menu->Focused = true;
    if (System::ObjectExt::Is<Overworld>(Engine::get_Scene()))
    {
        (System::AsCast<Celeste::Overworld>(Engine::get_Scene()))->ShowInputUI = true;
    }
}

void MenuOptions::_anonymous_method_12()
{
    Engine::get_Scene()->get_Entities()->UpdateLists();
}

void MenuOptions::OpenViewportAdjustment()
{
    if (System::ObjectExt::Is<Overworld>(Engine::get_Scene()))
    {
        (System::AsCast<Celeste::Overworld>(Engine::get_Scene()))->ShowInputUI = false;
    }
    MenuOptions::menu->Visible = false;
    MenuOptions::menu->Focused = false;
    System::SharedPtr<ViewportAdjustmentUI> viewportAdjustmentUI = System::MakeObject<ViewportAdjustmentUI>();
    viewportAdjustmentUI->OnClose = &MenuOptions::_anonymous_method_11;
    Engine::get_Scene()->Add(viewportAdjustmentUI);
    Engine::get_Scene()->OnEndOfFrame.connect(&MenuOptions::_anonymous_method_12);
}

void MenuOptions::_anonymous_method_13()
{
    MenuOptions::menu->Focused = true;
}

void MenuOptions::_anonymous_method_14()
{
    Engine::get_Scene()->get_Entities()->UpdateLists();
}

void MenuOptions::SelectLanguage()
{
    MenuOptions::menu->Focused = false;
    System::SharedPtr<LanguageSelectUI> languageSelectUI = System::MakeObject<LanguageSelectUI>();
    languageSelectUI->OnClose = &MenuOptions::_anonymous_method_13;
    Engine::get_Scene()->Add(languageSelectUI);
    Engine::get_Scene()->OnEndOfFrame.connect(&MenuOptions::_anonymous_method_14);
}

void MenuOptions::_anonymous_method_15()
{
    MenuOptions::menu->Focused = true;
}

void MenuOptions::_anonymous_method_16()
{
    Engine::get_Scene()->get_Entities()->UpdateLists();
}

void MenuOptions::OpenKeyboardConfig()
{
    MenuOptions::menu->Focused = false;
    System::SharedPtr<KeyboardConfigUI> keyboardConfigUI = System::MakeObject<KeyboardConfigUI>();
    keyboardConfigUI->OnClose = &MenuOptions::_anonymous_method_15;
    Engine::get_Scene()->Add(keyboardConfigUI);
    Engine::get_Scene()->OnEndOfFrame.connect(&MenuOptions::_anonymous_method_16);
}

void MenuOptions::_anonymous_method_17()
{
    MenuOptions::menu->Focused = true;
    if (System::ObjectExt::Is<Overworld>(Engine::get_Scene()))
    {
        (System::AsCast<Celeste::Overworld>(Engine::get_Scene()))->ShowConfirmUI = true;
    }
}

void MenuOptions::_anonymous_method_18()
{
    Engine::get_Scene()->get_Entities()->UpdateLists();
}

void MenuOptions::OpenButtonConfig()
{
    MenuOptions::menu->Focused = false;
    if (System::ObjectExt::Is<Overworld>(Engine::get_Scene()))
    {
        (System::AsCast<Celeste::Overworld>(Engine::get_Scene()))->ShowConfirmUI = false;
    }
    System::SharedPtr<ButtonConfigUI> buttonConfigUI = System::MakeObject<ButtonConfigUI>();
    buttonConfigUI->OnClose = &MenuOptions::_anonymous_method_17;
    Engine::get_Scene()->Add(buttonConfigUI);
    Engine::get_Scene()->OnEndOfFrame.connect(&MenuOptions::_anonymous_method_18);
}

void MenuOptions::EnterSound()
{
    if (MenuOptions::inGame && MenuOptions::snapshot != nullptr)
    {
        Audio::EndSnapshot(MenuOptions::snapshot);
    }
}

void MenuOptions::LeaveSound()
{
    if (MenuOptions::inGame && MenuOptions::snapshot != nullptr)
    {
        Audio::ResumeSnapshot(MenuOptions::snapshot);
    }
}

void MenuOptions::UpdateCrouchDashModeVisibility()
{
    if (MenuOptions::crouchDashMode != nullptr)
    {
        MenuOptions::crouchDashMode->Visible = Input::CrouchDash->Binding->get_HasInput();
    }
}

} // namespace Celeste
