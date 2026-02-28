#include "ButtonConfigUI.h"

#include <system/scope_guard.h>
#include <system/details/lambda_capture_holder.h>
#include <system/collections/list.h>
#include <system/array.h>
#include <system/action.h>
#include <functional>
#include <cstdint>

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

RTTI_INFO_IMPL_HASH(886656273u, ::Celeste::ButtonConfigUI, ThisTypeBaseTypesInfo);

System::String ButtonConfigUI::StadiaControllerDisclaimer = u"No endorsement or affiliation is intended between Stadia and the manufacturers\nof non-Stadia controllers or consoles. STADIA, the Stadia beacon, Google, and related\nmarks and logos are trademarks of Google LLC. All other trademarks are the\nproperty of their respective owners.";

void ButtonConfigUI::_anonymous_method_0(System::SharedPtr<ButtonConfigUI> self)
{
    this->resetHeld = true;
    this->resetTime = 0.f;
    this->resetDelay = 0.f;
}

void ButtonConfigUI::_anonymous_method_1(System::SharedPtr<ButtonConfigUI> self)
{
    MenuOptions::UpdateCrouchDashModeVisibility();
    this->Focused = false;
    this->closing = true;
}

ButtonConfigUI::ButtonConfigUI() : remapping(false), remappingEase(0), inputDelay(0), timeout(0), closing(false)
    , closingDelay(0), waitingForController(false), resetHeld(false), resetTime(0), resetDelay(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->all = [&]{ Microsoft::Xna::Framework::Input::Buttons init_0[] = {Microsoft::Xna::Framework::Input::Buttons::A, Microsoft::Xna::Framework::Input::Buttons::B, Microsoft::Xna::Framework::Input::Buttons::X, Microsoft::Xna::Framework::Input::Buttons::Y, Microsoft::Xna::Framework::Input::Buttons::LeftShoulder, Microsoft::Xna::Framework::Input::Buttons::RightShoulder, Microsoft::Xna::Framework::Input::Buttons::LeftTrigger, Microsoft::Xna::Framework::Input::Buttons::RightTrigger}; auto list_0 = System::MakeObject<System::Collections::Generic::List<Microsoft::Xna::Framework::Input::Buttons>>(); list_0->AddInitializer(8, init_0); return list_0; }();
    
    Celeste::TextMenu::Add(System::MakeObject<TextMenu::Header>(Dialog::Clean(u"BTN_CONFIG_TITLE", nullptr)));
    Celeste::TextMenu::Add(System::MakeObject<InputMappingInfo>(true));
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
    Celeste::TextMenu::Add([&]{ auto tmp_1 = System::MakeObject<TextMenu::Button>(Dialog::Clean(u"KEY_CONFIG_RESET", nullptr)); tmp_1->IncludeWidthInMeasurement = false; tmp_1->AlwaysCenter = true; tmp_1->OnPressed = std::bind(&ButtonConfigUI::_anonymous_method_0, this, System::MakeSharedPtr(this)); tmp_1->ConfirmSfx = u"event:/ui/main/button_lowkey"; return tmp_1; }());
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
    this->OnESC = (this->OnCancel = std::bind(&ButtonConfigUI::_anonymous_method_1, this, System::MakeSharedPtr(this)));
    this->MinWidth = 600.f;
    this->Position.Y = Celeste::TextMenu::get_ScrollTargetY();
    this->Alpha = 0.f;
}

void ButtonConfigUI::AddMap(System::String label, System::SharedPtr<Monocle::Binding> binding)
{
    System::Details::LambdaCaptureHolder<System::SharedPtr<Binding>> _lch_binding = binding;
    System::SharedPtr<Binding>& _binding = _lch_binding.GetCapture();
    System::Details::LambdaCaptureHolder<System::String> _lch_txt = Dialog::Clean(System::String(u"KEY_CONFIG_") + label, nullptr);
    System::String &txt = _lch_txt.GetCapture();
    auto self = System::SharedPtr<ButtonConfigUI>(this);
    Celeste::TextMenu::Add(System::MakeObject<TextMenu::Setting>(txt, binding, true)->Pressed(static_cast<System::Action<>>(static_cast<std::function<void()>>([_lch_txt, &txt, _lch_binding, &_binding, self]() -> void
    {
        self->remappingText = txt;
        self->Remap(_binding);
    })).template AddHeldVariable<System::Action<>>("txt", txt).template AddHeldVariable<System::Action<>>("_binding", _binding).template AddHeldVariable<System::Action<>>("self", self))->AltPressed(static_cast<System::Action<>>(static_cast<std::function<void()>>([_lch_binding, &_binding, self]() -> void
    {
        self->Clear(_binding);
    })).template AddHeldVariable<System::Action<>>("_binding", _binding).template AddHeldVariable<System::Action<>>("self", self)));
}

void ButtonConfigUI::Remap(System::SharedPtr<Monocle::Binding> binding)
{
    if (Input::GuiInputController(Celeste::Input::PrefixMode::Latest))
    {
        this->remapping = true;
        this->remappingBinding = binding;
        this->timeout = 5.f;
        this->Focused = false;
    }
}

void ButtonConfigUI::AddRemap(Microsoft::Xna::Framework::Input::Buttons btn)
{
    while (this->remappingBinding->Controller->get_Count() >= Input::MaxBindings)
    {
        this->remappingBinding->Controller->RemoveAt(0);
    }
    this->remapping = false;
    this->inputDelay = 0.25f;
    if (!this->remappingBinding->Add(System::MakeArray<Microsoft::Xna::Framework::Input::Buttons>({btn})))
    {
        Audio::Play(u"event:/ui/main/button_invalid");
    }
    Input::Initialize();
}

void ButtonConfigUI::Clear(System::SharedPtr<Monocle::Binding> binding)
{
    if (!binding->ClearGamepad())
    {
        Audio::Play(u"event:/ui/main/button_invalid");
    }
}

void ButtonConfigUI::Update()
{
    if (this->resetHeld)
    {
        this->resetDelay += Engine::get_DeltaTime();
        this->resetTime += Engine::get_DeltaTime();
        if (this->resetTime > 1.5f)
        {
            this->resetDelay = 0.f;
            this->resetHeld = false;
            Settings::Instance->SetDefaultButtonControls(true);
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
    this->Focused = (!this->closing && this->inputDelay <= 0.f && !this->waitingForController && !this->remapping);
    if (!this->closing)
    {
        if (!MInput::get_GamePads()[Input::get_Gamepad()]->Attached)
        {
            this->waitingForController = true;
        }
        else if (this->waitingForController)
        {
            this->waitingForController = false;
        }
        if (Input::MenuCancel->get_Pressed() && !this->remapping)
        {
            this->OnCancel();
        }
    }
    if (this->inputDelay > 0.f && !this->remapping)
    {
        this->inputDelay -= Engine::get_RawDeltaTime();
    }
    this->remappingEase = Calc::Approach(this->remappingEase, (float)(this->remapping ? 1 : 0), Engine::get_RawDeltaTime() * 4.f);
    if (this->remappingEase >= 0.25f && this->remapping)
    {
        if (Input::ESC->get_Pressed() || this->timeout <= 0.f || !Input::GuiInputController(Celeste::Input::PrefixMode::Latest))
        {
            this->remapping = false;
            this->Focused = true;
        }
        else
        {
            System::SharedPtr<MInput::GamePadData> gamePadData = MInput::get_GamePads()[Input::get_Gamepad()];
            float num = 0.25f;
            if (gamePadData->LeftStickLeftPressed(num))
            {
                this->AddRemap(Microsoft::Xna::Framework::Input::Buttons::LeftThumbstickLeft);
            }
            else if (gamePadData->LeftStickRightPressed(num))
            {
                this->AddRemap(Microsoft::Xna::Framework::Input::Buttons::LeftThumbstickRight);
            }
            else if (gamePadData->LeftStickUpPressed(num))
            {
                this->AddRemap(Microsoft::Xna::Framework::Input::Buttons::LeftThumbstickUp);
            }
            else if (gamePadData->LeftStickDownPressed(num))
            {
                this->AddRemap(Microsoft::Xna::Framework::Input::Buttons::LeftThumbstickDown);
            }
            else if (gamePadData->RightStickLeftPressed(num))
            {
                this->AddRemap(Microsoft::Xna::Framework::Input::Buttons::RightThumbstickLeft);
            }
            else if (gamePadData->RightStickRightPressed(num))
            {
                this->AddRemap(Microsoft::Xna::Framework::Input::Buttons::RightThumbstickRight);
            }
            else if (gamePadData->RightStickDownPressed(num))
            {
                this->AddRemap(Microsoft::Xna::Framework::Input::Buttons::RightThumbstickDown);
            }
            else if (gamePadData->RightStickUpPressed(num))
            {
                this->AddRemap(Microsoft::Xna::Framework::Input::Buttons::RightThumbstickUp);
            }
            else if (gamePadData->LeftTriggerPressed(num))
            {
                this->AddRemap(Microsoft::Xna::Framework::Input::Buttons::LeftTrigger);
            }
            else if (gamePadData->RightTriggerPressed(num))
            {
                this->AddRemap(Microsoft::Xna::Framework::Input::Buttons::RightTrigger);
            }
            else if (gamePadData->Pressed(Microsoft::Xna::Framework::Input::Buttons::DPadLeft))
            {
                this->AddRemap(Microsoft::Xna::Framework::Input::Buttons::DPadLeft);
            }
            else if (gamePadData->Pressed(Microsoft::Xna::Framework::Input::Buttons::DPadRight))
            {
                this->AddRemap(Microsoft::Xna::Framework::Input::Buttons::DPadRight);
            }
            else if (gamePadData->Pressed(Microsoft::Xna::Framework::Input::Buttons::DPadUp))
            {
                this->AddRemap(Microsoft::Xna::Framework::Input::Buttons::DPadUp);
            }
            else if (gamePadData->Pressed(Microsoft::Xna::Framework::Input::Buttons::DPadDown))
            {
                this->AddRemap(Microsoft::Xna::Framework::Input::Buttons::DPadDown);
            }
            else if (gamePadData->Pressed(Microsoft::Xna::Framework::Input::Buttons::A))
            {
                this->AddRemap(Microsoft::Xna::Framework::Input::Buttons::A);
            }
            else if (gamePadData->Pressed(Microsoft::Xna::Framework::Input::Buttons::B))
            {
                this->AddRemap(Microsoft::Xna::Framework::Input::Buttons::B);
            }
            else if (gamePadData->Pressed(Microsoft::Xna::Framework::Input::Buttons::X))
            {
                this->AddRemap(Microsoft::Xna::Framework::Input::Buttons::X);
            }
            else if (gamePadData->Pressed(Microsoft::Xna::Framework::Input::Buttons::Y))
            {
                this->AddRemap(Microsoft::Xna::Framework::Input::Buttons::Y);
            }
            else if (gamePadData->Pressed(Microsoft::Xna::Framework::Input::Buttons::Start))
            {
                this->AddRemap(Microsoft::Xna::Framework::Input::Buttons::Start);
            }
            else if (gamePadData->Pressed(Microsoft::Xna::Framework::Input::Buttons::Back))
            {
                this->AddRemap(Microsoft::Xna::Framework::Input::Buttons::Back);
            }
            else if (gamePadData->Pressed(Microsoft::Xna::Framework::Input::Buttons::LeftShoulder))
            {
                this->AddRemap(Microsoft::Xna::Framework::Input::Buttons::LeftShoulder);
            }
            else if (gamePadData->Pressed(Microsoft::Xna::Framework::Input::Buttons::RightShoulder))
            {
                this->AddRemap(Microsoft::Xna::Framework::Input::Buttons::RightShoulder);
            }
            else if (gamePadData->Pressed(Microsoft::Xna::Framework::Input::Buttons::LeftStick))
            {
                this->AddRemap(Microsoft::Xna::Framework::Input::Buttons::LeftStick);
            }
            else if (gamePadData->Pressed(Microsoft::Xna::Framework::Input::Buttons::RightStick))
            {
                this->AddRemap(Microsoft::Xna::Framework::Input::Buttons::RightStick);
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

void ButtonConfigUI::Render()
{
    Draw::Rect(-10.f, -10.f, 1940.f, 1100.f, Microsoft::Xna::Framework::Color::get_Black() * Ease::CubeOut(this->Alpha));
    Microsoft::Xna::Framework::Vector2 vector = Microsoft::Xna::Framework::Vector2(1920.f, 1080.f) * 0.5f;
    if (MInput::get_GamePads()[Input::get_Gamepad()]->Attached)
    {
        Celeste::TextMenu::Render();
        if (this->remappingEase > 0.f)
        {
            Draw::Rect(-10.f, -10.f, 1940.f, 1100.f, Microsoft::Xna::Framework::Color::get_Black() * 0.95f * Ease::CubeInOut(this->remappingEase));
            ActiveFont::Draw(Dialog::Get(u"BTN_CONFIG_CHANGING", nullptr), vector + Microsoft::Xna::Framework::Vector2(0.f, -8.f), Microsoft::Xna::Framework::Vector2(0.5f, 1.f), Microsoft::Xna::Framework::Vector2::get_One() * 0.7f, Microsoft::Xna::Framework::Color::get_LightGray() * Ease::CubeIn(this->remappingEase));
            ActiveFont::Draw(this->remappingText, vector + Microsoft::Xna::Framework::Vector2(0.f, 8.f), Microsoft::Xna::Framework::Vector2(0.5f, 0.f), Microsoft::Xna::Framework::Vector2::get_One() * 2.f, Microsoft::Xna::Framework::Color::get_White() * Ease::CubeIn(this->remappingEase));
        }
    }
    else
    {
        ActiveFont::Draw(Dialog::Clean(u"BTN_CONFIG_NOCONTROLLER", nullptr), vector, Microsoft::Xna::Framework::Vector2(0.5f, 0.5f), Microsoft::Xna::Framework::Vector2::get_One(), Microsoft::Xna::Framework::Color::get_White() * Ease::CubeOut(this->Alpha));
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

ButtonConfigUI::~ButtonConfigUI()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void ButtonConfigUI::GetSharedMembers(System::Object::shared_members_type& result) const
{
    TextMenu::GetSharedMembers(result);
    
    result.Add("Celeste::ButtonConfigUI::remappingBinding", this->remappingBinding);
    result.Add("Celeste::ButtonConfigUI::all", this->all);
}
#endif

} // namespace Celeste
