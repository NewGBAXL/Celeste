#include "IntroVignette.h"

#include <system/scope_guard.h>
#include <system/primitive_types.h>
#include <system/object_ext.h>
#include <system/math.h>
#include <system/details/lambda_capture_holder.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator_ng.h>
#include <system/action.h>
#include <functional>

#include "TextMenu.h"
#include "Session.h"
#include "SaveData.h"
#include "OverworldLoader.h"
#include "Overworld.h"
#include "Monocle/VirtualButton.h"
#include "Monocle/RendererList.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "LevelLoader.h"
#include "Language.h"
#include "Input.h"
#include "HudRenderer.h"
#include "HiresSnow.h"
#include "FMOD/Studio/EventInstance.h"
#include "FadeWipe.h"
#include "Dialog.h"
#include "Celeste.h"
#include "AudioTrackState.h"
#include "AudioState.h"
#include "Audio.h"
#include "AreaStats.h"
#include "AreaModeStats.h"


using namespace FMOD::Studio;
using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1403901149u, ::Celeste::IntroVignette, ThisTypeBaseTypesInfo);

const float IntroVignette::SFXDuration = 18.683f;

bool IntroVignette::get_CanPause()
{
    return this->menu == nullptr;
}

IntroVignette::IntroVignette(System::SharedPtr<Session> session, System::SharedPtr<HiresSnow> snow /* = nullptr*/)
    : started(false), timer(0), fade(0), pauseFade(0), exiting(false), textStart(0), textAlpha(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->session = session;
    this->areaMusic = session->Audio->Music->get_Event();
    session->Audio->Music->set_Event(nullptr);
    session->Audio->Apply(false);
    this->sfx = Audio::Play(u"event:/game/00_prologue/intro_vignette");
    if (snow == nullptr)
    {
        this->fade = 1.f;
        snow = System::MakeObject<HiresSnow>(0.45f);
    }
    Monocle::Scene::Add(this->hud = System::MakeObject<HudRenderer>());
    Monocle::Scene::Add(this->snow = snow);
    Monocle::Scene::get_RendererList()->UpdateLists();
    this->text = FancyText::Parse(Dialog::Get(u"CH0_INTRO", nullptr), 960, 8, 0.f, nullptr, nullptr);
    this->textCoroutine = System::MakeObject<Coroutine>(this->TextSequence(), true);
}

System::SharedPtr<System::Collections::IEnumerator> IntroVignette::TextSequence()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 3f;
    
    while (this->textStart < this->text->get_Count())
    {
        this->textAlpha = 1.f;
        int32_t charactersOnPage = this->text->GetCharactersOnPage(this->textStart);
        float fadeTimePerCharacter = 1.f / (float)charactersOnPage;
        int32_t i = this->textStart;
        while (i < this->text->get_Count() && !(System::ObjectExt::Is<FancyText::NewPage>(this->text->idx_get(i))))
        {
            System::SharedPtr<FancyText::Char> c = System::AsCast<Celeste::FancyText::Char>(this->text->idx_get(i));
            if (c != nullptr)
            {
                while ((c->Fade += Engine::get_DeltaTime() / fadeTimePerCharacter) < 1.f)
                {
                    // CSPORTCPP: Unsupported statement type YieldReturnStatement
                    //yield return null;
                    
                }
                c->Fade = 1.f;
                c.reset();
            }
            int32_t num = i;
            i = num + 1;
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 2.5f;
        
        while (this->textAlpha > 0.f)
        {
            this->textAlpha -= 1.f * Engine::get_DeltaTime();
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
        this->textAlpha = 0.f;
        this->textStart = this->text->GetNextPageStart(this->textStart);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.5f;
        
    }
    this->textStart = std::numeric_limits<int32_t>::max();
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void IntroVignette::Update()
{
    if (this->menu == nullptr)
    {
        Monocle::Scene::Update();
        if (!this->exiting)
        {
            if (this->textCoroutine != nullptr && this->textCoroutine->Active)
            {
                this->textCoroutine->Update();
            }
            this->timer += Engine::get_DeltaTime();
            if (this->timer >= 18.683f && !this->started)
            {
                this->StartGame();
            }
            if (this->timer < 16.683f && this->menu == nullptr && (Input::Pause->get_Pressed() || Input::ESC->get_Pressed()))
            {
                Input::Pause->ConsumeBuffer();
                Input::ESC->ConsumeBuffer();
                this->OpenMenu();
            }
        }
    }
    else if (!this->exiting)
    {
        this->menu->Update();
    }
    this->pauseFade = Calc::Approach(this->pauseFade, (float)((this->menu != nullptr) ? 1 : 0), Engine::get_DeltaTime() * 8.f);
    this->hud->BackgroundFade = Calc::Approach(this->hud->BackgroundFade, (this->menu != nullptr) ? 0.6f : 0.f, Engine::get_DeltaTime() * 3.f);
    this->fade = Calc::Approach(this->fade, 0.f, Engine::get_DeltaTime());
}

void IntroVignette::OpenMenu()
{
    Audio::Play(u"event:/ui/game/pause");
    Audio::Pause(this->sfx);
    Monocle::Scene::Add(this->menu = System::MakeObject<TextMenu>());
    this->menu->Add(System::MakeObject<TextMenu::Button>(Dialog::Clean(u"intro_vignette_resume", nullptr))->Pressed(static_cast<System::Action<>>(System::Delegate<void()>(&IntroVignette::CloseMenu, this))));
    this->menu->Add(System::MakeObject<TextMenu::Button>(Dialog::Clean(u"intro_vignette_skip", nullptr))->Pressed(static_cast<System::Action<>>(System::Delegate<void()>(&IntroVignette::StartGame, this))));
    this->menu->Add(System::MakeObject<TextMenu::Button>(Dialog::Clean(u"intro_vignette_quit", nullptr))->Pressed(static_cast<System::Action<>>(System::Delegate<void()>(&IntroVignette::ReturnToMap, this))));
    this->menu->OnCancel = (this->menu->OnESC = (this->menu->OnPause = System::Delegate<void()>(&IntroVignette::CloseMenu, this)));
}

void IntroVignette::CloseMenu()
{
    Audio::Play(u"event:/ui/game/unpause");
    Audio::Resume(this->sfx);
    if (this->menu != nullptr)
    {
        this->menu->RemoveSelf();
    }
    this->menu.reset();
}

void IntroVignette::_anonymous_method_0(System::SharedPtr<IntroVignette> self)
{
    Engine::set_Scene(System::MakeObject<LevelLoader>(this->session, nullptr));
}

void IntroVignette::_anonymous_method_1(System::SharedPtr<IntroVignette> self, float f)
{
    this->textAlpha = System::Math::Min(this->textAlpha, 1.f - f);
}

void IntroVignette::StartGame()
{
    this->textCoroutine.reset();
    this->StopSfx();
    this->session->Audio->Music->set_Event(this->areaMusic);
    if (this->menu != nullptr)
    {
        this->menu->RemoveSelf();
        this->menu.reset();
    }
    System::MakeObject<FadeWipe>(System::MakeSharedPtr(this), false, static_cast<System::Action<>>(std::bind(&IntroVignette::_anonymous_method_0, this, System::MakeSharedPtr(this))))->OnUpdate = std::bind(&IntroVignette::_anonymous_method_1, this, System::MakeSharedPtr(this), std::placeholders::_1);
    this->started = true;
    this->exiting = true;
}

void IntroVignette::_anonymous_method_2(System::SharedPtr<IntroVignette> self, float f)
{
    this->textAlpha = System::Math::Min(this->textAlpha, 1.f - f);
}

void IntroVignette::ReturnToMap()
{
    this->StopSfx();
    this->menu->RemoveSelf();
    this->menu.reset();
    this->exiting = true;
    System::Details::LambdaCaptureHolder<bool> _lch_toAreaQuit = SaveData::Instance->Areas->idx_get(0)->Modes[0]->Completed && Celeste::Celeste::PlayMode != Celeste::Celeste::PlayModes::Event;
    bool &toAreaQuit = _lch_toAreaQuit.GetCapture();
    auto self = System::SharedPtr<IntroVignette>(this);
    System::MakeObject<FadeWipe>(System::MakeSharedPtr(this), false, static_cast<System::Action<>>(static_cast<std::function<void()>>([_lch_toAreaQuit, &toAreaQuit, self]() -> void
    {
        if (toAreaQuit)
        {
            Engine::set_Scene(System::MakeObject<OverworldLoader>(Celeste::Overworld::StartMode::AreaQuit, self->snow));
            return;
        }
        Engine::set_Scene(System::MakeObject<OverworldLoader>(Celeste::Overworld::StartMode::Titlescreen, self->snow));
    })).template AddHeldVariable<System::Action<>>("toAreaQuit", toAreaQuit).template AddHeldVariable<System::Action<>>("self", self))->OnUpdate = std::bind(&IntroVignette::_anonymous_method_2, this, System::MakeSharedPtr(this), std::placeholders::_1);
    Monocle::Scene::get_RendererList()->UpdateLists();
    Monocle::Scene::get_RendererList()->MoveToFront(this->snow);
}

void IntroVignette::StopSfx()
{
    Audio::Stop(this->sfx, false);
}

void IntroVignette::End()
{
    this->StopSfx();
    Monocle::Scene::End();
}

void IntroVignette::Render()
{
    Monocle::Scene::Render();
    if (this->fade > 0.f || this->textAlpha > 0.f)
    {
        Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend, Microsoft::Xna::Framework::Graphics::SamplerState::LinearClamp, nullptr, Microsoft::Xna::Framework::Graphics::RasterizerState::CullNone, nullptr, Engine::ScreenMatrix);
        if (this->fade > 0.f)
        {
            Draw::Rect(-1.f, -1.f, 1922.f, 1082.f, Microsoft::Xna::Framework::Color::get_Black() * this->fade);
        }
        if (this->textStart < this->text->Nodes->get_Count() && this->textAlpha > 0.f)
        {
            this->text->Draw(Microsoft::Xna::Framework::Vector2(1920.f, 1080.f) * 0.5f, Microsoft::Xna::Framework::Vector2(0.5f, 0.5f), Microsoft::Xna::Framework::Vector2::get_One(), this->textAlpha * (1.f - this->pauseFade), this->textStart, std::numeric_limits<int32_t>::max());
        }
        Draw::get_SpriteBatch()->End();
    }
}

IntroVignette::~IntroVignette()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void IntroVignette::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Scene::GetSharedMembers(result);
    
    result.Add("Celeste::IntroVignette::session", this->session);
    result.Add("Celeste::IntroVignette::sfx", this->sfx);
    result.Add("Celeste::IntroVignette::menu", this->menu);
    result.Add("Celeste::IntroVignette::hud", this->hud);
    result.Add("Celeste::IntroVignette::textCoroutine", this->textCoroutine);
    result.Add("Celeste::IntroVignette::text", this->text);
    result.Add("Celeste::IntroVignette::snow", this->snow);
}
#endif

} // namespace Celeste
