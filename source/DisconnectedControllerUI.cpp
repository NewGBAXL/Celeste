#include "DisconnectedControllerUI.h"

#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/action.h>

#include "OverworldLoader.h"
#include "Overworld.h"
#include "OuiTitleScreen.h"
#include "Oui.h"
#include "Monocle/VirtualButton.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/MInput.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Calc.h"
#include "Language.h"
#include "Input.h"
#include "GameLoader.h"
#include "Dialog.h"
#include "Celeste.h"
#include "ActiveFont.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(101131092u, ::Celeste::DisconnectedControllerUI, ThisTypeBaseTypesInfo);

DisconnectedControllerUI::DisconnectedControllerUI() : fade(0), closing(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Celeste::Celeste::DisconnectUI = System::MakeSharedPtr(this);
    Engine::OverloadGameLoop = System::Delegate<void()>(&DisconnectedControllerUI::Update, this);
}

void DisconnectedControllerUI::OnClose()
{
    Celeste::Celeste::DisconnectUI.reset();
    Engine::OverloadGameLoop = nullptr;
}

void DisconnectedControllerUI::Update()
{
    bool disabled = MInput::Disabled;
    MInput::Disabled = false;
    this->fade = Calc::Approach(this->fade, (float)(this->closing ? 0 : 1), Engine::get_DeltaTime() * 8.f);
    if (!this->closing)
    {
        int32_t gamepad = -1;
        if (Input::AnyGamepadConfirmPressed(gamepad))
        {
            Input::set_Gamepad(gamepad);
            this->closing = true;
        }
    }
    else if (this->fade <= 0.f)
    {
        this->OnClose();
    }
    MInput::Disabled = disabled;
}

void DisconnectedControllerUI::Render()
{
    Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend, Microsoft::Xna::Framework::Graphics::SamplerState::LinearClamp, Microsoft::Xna::Framework::Graphics::DepthStencilState::Default, Microsoft::Xna::Framework::Graphics::RasterizerState::CullNone, nullptr, Engine::ScreenMatrix);
    Draw::Rect(-10.f, -10.f, 1940.f, 1100.f, Microsoft::Xna::Framework::Color::get_Black() * this->fade * 0.8f);
    ActiveFont::DrawOutline(Dialog::Clean(u"XB1_RECONNECT_CONTROLLER", nullptr), Celeste::Celeste::get_TargetCenter(), Microsoft::Xna::Framework::Vector2(0.5f, 0.5f), Microsoft::Xna::Framework::Vector2::get_One(), Microsoft::Xna::Framework::Color::get_White() * this->fade, 2.f, Microsoft::Xna::Framework::Color::get_Black() * this->fade * this->fade);
    Input::GuiButton(Input::MenuConfirm, Celeste::Input::PrefixMode::Latest, u"controls/keyboard/oemquestion")->DrawCentered(Celeste::Celeste::get_TargetCenter() + Microsoft::Xna::Framework::Vector2(0.f, 128.f), Microsoft::Xna::Framework::Color::get_White() * this->fade);
    Draw::get_SpriteBatch()->End();
}

bool DisconnectedControllerUI::IsGamepadConnected()
{
    int32_t gamepad = Input::get_Gamepad();
    return MInput::get_GamePads()[gamepad]->Attached;
}

bool DisconnectedControllerUI::RequiresGamepad()
{
    if (Engine::get_Scene() == nullptr || System::ObjectExt::Is<GameLoader>(Engine::get_Scene()) || System::ObjectExt::Is<OverworldLoader>(Engine::get_Scene()))
    {
        return false;
    }
    System::SharedPtr<Overworld> overworld = System::AsCast<Celeste::Overworld>(Engine::get_Scene());
    return overworld == nullptr || !(System::ObjectExt::Is<OuiTitleScreen>(overworld->Current));
}

void DisconnectedControllerUI::CheckGamepadDisconnect()
{
    if (Celeste::Celeste::DisconnectUI != nullptr)
    {
        return;
    }
    if (!DisconnectedControllerUI::RequiresGamepad())
    {
        return;
    }
    if (DisconnectedControllerUI::IsGamepadConnected())
    {
        return;
    }
    System::MakeObject<DisconnectedControllerUI>();
}

DisconnectedControllerUI::~DisconnectedControllerUI()
{
}

} // namespace Celeste
