#include "GameLoader.h"

#include <system/threading/thread.h>
#include <system/string.h>
#include <system/scope_guard.h>
#include <system/math.h>
#include <system/io/path.h>
#include <system/diagnostics/stopwatch.h>
#include <system/console.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator_ng.h>
#include <system/collections/dictionary.h>
#include <cstdint>

#include "Tags.h"
#include "Settings.h"
#include "RunThread.h"
#include "OVR.h"
#include "OverworldLoader.h"
#include "Overworld.h"
#include "MTN.h"
#include "Monocle/VirtualButton.h"
#include "Monocle/RendererList.h"
#include "Monocle/PixelFont.h"
#include "Monocle/MTexture.h"
#include "Monocle/MInput.h"
#include "Monocle/Image.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Monocle/Atlas.h"
#include "Language.h"
#include "Input.h"
#include "HudRenderer.h"
#include "HiresSnow.h"
#include "GFX.h"
#include "Fonts.h"
#include "FMOD/Studio/Bank.h"
#include "FadeWipe.h"
#include "Dialog.h"
#include "Celeste.h"
#include "AutoSavingNotice.h"
#include "Audio.h"
#include "AreaData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3285145102u, ::Celeste::GameLoader, ThisTypeBaseTypesInfo);

GameLoader::GameLoader() : loaded(false), audioLoaded(false), audioStarted(false), dialogLoaded(false), skipped(false)
    , ready(false), loadingFrame(0), loadingAlpha(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    System::Console::WriteLine(System::String(u"GAME DISPLAYED (in ") + Celeste::Celeste::LoadTimer->get_ElapsedMilliseconds() + u"ms)");
    this->Snow = System::MakeObject<HiresSnow>(0.45f);
    this->opening = Atlas::FromAtlas(System::IO::Path::Combine(u"Graphics", u"Atlases", u"Opening"), Monocle::Atlas::AtlasDataFormat::PackerNoAtlas);
}

void GameLoader::Begin()
{
    Monocle::Scene::Add(System::MakeObject<HudRenderer>());
    Monocle::Scene::Add(this->Snow);
    System::MakeObject<FadeWipe>(System::MakeSharedPtr(this), true, static_cast<System::Action<>>(nullptr));
    Monocle::Scene::get_RendererList()->UpdateLists();
    Monocle::Scene::Add(this->handler = System::MakeObject<Entity>());
    this->handler->set_Tag(BitTag::to_Int32(Tags::HUD));
    this->handler->Add(System::MakeObject<Coroutine>(this->IntroRoutine(), true));
    this->activeThread = System::Threading::Thread::get_CurrentThread();
    this->activeThread->set_Priority(System::Threading::ThreadPriority::Lowest);
    RunThread::Start(static_cast<System::Action<>>(System::Delegate<void()>(&GameLoader::LoadThread, this)), u"GAME_LOADER", true);
}

void GameLoader::LoadThread()
{
    MInput::Disabled = true;
    System::SharedPtr<System::Diagnostics::Stopwatch> stopwatch = System::Diagnostics::Stopwatch::StartNew();
    Audio::Init();
    Audio::Banks::Master = Audio::Banks::Load(u"Master Bank", true);
    Audio::Banks::Music = Audio::Banks::Load(u"music", false);
    Audio::Banks::Sfxs = Audio::Banks::Load(u"sfx", false);
    Audio::Banks::UI = Audio::Banks::Load(u"ui", false);
    Audio::Banks::DlcMusic = Audio::Banks::Load(u"dlc_music", false);
    Audio::Banks::DlcSfxs = Audio::Banks::Load(u"dlc_sfx", false);
    Settings::Instance->ApplyVolumes();
    this->audioLoaded = true;
    System::Console::WriteLine(System::String(u" - AUDIO LOAD: ") + stopwatch->get_ElapsedMilliseconds() + u"ms");
    GFX::Load();
    MTN::Load();
    GFX::LoadData();
    MTN::LoadData();
    System::SharedPtr<System::Diagnostics::Stopwatch> stopwatch2 = System::Diagnostics::Stopwatch::StartNew();
    Fonts::Prepare();
    Dialog::Load();
    Fonts::Load(Dialog::Languages->idx_get(u"english")->FontFace);
    Fonts::Load(Dialog::Languages->idx_get(Settings::Instance->Language)->FontFace);
    this->dialogLoaded = true;
    System::Console::WriteLine(System::String(u" - DIA/FONT LOAD: ") + stopwatch2->get_ElapsedMilliseconds() + u"ms");
    MInput::Disabled = false;
    System::SharedPtr<System::Diagnostics::Stopwatch> stopwatch3 = System::Diagnostics::Stopwatch::StartNew();
    AreaData::Load();
    System::Console::WriteLine(System::String(u" - LEVELS LOAD: ") + stopwatch3->get_ElapsedMilliseconds() + u"ms");
    System::Console::WriteLine(System::String(u"DONE LOADING (in ") + Celeste::Celeste::LoadTimer->get_ElapsedMilliseconds() + u"ms)");
    Celeste::Celeste::LoadTimer->Stop();
    Celeste::Celeste::LoadTimer.reset();
    this->loaded = true;
}

System::SharedPtr<System::Collections::IEnumerator> GameLoader::IntroRoutine()
{
    if (Celeste::Celeste::PlayMode != Celeste::Celeste::PlayModes::Debug)
    {
        float p = 0.f;
        while (p > 1.f && !this->skipped)
        {
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
            p += Engine::get_DeltaTime();
        }
        if (!this->skipped)
        {
            System::SharedPtr<Image> img2 = System::MakeObject<Image>(this->opening->idx_get(u"presentedby"));
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return this.FadeInOut (img2);
            
        }
        if (!this->skipped)
        {
            System::SharedPtr<Image> img3 = System::MakeObject<Image>(this->opening->idx_get(u"gameby"));
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return this.FadeInOut (img3);
            
        }
        bool flag = true;
        if (!this->skipped && flag)
        {
            while (!this->dialogLoaded)
            {
                // CSPORTCPP: Unsupported statement type YieldReturnStatement
                //yield return null;
                
            }
            System::SharedPtr<AutoSavingNotice> notice = System::MakeObject<AutoSavingNotice>();
            Monocle::Scene::Add(notice);
            p = 0.f;
            while (p < 1.f && !this->skipped)
            {
                // CSPORTCPP: Unsupported statement type YieldReturnStatement
                //yield return null;
                
                p += Engine::get_DeltaTime();
            }
            notice->Display = false;
            while (notice->StillVisible)
            {
                notice->ForceClose = this->skipped;
                // CSPORTCPP: Unsupported statement type YieldReturnStatement
                //yield return null;
                
            }
            Monocle::Scene::Remove(notice);
            notice.reset();
        }
    }
    this->ready = true;
    if (!this->loaded)
    {
        this->loadingTextures = OVR::Atlas->GetAtlasSubtextures(u"loading/");
        System::SharedPtr<Image> img = System::MakeObject<Image>(this->loadingTextures->idx_get(0));
        img->CenterOrigin();
        img->Scale = Microsoft::Xna::Framework::Vector2::get_One() * 0.5f;
        this->handler->Add(img);
        while (!this->loaded || this->loadingAlpha > 0.f)
        {
            this->loadingFrame += Engine::get_DeltaTime() * 10.f;
            this->loadingAlpha = Calc::Approach(this->loadingAlpha, (float)(this->loaded ? 0 : 1), Engine::get_DeltaTime() * 4.f);
            img->Texture = this->loadingTextures->idx_get((int32_t)(System::Math::Modulus(this->loadingFrame,(float)this->loadingTextures->get_Count())));
            img->Color = Microsoft::Xna::Framework::Color::get_White() * Ease::CubeOut(this->loadingAlpha);
            img->Position = Microsoft::Xna::Framework::Vector2(1792.f, 1080.f - 128.f * Ease::CubeOut(this->loadingAlpha));
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
        img.reset();
    }
    this->opening->Dispose();
    this->activeThread->set_Priority(System::Threading::ThreadPriority::Normal);
    MInput::Disabled = false;
    Engine::set_Scene(System::MakeObject<OverworldLoader>(Celeste::Overworld::StartMode::Titlescreen, this->Snow));
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> GameLoader::FadeInOut(System::SharedPtr<Monocle::Image> img)
{
    float alpha = 0.f;
    img->Color = Microsoft::Xna::Framework::Color::get_White() * 0.f;
    this->handler->Add(img);
    for (float i = 0.f; i < 4.5f; i += Engine::get_DeltaTime())
    {
        if (this->skipped)
        {
            break;
        }
        alpha = Ease::CubeOut(System::Math::Min(i, 1.f));
        img->Color = Microsoft::Xna::Framework::Color::get_White() * alpha;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    while (alpha > 0.f)
    {
        alpha -= Engine::get_DeltaTime() * (float)(this->skipped ? 8 : 1);
        img->Color = Microsoft::Xna::Framework::Color::get_White() * alpha;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void GameLoader::Update()
{
    if (this->audioLoaded && !this->audioStarted)
    {
        Audio::SetAmbience(u"event:/env/amb/worldmap", true);
        this->audioStarted = true;
    }
    if (!this->ready)
    {
        bool disabled = MInput::Disabled;
        MInput::Disabled = false;
        if (Input::MenuConfirm->get_Pressed())
        {
            this->skipped = true;
        }
        MInput::Disabled = disabled;
    }
    Monocle::Scene::Update();
}

GameLoader::~GameLoader()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void GameLoader::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Scene::GetSharedMembers(result);
    
    result.Add("Celeste::GameLoader::Snow", this->Snow);
    result.Add("Celeste::GameLoader::opening", this->opening);
    result.Add("Celeste::GameLoader::handler", this->handler);
    result.Add("Celeste::GameLoader::activeThread", this->activeThread);
    result.Add("Celeste::GameLoader::loadingTextures", this->loadingTextures);
}
#endif

} // namespace Celeste
