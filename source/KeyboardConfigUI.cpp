#include "KeyboardConfigUI.h"

#include <system/scope_guard.h>
#include <system/details/lambda_capture_holder.h>
#include <system/collections/list.h>
#include <system/action.h>
#include <functional>

#include "Settings.h"
#include "Monocle/VirtualButton.h"
#include "Monocle/MInput.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Calc.h"
#include "Monocle/Binding.h"
#include "MenuOptions.h"
#include "Language.h"
#include "InputMappingInfo.h"
#include "Input.h"
#include "FMOD/Studio/EventInstance.h"
#include "Dialog.h"
#include "Audio.h"
#include "ActiveFont.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1540102214u, ::Celeste::KeyboardConfigUI, ThisTypeBaseTypesInfo);

void KeyboardConfigUI::_anonymous_method_0(System::SharedPtr<KeyboardConfigUI> self)
{
    this->resetHeld = true;
    this->resetTime = 0.f;
    this->resetDelay = 0.f;
}

void KeyboardConfigUI::_anonymous_method_1(System::SharedPtr<KeyboardConfigUI> self)
{
    MenuOptions::UpdateCrouchDashModeVisibility();
    this->Focused = false;
    this->closing = true;
}

KeyboardConfigUI::KeyboardConfigUI() : remapping(false), remappingEase(0), inputDelay(0), timeout(0), closing(false)
    , closingDelay(0), resetHeld(false), resetTime(0), resetDelay(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Celeste::TextMenu::Add(System::MakeObject<TextMenu::Header>(Dialog::Clean(u"KEY_CONFIG_TITLE", nullptr)));
    Celeste::TextMenu::Add(System::MakeObject<InputMappingInfo>(false));
    Celeste::TextMenu::Add(System::MakeObject<TextMenu::SubHeader>(Dialog::Clean(u"KEY_CONFIG_GAMEPLAY", nullptr), true));
    this->AddMap(u"LEFT", Settings::Instance->Left);
    this->AddMap(u"RIGHT", Settings::Instance->Right);
    this->AddMap(u"UP", Settings::Instance->Up);
    this->AddMap(u"DOWN", Settings::Instance->Down);
    this->AddMap(u"JUMP", Settings::Instance->Jump);
    this->AddMap(u"DASH", Settings::Instance->Dash);
    this->AddMap(u"GRAB", Settings::Instance->Grab);
    this->AddMap(u"TALK", Settings::Instance->Talk);
    Celeste::TextMenu::Add(System::MakeObject<TextMenu::SubHeader>(Dialog::Clean(u"KEY_CONFIG_MENUS", nullptr), true));
    Celeste::TextMenu::Add(System::MakeObject<TextMenu::SubHeader>(Dialog::Clean(u"KEY_CONFIG_MENU_NOTICE", nullptr), false));
    this->AddMap(u"LEFT", Settings::Instance->MenuLeft);
    this->AddMap(u"RIGHT", Settings::Instance->MenuRight);
    this->AddMap(u"UP", Settings::Instance->MenuUp);
    this->AddMap(u"DOWN", Settings::Instance->MenuDown);
    this->AddMap(u"CONFIRM", Settings::Instance->Confirm);
    this->AddMap(u"CANCEL", Settings::Instance->Cancel);
    this->AddMap(u"JOURNAL", Settings::Instance->Journal);
    this->AddMap(u"PAUSE", Settings::Instance->Pause);
    Celeste::TextMenu::Add(System::MakeObject<TextMenu::SubHeader>(u"", true));
    Celeste::TextMenu::Add([&]{ auto tmp_0 = System::MakeObject<TextMenu::Button>(Dialog::Clean(u"KEY_CONFIG_RESET", nullptr)); tmp_0->IncludeWidthInMeasurement = false; tmp_0->AlwaysCenter = true; tmp_0->ConfirmSfx = u"event:/ui/main/button_lowkey"; tmp_0->OnPressed = std::bind(&KeyboardConfigUI::_anonymous_method_0, this, System::MakeSharedPtr(this)); return tmp_0; }());
    Celeste::TextMenu::Add(System::MakeObject<TextMenu::SubHeader>(Dialog::Clean(u"KEY_CONFIG_ADVANCED", nullptr), true));
    this->AddMap(u"QUICKRESTART", Settings::Instance->QuickRestart);
    this->AddMap(u"DEMO", Settings::Instance->DemoDash);
    Celeste::TextMenu::Add(System::MakeObject<TextMenu::SubHeader>(Dialog::Clean(u"KEY_CONFIG_MOVE_ONLY", nullptr), true));
    this->AddMap(u"LEFT", Settings::Instance->LeftMoveOnly);
    this->AddMap(u"RIGHT", Settings::Instance->RightMoveOnly);
    this->AddMap(u"UP", Settings::Instance->UpMoveOnly);
    this->AddMap(u"DOWN", Settings::Instance->DownMoveOnly);
    Celeste::TextMenu::Add(System::MakeObject<TextMenu::SubHeader>(Dialog::Clean(u"KEY_CONFIG_DASH_ONLY", nullptr), true));
    this->AddMap(u"LEFT", Settings::Instance->LeftDashOnly);
    this->AddMap(u"RIGHT", Settings::Instance->RightDashOnly);
    this->AddMap(u"UP", Settings::Instance->UpDashOnly);
    this->AddMap(u"DOWN", Settings::Instance->DownDashOnly);
    this->OnESC = (this->OnCancel = std::bind(&KeyboardConfigUI::_anonymous_method_1, this, System::MakeSharedPtr(this)));
    this->MinWidth = 600.f;
    this->Position.Y = Celeste::TextMenu::get_ScrollTargetY();
    this->Alpha = 0.f;
}

void KeyboardConfigUI::AddMap(System::String label, System::SharedPtr<Monocle::Binding> binding)
{
    System::Details::LambdaCaptureHolder<System::SharedPtr<Binding>> _lch_binding = binding;
    System::SharedPtr<Binding>& _binding = _lch_binding.GetCapture();
    System::Details::LambdaCaptureHolder<System::String> _lch_txt = Dialog::Clean(System::String(u"KEY_CONFIG_") + label, nullptr);
    System::String &txt = _lch_txt.GetCapture();
    auto self = System::SharedPtr<KeyboardConfigUI>(this);
    Celeste::TextMenu::Add(System::MakeObject<TextMenu::Setting>(txt, binding, false)->Pressed(static_cast<System::Action<>>(static_cast<std::function<void()>>([_lch_txt, &txt, _lch_binding, &_binding, self]() -> void
    {
        self->remappingText = txt;
        self->Remap(_binding);
    })).template AddHeldVariable<System::Action<>>("txt", txt).template AddHeldVariable<System::Action<>>("_binding", _binding).template AddHeldVariable<System::Action<>>("self", self))->AltPressed(static_cast<System::Action<>>(static_cast<std::function<void()>>([_lch_binding, &_binding, self]() -> void
    {
        self->Clear(_binding);
    })).template AddHeldVariable<System::Action<>>("_binding", _binding).template AddHeldVariable<System::Action<>>("self", self)));
}

void KeyboardConfigUI::Remap(System::SharedPtr<Monocle::Binding> binding)
{
    this->remapping = true;
    this->remappingBinding = binding;
    this->timeout = 5.f;
    this->Focused = false;
}

void KeyboardConfigUI::AddRemap(Microsoft::Xna::Framework::Input::Keys key)
{
    while (this->remappingBinding->Keyboard->get_Count() >= Input::MaxBindings)
    {
        this->remappingBinding->Keyboard->RemoveAt(0);
    }
    this->remapping = false;
    this->inputDelay = 0.25f;
    if (!this->remappingBinding->Add(System::MakeArray<Microsoft::Xna::Framework::Input::Keys>({key})))
    {
        Audio::Play(u"event:/ui/main/button_invalid");
    }
    Input::Initialize();
}

void KeyboardConfigUI::Clear(System::SharedPtr<Monocle::Binding> binding)
{
    if (!binding->ClearKeyboard())
    {
        Audio::Play(u"event:/ui/main/button_invalid");
    }
}

void KeyboardConfigUI::Update()
{
    if (this->resetHeld)
    {
        this->resetDelay += Engine::get_DeltaTime();
        this->resetTime += Engine::get_DeltaTime();
        if (this->resetTime > 1.5f)
        {
            this->resetDelay = 0.f;
            this->resetHeld = false;
            Settings::Instance->SetDefaultKeyboardControls(true);
            Input::Initialize();
            Audio::Play(u"event:/ui/main/button_select");
        }
        if (!Input::MenuConfirm->get_Check() && this->resetDelay > 0.3f)
        {
            Audio::Play(u"event:/ui/main/button_invalid");
            this->resetHeld = false;
        }
        if (this->resetHeld)
        {
            return;
        }
    }
    Celeste::TextMenu::Update();
    this->Focused = (!this->closing && this->inputDelay <= 0.f && !this->remapping);
    if (!this->closing && Input::MenuCancel->get_Pressed() && !this->remapping)
    {
        this->OnCancel();
    }
    if (this->inputDelay > 0.f && !this->remapping)
    {
        this->inputDelay -= Engine::get_RawDeltaTime();
    }
    this->remappingEase = Calc::Approach(this->remappingEase, (float)(this->remapping ? 1 : 0), Engine::get_RawDeltaTime() * 4.f);
    if (this->remappingEase >= 0.25f && this->remapping)
    {
        if (Input::ESC->get_Pressed() || this->timeout <= 0.f)
        {
            this->remapping = false;
            this->Focused = true;
        }
        else
        {
            System::ArrayPtr<Microsoft::Xna::Framework::Input::Keys> pressedKeys = MInput::get_Keyboard()->CurrentState.GetPressedKeys();
            if (pressedKeys != nullptr && pressedKeys->get_Length() != 0 && MInput::get_Keyboard()->Pressed(pressedKeys[pressedKeys->get_Length() - 1]))
            {
                this->AddRemap(pressedKeys[pressedKeys->get_Length() - 1]);
            }
        }
        this->timeout -= Engine::get_RawDeltaTime();
    }
    this->closingDelay -= Engine::get_RawDeltaTime();
    this->Alpha = Calc::Approach(this->Alpha, (float)((this->closing && this->closingDelay <= 0.f) ? 0 : 1), Engine::get_RawDeltaTime() * 8.f);
    if (this->closing && this->Alpha <= 0.f)
    {
        Celeste::TextMenu::Close();
    }
}

void KeyboardConfigUI::Render()
{
    Draw::Rect(-10.f, -10.f, 1940.f, 1100.f, Microsoft::Xna::Framework::Color::get_Black() * Ease::CubeOut(this->Alpha));
    Microsoft::Xna::Framework::Vector2 value = Microsoft::Xna::Framework::Vector2(1920.f, 1080.f) * 0.5f;
    Celeste::TextMenu::Render();
    if (this->remappingEase > 0.f)
    {
        Draw::Rect(-10.f, -10.f, 1940.f, 1100.f, Microsoft::Xna::Framework::Color::get_Black() * 0.95f * Ease::CubeInOut(this->remappingEase));
        ActiveFont::Draw(Dialog::Get(u"KEY_CONFIG_CHANGING", nullptr), value + Microsoft::Xna::Framework::Vector2(0.f, -8.f), Microsoft::Xna::Framework::Vector2(0.5f, 1.f), Microsoft::Xna::Framework::Vector2::get_One() * 0.7f, Microsoft::Xna::Framework::Color::get_LightGray() * Ease::CubeIn(this->remappingEase));
        ActiveFont::Draw(this->remappingText, value + Microsoft::Xna::Framework::Vector2(0.f, 8.f), Microsoft::Xna::Framework::Vector2(0.5f, 0.f), Microsoft::Xna::Framework::Vector2::get_One() * 2.f, Microsoft::Xna::Framework::Color::get_White() * Ease::CubeIn(this->remappingEase));
    }
    if (this->resetHeld)
    {
        float scale = Ease::CubeInOut(Calc::Min(System::MakeArray<float>({1.f, this->resetDelay / 0.2f})));
        float num = Ease::SineOut(Calc::Min(System::MakeArray<float>({1.f, this->resetTime / 1.5f})));
        Draw::Rect(-10.f, -10.f, 1940.f, 1100.f, Microsoft::Xna::Framework::Color::get_Black() * 0.95f * scale);
        float num2 = 480.f;
        float x = (1920.f - num2) / 2.f;
        Draw::Rect(x, 530.f, num2, 20.f, Microsoft::Xna::Framework::Color::get_White() * 0.25f * scale);
        Draw::Rect(x, 530.f, num2 * num, 20.f, Microsoft::Xna::Framework::Color::get_White() * scale);
    }
}

KeyboardConfigUI::~KeyboardConfigUI()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void KeyboardConfigUI::GetSharedMembers(System::Object::shared_members_type& result) const
{
    TextMenu::GetSharedMembers(result);
    
    result.Add("Celeste::KeyboardConfigUI::remappingBinding", this->remappingBinding);
}
#endif

} // namespace Celeste
