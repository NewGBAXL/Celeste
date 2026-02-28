#include "LevelExit.h"

#include <xml/xml_element.h>
#include <system/scope_guard.h>
#include <system/io/path.h>
#include <system/collections/ienumerator_ng.h>
#include <system/action.h>

#include "UserIO.h"
#include "Stats.h"
#include "Session.h"
#include "SaveLoadIcon.h"
#include "RunThread.h"
#include "Player.h"
#include "OverworldLoader.h"
#include "Overworld.h"
#include "Monocle/RendererList.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "LevelLoader.h"
#include "HudRenderer.h"
#include "HiresSnow.h"
#include "FadeWipe.h"
#include "AudioTrackState.h"
#include "AudioState.h"
#include "Audio.h"
#include "AreaMode.h"
#include "AreaKey.h"
#include "AreaData.h"
#include "AreaComplete.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(386230681u, ::Celeste::LevelExit, ThisTypeBaseTypesInfo);

const float LevelExit::MinTimeForCompleteScreen = 3.3f;

LevelExit::LevelExit(LevelExit::Mode mode, System::SharedPtr<Session> session, System::SharedPtr<HiresSnow> snow /* = nullptr*/)
    : mode(((Celeste::LevelExit::Mode)0)), timer(0), completeLoaded(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Scene::Add(System::MakeObject<HudRenderer>());
    this->session = session;
    this->mode = mode;
    this->snow = snow;
}

void LevelExit::Begin()
{
    Monocle::Scene::Begin();
    if (this->mode != Celeste::LevelExit::Mode::GoldenBerryRestart)
    {
        SaveLoadIcon::Show(System::MakeSharedPtr(this));
    }
    bool flag = this->snow == nullptr;
    if (flag)
    {
        this->snow = System::MakeObject<HiresSnow>(0.45f);
    }
    if (this->mode == Celeste::LevelExit::Mode::Completed)
    {
        this->snow->Direction = Microsoft::Xna::Framework::Vector2(0.f, 16.f);
        if (flag)
        {
            this->snow->Reset();
        }
        RunThread::Start(static_cast<System::Action<>>(System::Delegate<void()>(&LevelExit::LoadCompleteThread, this)), u"COMPLETE_LEVEL", false);
        if (this->session->Area.Mode != Celeste::AreaMode::Normal)
        {
            Audio::SetMusic(u"event:/music/menu/complete_bside", true, true);
        }
        else if (this->session->Area.ID == 7)
        {
            Audio::SetMusic(u"event:/music/menu/complete_summit", true, true);
        }
        else
        {
            Audio::SetMusic(u"event:/music/menu/complete_area", true, true);
        }
        Audio::SetAmbience(nullptr, true);
    }
    if (this->mode == Celeste::LevelExit::Mode::GiveUp)
    {
        this->overworldLoader = System::MakeObject<OverworldLoader>(Celeste::Overworld::StartMode::AreaQuit, this->snow);
    }
    else if (this->mode == Celeste::LevelExit::Mode::SaveAndQuit)
    {
        this->overworldLoader = System::MakeObject<OverworldLoader>(Celeste::Overworld::StartMode::MainMenu, this->snow);
    }
    else if (this->mode == Celeste::LevelExit::Mode::CompletedInterlude)
    {
        this->overworldLoader = System::MakeObject<OverworldLoader>(Celeste::Overworld::StartMode::AreaComplete, this->snow);
    }
    System::SharedPtr<Entity> entity;
    Monocle::Scene::Add(entity = System::MakeObject<Entity>());
    entity->Add(System::MakeObject<Coroutine>(this->Routine(), true));
    if (this->mode != Celeste::LevelExit::Mode::Restart && this->mode != Celeste::LevelExit::Mode::GoldenBerryRestart)
    {
        Monocle::Scene::Add(this->snow);
        if (flag)
        {
            System::MakeObject<FadeWipe>(System::MakeSharedPtr(this), true, static_cast<System::Action<>>(nullptr));
        }
    }
    Stats::Store();
    Monocle::Scene::get_RendererList()->UpdateLists();
}

void LevelExit::LoadCompleteThread()
{
    this->completeXml = AreaData::Get(this->session)->get_CompleteScreenXml();
    if (this->completeXml != nullptr && Calc::HasAttr(this->completeXml, u"atlas"))
    {
        System::String path = System::IO::Path::Combine(u"Graphics", u"Atlases", Calc::Attr(this->completeXml, u"atlas"));
        this->completeAtlas = Atlas::FromAtlas(path, Monocle::Atlas::AtlasDataFormat::PackerNoAtlas);
    }
    this->completeLoaded = true;
}

System::SharedPtr<System::Collections::IEnumerator> LevelExit::Routine()
{
    if (this->mode != Celeste::LevelExit::Mode::GoldenBerryRestart)
    {
        UserIO::SaveHandler(true, true);
        while (UserIO::get_Saving())
        {
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
        if (this->mode == Celeste::LevelExit::Mode::Completed)
        {
            while (!this->completeLoaded)
            {
                // CSPORTCPP: Unsupported statement type YieldReturnStatement
                //yield return null;
                
            }
        }
        while (SaveLoadIcon::get_OnScreen())
        {
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
    }
    if (this->mode == Celeste::LevelExit::Mode::Completed)
    {
        while (this->timer < 3.3f)
        {
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
        Audio::SetMusicParam(u"end", 1.f);
        Engine::set_Scene(System::MakeObject<AreaComplete>(this->session, this->completeXml, this->completeAtlas, this->snow));
    }
    else if (this->mode == Celeste::LevelExit::Mode::GiveUp || this->mode == Celeste::LevelExit::Mode::SaveAndQuit || this->mode == Celeste::LevelExit::Mode::CompletedInterlude)
    {
        Engine::set_Scene(this->overworldLoader);
    }
    else if (this->mode == Celeste::LevelExit::Mode::Restart || this->mode == Celeste::LevelExit::Mode::GoldenBerryRestart)
    {
        System::SharedPtr<Session> session;
        if (this->mode == Celeste::LevelExit::Mode::GoldenBerryRestart)
        {
            if ((this->session->Audio->Music->get_Event() == u"event:/music/lvl7/main" || this->session->Audio->Music->get_Event() == u"event:/music/lvl7/final_ascent") && this->session->Audio->Music->get_Progress() > 0)
            {
                Audio::SetMusic(nullptr, true, true);
            }
            session = this->session->Restart(this->GoldenStrawberryEntryLevel);
        }
        else
        {
            session = this->session->Restart(nullptr);
        }
        System::SharedPtr<LevelLoader> levelLoader = System::MakeObject<LevelLoader>(session, nullptr);
        if (this->mode == Celeste::LevelExit::Mode::GoldenBerryRestart)
        {
            levelLoader->PlayerIntroTypeOverride = System::Nullable<Player::IntroTypes>(Celeste::Player::IntroTypes::Respawn);
        }
        Engine::set_Scene(levelLoader);
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void LevelExit::Update()
{
    this->timer += Engine::get_DeltaTime();
    Monocle::Scene::Update();
}

LevelExit::~LevelExit()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void LevelExit::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Scene::GetSharedMembers(result);
    
    result.Add("Celeste::LevelExit::mode", this->mode);
    result.Add("Celeste::LevelExit::session", this->session);
    result.Add("Celeste::LevelExit::completeXml", this->completeXml);
    result.Add("Celeste::LevelExit::completeAtlas", this->completeAtlas);
    result.Add("Celeste::LevelExit::snow", this->snow);
    result.Add("Celeste::LevelExit::overworldLoader", this->overworldLoader);
}
#endif

} // namespace Celeste
