#include "AreaComplete.h"

#include <xml/xml_element.h>
#include <system/version.h>
#include <system/timespan.h>
#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/nullable.h>
#include <system/math.h>
#include <system/details/lambda_capture_holder.h>
#include <system/action.h>
#include <functional>
#include <cstdint>

#include "SpeedrunType.h"
#include "SpeedrunTimerDisplay.h"
#include "Settings.h"
#include "Session.h"
#include "ScreenWipe.h"
#include "SaveData.h"
#include "Player.h"
#include "OverworldLoader.h"
#include "Overworld.h"
#include "Monocle/VirtualButton.h"
#include "Monocle/RendererList.h"
#include "Monocle/MTexture.h"
#include "Monocle/MInput.h"
#include "Monocle/EntityList.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "LevelLoader.h"
#include "LevelExit.h"
#include "Level.h"
#include "Language.h"
#include "Input.h"
#include "HiresSnow.h"
#include "GFX.h"
#include "FadeWipe.h"
#include "Dialog.h"
#include "CS07_Credits.h"
#include "CompleteRenderer.h"
#include "Celeste.h"
#include "AudioTrackState.h"
#include "AudioState.h"
#include "AreaMode.h"
#include "AreaKey.h"
#include "AreaCompleteTitle.h"
#include "ActiveFont.h"
#include "Achievements.h"
#include "Achievement.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2484282895u, ::Celeste::AreaComplete, ThisTypeBaseTypesInfo);

void AreaComplete::_anonymous_method_0(System::SharedPtr<AreaComplete> self)
{
    this->finishedSlide = true;
}

void AreaComplete::_anonymous_method_1(System::SharedPtr<AreaComplete> self, Microsoft::Xna::Framework::Vector2 v)
{
    this->title->DrawLineUI();
}

AreaComplete::AreaComplete(System::SharedPtr<Celeste::Session> session, System::SharedPtr<System::Xml::XmlElement> xml, System::SharedPtr<Monocle::Atlas> atlas, System::SharedPtr<HiresSnow> snow)
    : finishedSlide(false), canConfirm(true), speedrunTimerDelay(1.1f), speedrunTimerEase(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->chapterSpeedrunText = Dialog::Get(u"OPTIONS_SPEEDRUN_CHAPTER", nullptr) + u":";
    
    this->Session = session;
    this->version = System::ObjectExt::ToString(Celeste::Celeste::Instance->Version);
    if (session->Area.ID != 7)
    {
        System::String text = Dialog::Clean(System::String(u"areacomplete_") + System::ObjectExt::ToString(session->Area.Mode) + (session->get_FullClear() ? System::String(u"_fullclear") : System::String(u"")), nullptr);
        Microsoft::Xna::Framework::Vector2 origin(960.f, 200.f);
        float scale = System::Math::Min(1600.f / ActiveFont::Measure(text).X, 3.f);
        this->title = System::MakeObject<AreaCompleteTitle>(origin, text, scale, false);
    }
    Monocle::Scene::Add(this->complete = System::MakeObject<CompleteRenderer>(xml, atlas, 1.f, static_cast<System::Action<>>(std::bind(&AreaComplete::_anonymous_method_0, this, System::MakeSharedPtr(this)))));
    if (this->title != nullptr)
    {
        this->complete->RenderUI = std::bind(&AreaComplete::_anonymous_method_1, this, System::MakeSharedPtr(this), std::placeholders::_1);
    }
    this->complete->RenderPostUI = System::Delegate<void()>(&AreaComplete::RenderUI, this);
    this->speedrunTimerChapterString = Calc::ShortGameplayFormat(System::TimeSpan::FromTicks(this->Session->Time));
    this->speedrunTimerFileString = Dialog::FileTime(SaveData::Instance->Time);
    SpeedrunTimerDisplay::CalculateBaseSizes();
    this->snow = snow;
    Monocle::Scene::Add(snow);
    Monocle::Scene::get_RendererList()->UpdateLists();
    AreaKey area = session->Area;
    if (area.Mode == Celeste::AreaMode::Normal)
    {
        if (area.ID == 1)
        {
            Achievements::Register(Celeste::Achievement::CH1);
            return;
        }
        if (area.ID == 2)
        {
            Achievements::Register(Celeste::Achievement::CH2);
            return;
        }
        if (area.ID == 3)
        {
            Achievements::Register(Celeste::Achievement::CH3);
            return;
        }
        if (area.ID == 4)
        {
            Achievements::Register(Celeste::Achievement::CH4);
            return;
        }
        if (area.ID == 5)
        {
            Achievements::Register(Celeste::Achievement::CH5);
            return;
        }
        if (area.ID == 6)
        {
            Achievements::Register(Celeste::Achievement::CH6);
            return;
        }
        if (area.ID == 7)
        {
            Achievements::Register(Celeste::Achievement::CH7);
        }
    }
}

void AreaComplete::End()
{
    Monocle::Scene::End();
    this->complete->Dispose();
}

void AreaComplete::_anonymous_method_2(System::SharedPtr<AreaComplete> self)
{
    this->Session->RespawnPoint.reset();
    this->Session->FirstLevel = false;
    this->Session->Level = u"credits-summit";
    this->Session->Audio->Music->set_Event(u"event:/music/lvl8/main");
    this->Session->Audio->Apply(false);
    Engine::set_Scene([&]{ auto tmp_0 = System::MakeObject<LevelLoader>(this->Session, nullptr); tmp_0->PlayerIntroTypeOverride = System::Nullable<Player::IntroTypes>(Celeste::Player::IntroTypes::None); tmp_0->set_Level({System::MakeObject<CS07_Credits>()}); return tmp_0; }());
}

void AreaComplete::Update()
{
    Monocle::Scene::Update();
    if (Input::MenuConfirm->get_Pressed() && this->finishedSlide && this->canConfirm)
    {
        this->canConfirm = false;
        if (this->Session->Area.ID == 7 && this->Session->Area.Mode == Celeste::AreaMode::Normal)
        {
            System::MakeObject<FadeWipe>(System::MakeSharedPtr(this), false, static_cast<System::Action<>>(std::bind(&AreaComplete::_anonymous_method_2, this, System::MakeSharedPtr(this))));
        }
        else
        {
            System::Details::LambdaCaptureHolder<System::SharedPtr<HiresSnow>> _lch_outSnow = System::MakeObject<HiresSnow>(0.45f);
            System::SharedPtr<HiresSnow> &outSnow = _lch_outSnow.GetCapture();
            outSnow->Alpha = 0.f;
            outSnow->AttachAlphaTo = System::MakeObject<FadeWipe>(System::MakeSharedPtr(this), false, static_cast<System::Action<>>(static_cast<std::function<void()>>([_lch_outSnow, &outSnow]() -> void
            {
                Engine::set_Scene(System::MakeObject<OverworldLoader>(Celeste::Overworld::StartMode::AreaComplete, outSnow));
            })).template AddHeldVariable<System::Action<>>("outSnow", outSnow));
            Monocle::Scene::Add(outSnow);
        }
    }
    this->snow->Alpha = Calc::Approach(this->snow->Alpha, 0.f, Engine::get_DeltaTime() * 0.5f);
    this->snow->Direction.Y = Calc::Approach(this->snow->Direction.Y, 1.f, Engine::get_DeltaTime() * 24.f);
    this->speedrunTimerDelay -= Engine::get_DeltaTime();
    if (this->speedrunTimerDelay <= 0.f)
    {
        this->speedrunTimerEase = Calc::Approach(this->speedrunTimerEase, 1.f, Engine::get_DeltaTime() * 2.f);
    }
    if (this->title != nullptr)
    {
        this->title->Update();
    }
    if (Celeste::Celeste::PlayMode == Celeste::Celeste::PlayModes::Debug)
    {
        if (MInput::get_Keyboard()->Pressed(Microsoft::Xna::Framework::Input::Keys::F2))
        {
            Celeste::Celeste::ReloadAssets(false, true, false, nullptr);
            Engine::set_Scene(System::MakeObject<LevelExit>(Celeste::LevelExit::Mode::Completed, this->Session, nullptr));
            return;
        }
        if (MInput::get_Keyboard()->Pressed(Microsoft::Xna::Framework::Input::Keys::F3))
        {
            Celeste::Celeste::ReloadAssets(false, true, true, nullptr);
            Engine::set_Scene(System::MakeObject<LevelExit>(Celeste::LevelExit::Mode::Completed, this->Session, nullptr));
        }
    }
}

void AreaComplete::RenderUI()
{
    Monocle::Scene::get_Entities()->Render();
    AreaComplete::Info(this->speedrunTimerEase, this->speedrunTimerChapterString, this->speedrunTimerFileString, this->chapterSpeedrunText, this->version);
    if (this->complete->get_HasUI() && this->title != nullptr)
    {
        this->title->Render();
    }
}

void AreaComplete::Info(float ease, System::String speedrunTimerChapterString, System::String speedrunTimerFileString, System::String chapterSpeedrunText, System::String versionText)
{
    if (ease > 0.f && Settings::Instance->SpeedrunClock != Celeste::SpeedrunType::Off)
    {
        Microsoft::Xna::Framework::Vector2 vector(80.f - 300.f * (1.f - Ease::CubeOut(ease)), 1000.f);
        if (Settings::Instance->SpeedrunClock == Celeste::SpeedrunType::Chapter)
        {
            SpeedrunTimerDisplay::DrawTime(vector, speedrunTimerChapterString, 1.f, true, false, false, 1.f);
        }
        else
        {
            vector.Y -= 16.f;
            SpeedrunTimerDisplay::DrawTime(vector, speedrunTimerFileString, 1.f, true, false, false, 1.f);
            ActiveFont::DrawOutline(chapterSpeedrunText, vector + Microsoft::Xna::Framework::Vector2(0.f, 40.f), Microsoft::Xna::Framework::Vector2(0.f, 1.f), Microsoft::Xna::Framework::Vector2::get_One() * 0.6f, Microsoft::Xna::Framework::Color::get_White(), 2.f, Microsoft::Xna::Framework::Color::get_Black());
            SpeedrunTimerDisplay::DrawTime(vector + Microsoft::Xna::Framework::Vector2(ActiveFont::Measure(chapterSpeedrunText).X * 0.6f + 8.f, 40.f), speedrunTimerChapterString, 0.6f, true, false, false, 1.f);
        }
        AreaComplete::VersionNumberAndVariants(versionText, ease, 1.f);
    }
}

void AreaComplete::VersionNumberAndVariants(System::String version, float ease, float alpha)
{
    Microsoft::Xna::Framework::Vector2 vector(1820.f + 300.f * (1.f - Ease::CubeOut(ease)), 1020.f);
    if (SaveData::Instance->AssistMode || SaveData::Instance->VariantMode)
    {
        System::SharedPtr<MTexture> mtexture = GFX::Gui->idx_get(SaveData::Instance->AssistMode ? System::String(u"cs_assistmode") : System::String(u"cs_variantmode"));
        vector.Y -= 32.f;
        mtexture->DrawJustified(vector + Microsoft::Xna::Framework::Vector2(0.f, -8.f), Microsoft::Xna::Framework::Vector2(0.5f, 1.f), Microsoft::Xna::Framework::Color::get_White(), 0.6f);
        ActiveFont::DrawOutline(version, vector, Microsoft::Xna::Framework::Vector2(0.5f, 0.f), Microsoft::Xna::Framework::Vector2::get_One() * 0.5f, Microsoft::Xna::Framework::Color::get_White(), 2.f, Microsoft::Xna::Framework::Color::get_Black());
        return;
    }
    ActiveFont::DrawOutline(version, vector, Microsoft::Xna::Framework::Vector2(0.5f, 0.5f), Microsoft::Xna::Framework::Vector2::get_One() * 0.5f, Microsoft::Xna::Framework::Color::get_White(), 2.f, Microsoft::Xna::Framework::Color::get_Black());
}

AreaComplete::~AreaComplete()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void AreaComplete::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Scene::GetSharedMembers(result);
    
    result.Add("Celeste::AreaComplete::Session", this->Session);
    result.Add("Celeste::AreaComplete::snow", this->snow);
    result.Add("Celeste::AreaComplete::title", this->title);
    result.Add("Celeste::AreaComplete::complete", this->complete);
}
#endif

} // namespace Celeste
