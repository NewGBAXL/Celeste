#include "Celeste.h"

#include <system/version.h>
#include <system/threading/thread.h>
#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/io/path.h>
#include <system/exceptions.h>
#include <system/diagnostics/stopwatch.h>
#include <system/diagnostics/process_start_info.h>
#include <system/diagnostics/process.h>
#include <system/console.h>

#include "Tags.h"
#include "StatsForStadia.h"
#include "Stats.h"
#include "SFX.h"
#include "Settings.h"
#include "RunThread.h"
#include "PlaybackData.h"
#include "Pico8/Emulator.h"
#include "OVR.h"
#include "OverworldLoader.h"
#include "Overworld.h"
#include "MTN.h"
#include "Monocle/VirtualRenderTarget.h"
#include "Monocle/VirtualContent.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/ErrorLog.h"
#include "Monocle/Draw.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Commands_.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "IntroVignette.h"
#include "Input.h"
#include "Glitch.h"
#include "GFX.h"
#include "GameLoader.h"
#include "Distort.h"
#include "DisconnectedControllerUI.h"
#include "CoreVignette.h"
#include "CassetteBlockManager.h"
#include "AutoSplitterInfo.h"
#include "Audio.h"


using namespace Celeste::Pico8;
using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(386004416u, ::Celeste::Celeste, ThisTypeBaseTypesInfo);

const int32_t Celeste::GameWidth = 320;
const int32_t Celeste::GameHeight = 180;
const int32_t Celeste::TargetWidth = 1920;
const int32_t Celeste::TargetHeight = 1080;
Celeste::Celeste::PlayModes Celeste::PlayMode = Celeste::Celeste::PlayModes::Normal;
const System::String Celeste::EventName = u"";
const bool Celeste::Beta = false;
const System::String Celeste::PLATFORM = u"PC";
System::SharedPtr<Celeste::Celeste> Celeste::Instance;
System::SharedPtr<Monocle::VirtualRenderTarget> Celeste::HudTarget;
System::SharedPtr<Monocle::VirtualRenderTarget> Celeste::WipeTarget;
System::SharedPtr<DisconnectedControllerUI> Celeste::DisconnectUI;
System::SharedPtr<Monocle::Coroutine> Celeste::SaveRoutine;
System::SharedPtr<System::Diagnostics::Stopwatch> Celeste::LoadTimer;
System::SharedPtr<AppId_t> Celeste::SteamID = System::MakeObject<AppId_t>(504230U);
int32_t Celeste::_mainThreadId = 0;

Microsoft::Xna::Framework::Vector2 Celeste::get_TargetCenter()
{
    return Microsoft::Xna::Framework::Vector2(1920.f, 1080.f) / 2.f;
}

bool Celeste::get_IsMainThread()
{
    return System::Threading::Thread::get_CurrentThread()->get_ManagedThreadId() == Celeste::Celeste::_mainThreadId;
}

Celeste::Celeste()
    : Engine(1920, 1080, 960, 540, u"Celeste", Settings::Instance->Fullscreen, Settings::Instance->VSync)
    , AutoSplitterInfo(System::MakeObject<Celeste::AutoSplitterInfo>()), firstLoad(true)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Version = System::Version(1, 4, 0, 0);
    Celeste::Celeste::Instance = System::MakeSharedPtr(this);
    Engine::ExitOnEscapeKeypress = false;
    Monocle::Engine::set_IsFixedTimeStep(true);
    Stats::MakeRequest();
    StatsForStadia::MakeRequest();
    System::Console::WriteLine(System::String(u"CELESTE : ") + this->Version);
}

void Celeste::Initialize()
{
    Monocle::Engine::Initialize();
    Settings::Instance->AfterLoad();
    if (Settings::Instance->Fullscreen)
    {
        Engine::set_ViewPadding(Settings::Instance->ViewportPadding);
    }
    Settings::Instance->ApplyScreen();
    SFX::Initialize();
    Tags::Initialize();
    Input::Initialize();
    Engine::get_Commands()->Enabled = (Celeste::Celeste::PlayMode == Celeste::Celeste::PlayModes::Debug);
    Engine::set_Scene(System::MakeObject<GameLoader>());
}

void Celeste::LoadContent()
{
    Monocle::Engine::LoadContent();
    System::Console::WriteLine(u"BEGIN LOAD");
    Celeste::Celeste::LoadTimer = System::Diagnostics::Stopwatch::StartNew();
    PlaybackData::Load();
    if (this->firstLoad)
    {
        this->firstLoad = false;
        Celeste::Celeste::HudTarget = VirtualContent::CreateRenderTarget(u"hud-target", 1922, 1082, false, true, 0);
        Celeste::Celeste::WipeTarget = VirtualContent::CreateRenderTarget(u"wipe-target", 1922, 1082, false, true, 0);
        OVR::Load();
        GFX::Load();
        MTN::Load();
    }
    if (GFX::Game != nullptr)
    {
        Monocle::Draw::Particle = GFX::Game->idx_get(u"util/particle");
        Monocle::Draw::Pixel = System::MakeObject<MTexture>(GFX::Game->idx_get(u"util/pixel"), 1, 1, 1, 1);
    }
    GFX::LoadEffects();
}

void Celeste::Update(System::SharedPtr<Microsoft::Xna::Framework::GameTime> gameTime)
{
    SteamAPI->RunCallbacks();
    if (Celeste::Celeste::SaveRoutine != nullptr)
    {
        Celeste::Celeste::SaveRoutine->Update();
    }
    this->AutoSplitterInfo->Update();
    Audio::Update();
    Monocle::Engine::Update(gameTime);
    Input::UpdateGrab();
}

void Celeste::OnSceneTransition(System::SharedPtr<Monocle::Scene> last, System::SharedPtr<Monocle::Scene> next)
{
    if (!(System::ObjectExt::Is<OverworldLoader>(last)) || !(System::ObjectExt::Is<Overworld>(next)))
    {
        Monocle::Engine::OnSceneTransition(last, next);
    }
    Engine::TimeRate = 1.f;
    Audio::set_PauseGameplaySfx(false);
    Audio::SetMusicParam(u"fade", 1.f);
    Distort::set_Anxiety(0.f);
    Distort::set_GameRate(1.f);
    Glitch::Value = 0.f;
}

void Celeste::RenderCore()
{
    Monocle::Engine::RenderCore();
    if (Celeste::Celeste::DisconnectUI != nullptr)
    {
        Celeste::Celeste::DisconnectUI->Render();
    }
}

void Celeste::Freeze(float time)
{
    if (Engine::FreezeTimer < time)
    {
        Engine::FreezeTimer = time;
        if (Engine::get_Scene() != nullptr)
        {
            System::SharedPtr<CassetteBlockManager> entity = Engine::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<CassetteBlockManager> >();
            if (entity != nullptr)
            {
                entity->AdvanceMusic(time);
            }
        }
    }
}

void Celeste::Main(System::ArrayPtr<System::String> args)
{
    System::SharedPtr<Celeste::Celeste> celeste;
    try
    {
        Celeste::Celeste::_mainThreadId = System::Threading::Thread::get_CurrentThread()->get_ManagedThreadId();
        Settings::Initialize();
        if (SteamAPI->RestartAppIfNecessary(Celeste::Celeste::SteamID))
        {
            return;
        }
        if (!SteamAPI->Init())
        {
            ErrorLog::Write(u"Steam not found!");
            ErrorLog::Open();
            return;
        }
        if (!Settings::Existed)
        {
            Settings::Instance->Language = SteamApps->GetCurrentGameLanguage();
        }
        bool existed = Settings::Existed;
        for (int32_t i = 0; i < args->get_Length() - 1; i++)
        {
            if (args[i] == u"--language" || args[i] == u"-l")
            {
                Settings::Instance->Language = args[++i];
            }
            else if (args[i] == u"--default-language" || args[i] == u"-dl")
            {
                if (!Settings::Existed)
                {
                    Settings::Instance->Language = args[++i];
                }
            }
            else if (args[i] == u"--gui" || args[i] == u"-g")
            {
                Input::OverrideInputPrefix = args[++i];
            }
        }
        celeste = System::MakeObject<Celeste::Celeste>();
    }
    catch (System::Exception& ex)
    {
        System::Console::WriteLine(System::ObjectExt::ToString(ex));
        ErrorLog::Write(ex);
        try
        {
            ErrorLog::Open();
        }
        catch (...)
        {
            System::Console::WriteLine(u"Failed to open the log!");
        }
        
        return;
    }
    
    celeste->RunWithLogging();
    RunThread::WaitAll();
    celeste->Dispose();
    Audio::Unload();
}

void Celeste::ReloadAssets(bool levels, bool graphics, bool hires, System::Nullable<AreaKey> area /* = nullptr*/)
{
    if (levels)
    {
        Celeste::Celeste::ReloadLevels(area);
    }
    if (graphics)
    {
        Celeste::Celeste::ReloadGraphics(hires);
    }
}

void Celeste::ReloadLevels(System::Nullable<AreaKey> area /* = nullptr*/)
{
}

void Celeste::ReloadGraphics(bool hires)
{
}

void Celeste::ReloadPortraits()
{
}

void Celeste::ReloadDialog()
{
}

void Celeste::CallProcess(System::String path, System::String args /* = u""*/, bool createWindow /* = false*/)
{
    System::SharedPtr<System::Diagnostics::Process> process = System::MakeObject<System::Diagnostics::Process>();
    process->set_StartInfo([&]{ auto tmp_0 = System::MakeObject<System::Diagnostics::ProcessStartInfo>(); tmp_0->set_FileName(path); tmp_0->set_WorkingDirectory(System::IO::Path::GetDirectoryName(path)); tmp_0->set_RedirectStandardOutput(false); tmp_0->set_CreateNoWindow(!createWindow); tmp_0->set_UseShellExecute(false); tmp_0->set_Arguments(args); return tmp_0; }());
    process->Start();
    process->WaitForExit();
}

bool Celeste::PauseAnywhere()
{
    if (System::ObjectExt::Is<Level>(Engine::get_Scene()))
    {
        System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Engine::get_Scene());
        if (level->get_CanPause())
        {
            level->Pause(0, false, false);
            return true;
        }
    }
    else if (System::ObjectExt::Is<Pico8::Emulator>(Engine::get_Scene()))
    {
        System::SharedPtr<Pico8::Emulator> emulator = System::AsCast<Celeste::Pico8::Emulator>(Engine::get_Scene());
        if (emulator->get_CanPause())
        {
            emulator->CreatePauseMenu();
            return true;
        }
    }
    else if (System::ObjectExt::Is<IntroVignette>(Engine::get_Scene()))
    {
        System::SharedPtr<IntroVignette> introVignette = System::AsCast<Celeste::IntroVignette>(Engine::get_Scene());
        if (introVignette->get_CanPause())
        {
            introVignette->OpenMenu();
            return true;
        }
    }
    else if (System::ObjectExt::Is<CoreVignette>(Engine::get_Scene()))
    {
        System::SharedPtr<CoreVignette> coreVignette = System::AsCast<Celeste::CoreVignette>(Engine::get_Scene());
        if (coreVignette->get_CanPause())
        {
            coreVignette->OpenMenu();
            return true;
        }
    }
    return false;
}

Celeste::~Celeste()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Celeste::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Engine::GetSharedMembers(result);
    
    result.Add("Celeste::Celeste::AutoSplitterInfo", this->AutoSplitterInfo);
}
#endif

} // namespace Celeste

int main(int argc, char** argv)
{
    System::ArrayPtr<System::String> args = System::MakeObject<System::Array<System::String>>(argc - 1);
    
    for (int i = 1, j = 0; i < argc; ++i, ++j)
    {
        args[j] = System::String::FromUtf8(argv[i]);
    }
    
    Celeste::Celeste::Main(args);
    return 0;
}
