#include "Monocle/Engine.h"

#include <system/string_extra.h>
#include <system/setters_wrap.h>
#include <system/scope_guard.h>
#include <system/reflection/assembly.h>
#include <system/object_ext.h>
#include <system/math.h>
#include <system/io/path.h>
#include <system/gc.h>
#include <system/exceptions.h>
#include <system/eventhandler.h>
#include <system/eventargs.h>
#include <system/console.h>

#include "PlayerDashAssist.h"
#include "Monocle/VirtualContent.h"
#include "Monocle/VirtualButton.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/MInput.h"
#include "Monocle/ErrorLog.h"
#include "Monocle/EntityList.h"
#include "Monocle/Draw.h"
#include "Level.h"
#include "Input.h"


using namespace Celeste;
namespace Monocle {

RTTI_INFO_IMPL_HASH(3616304987u, ::Monocle::Engine, ThisTypeBaseTypesInfo);

System::SharedPtr<Engine> Engine::pr_Instance;
System::SharedPtr<Microsoft::Xna::Framework::GraphicsDeviceManager> Engine::pr_Graphics;
System::SharedPtr<Monocle::Commands> Engine::pr_Commands;
System::SharedPtr<Monocle::Pooler> Engine::pr_Pooler;
int32_t Engine::pr_Width = 0;
int32_t Engine::pr_Height = 0;
int32_t Engine::pr_ViewWidth = 0;
int32_t Engine::pr_ViewHeight = 0;
float Engine::pr_DeltaTime = 0;
float Engine::pr_RawDeltaTime = 0;
uint64_t Engine::pr_FrameCounter = 0;
Microsoft::Xna::Framework::Graphics::Viewport Engine::pr_Viewport;
System::Action<> Engine::OverloadGameLoop;
int32_t Engine::viewPadding = 0;
bool Engine::resizing = false;
float Engine::TimeRate = 1.f;
float Engine::TimeRateB = 1.f;
float Engine::FreezeTimer = 0;
bool Engine::DashAssistFreeze = false;
bool Engine::DashAssistFreezePress = false;
int32_t Engine::FPS = 0;
System::String Engine::AssemblyDirectory;
Microsoft::Xna::Framework::Color Engine::ClearColor;
bool Engine::ExitOnEscapeKeypress = false;
Microsoft::Xna::Framework::Matrix Engine::ScreenMatrix;

Engine::__StaticConstructor__ Engine::s_constructor__;

System::SharedPtr<Engine> Engine::get_Instance()
{
    return pr_Instance;
}

void Engine::set_Instance(System::SharedPtr<Engine> value)
{
    pr_Instance = value;
}

System::SharedPtr<Microsoft::Xna::Framework::GraphicsDeviceManager> Engine::get_Graphics()
{
    return pr_Graphics;
}

void Engine::set_Graphics(System::SharedPtr<Microsoft::Xna::Framework::GraphicsDeviceManager> value)
{
    pr_Graphics = value;
}

System::SharedPtr<Monocle::Commands> Engine::get_Commands()
{
    return pr_Commands;
}

void Engine::set_Commands(System::SharedPtr<Monocle::Commands> value)
{
    pr_Commands = value;
}

System::SharedPtr<Monocle::Pooler> Engine::get_Pooler()
{
    return pr_Pooler;
}

void Engine::set_Pooler(System::SharedPtr<Monocle::Pooler> value)
{
    pr_Pooler = value;
}

int32_t Engine::get_Width()
{
    return pr_Width;
}

void Engine::set_Width(int32_t value)
{
    pr_Width = value;
}

int32_t Engine::get_Height()
{
    return pr_Height;
}

void Engine::set_Height(int32_t value)
{
    pr_Height = value;
}

int32_t Engine::get_ViewWidth()
{
    return pr_ViewWidth;
}

void Engine::set_ViewWidth(int32_t value)
{
    pr_ViewWidth = value;
}

int32_t Engine::get_ViewHeight()
{
    return pr_ViewHeight;
}

void Engine::set_ViewHeight(int32_t value)
{
    pr_ViewHeight = value;
}

int32_t Engine::get_ViewPadding()
{
    return Engine::viewPadding;
}

void Engine::set_ViewPadding(int32_t value)
{
    Engine::viewPadding = value;
    Engine::get_Instance()->UpdateView();
}

float Engine::get_DeltaTime()
{
    return pr_DeltaTime;
}

void Engine::set_DeltaTime(float value)
{
    pr_DeltaTime = value;
}

float Engine::get_RawDeltaTime()
{
    return pr_RawDeltaTime;
}

void Engine::set_RawDeltaTime(float value)
{
    pr_RawDeltaTime = value;
}

uint64_t Engine::get_FrameCounter()
{
    return pr_FrameCounter;
}

void Engine::set_FrameCounter(uint64_t value)
{
    pr_FrameCounter = value;
}

System::String Engine::get_ContentDirectory()
{
    return System::IO::Path::Combine(Engine::AssemblyDirectory, Engine::get_Instance()->get_Content()->get_RootDirectory());
}

System::SharedPtr<Monocle::Scene> Engine::get_Scene()
{
    return Engine::get_Instance()->scene;
}

void Engine::set_Scene(System::SharedPtr<Monocle::Scene> value)
{
    Engine::get_Instance()->nextScene = value;
}

Microsoft::Xna::Framework::Graphics::Viewport Engine::get_Viewport()
{
    return pr_Viewport;
}

void Engine::set_Viewport(Microsoft::Xna::Framework::Graphics::Viewport value)
{
    pr_Viewport = value;
}

Engine::Engine(int32_t width, int32_t height, int32_t windowWidth, int32_t windowHeight, System::String windowTitle, bool fullscreen, bool vsync)
    : counterElapsed(System::TimeSpan::Zero), fpsCounter(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Engine::set_Instance(System::MakeSharedPtr(this));
    Microsoft::Xna::Framework::Game::get_Window()->set_Title(windowTitle);
    this->Title = windowTitle;
    Engine::set_Width(width);
    Engine::set_Height(height);
    Engine::ClearColor = Microsoft::Xna::Framework::Color::get_Black();
    Microsoft::Xna::Framework::Game::set_InactiveSleepTime(System::TimeSpan(INT64_C(0)));
    Engine::set_Graphics(System::MakeObject<Microsoft::Xna::Framework::GraphicsDeviceManager>(System::MakeSharedPtr(this)));
    Engine::get_Graphics()->DeviceReset.connect(&Engine::OnGraphicsReset, this);
    Engine::get_Graphics()->DeviceCreated.connect(&Engine::OnGraphicsCreate, this);
    Engine::get_Graphics()->set_SynchronizeWithVerticalRetrace(vsync);
    Engine::get_Graphics()->set_PreferMultiSampling(false);
    Engine::get_Graphics()->set_GraphicsProfile(Microsoft::Xna::Framework::Graphics::GraphicsProfile::HiDef);
    Engine::get_Graphics()->set_PreferredBackBufferFormat(Microsoft::Xna::Framework::Graphics::SurfaceFormat::Color);
    Engine::get_Graphics()->set_PreferredDepthStencilFormat(Microsoft::Xna::Framework::Graphics::DepthFormat::Depth24Stencil8);
    Microsoft::Xna::Framework::Game::get_Window()->set_AllowUserResizing(true);
    Microsoft::Xna::Framework::Game::get_Window()->ClientSizeChanged.connect(&Engine::OnClientSizeChanged, this);
    if (fullscreen)
    {
        Engine::get_Graphics()->set_PreferredBackBufferWidth(Microsoft::Xna::Framework::Graphics::GraphicsAdapter::get_DefaultAdapter()->get_CurrentDisplayMode()->get_Width());
        Engine::get_Graphics()->set_PreferredBackBufferHeight(Microsoft::Xna::Framework::Graphics::GraphicsAdapter::get_DefaultAdapter()->get_CurrentDisplayMode()->get_Height());
        Engine::get_Graphics()->set_IsFullScreen(true);
    }
    else
    {
        Engine::get_Graphics()->set_PreferredBackBufferWidth(windowWidth);
        Engine::get_Graphics()->set_PreferredBackBufferHeight(windowHeight);
        Engine::get_Graphics()->set_IsFullScreen(false);
    }
    Microsoft::Xna::Framework::Game::get_Content()->set_RootDirectory(u"Content");
    Microsoft::Xna::Framework::Game::set_IsMouseVisible(false);
    Engine::ExitOnEscapeKeypress = true;
    System::Runtime::GCSettings::set_LatencyMode(System::Runtime::GCLatencyMode::SustainedLowLatency);
}

void Engine::OnClientSizeChanged(System::SharedPtr<System::Object> sender, System::SharedPtr<System::EventArgs> e)
{
    if (Microsoft::Xna::Framework::Game::get_Window()->get_ClientBounds().Width > 0 && Microsoft::Xna::Framework::Game::get_Window()->get_ClientBounds().Height > 0 && !Engine::resizing)
    {
        Engine::resizing = true;
        Engine::get_Graphics()->set_PreferredBackBufferWidth(Microsoft::Xna::Framework::Game::get_Window()->get_ClientBounds().Width);
        Engine::get_Graphics()->set_PreferredBackBufferHeight(Microsoft::Xna::Framework::Game::get_Window()->get_ClientBounds().Height);
        this->UpdateView();
        Engine::resizing = false;
    }
}

void Engine::OnGraphicsReset(System::SharedPtr<System::Object> sender, System::SharedPtr<System::EventArgs> e)
{
    this->UpdateView();
    if (this->scene != nullptr)
    {
        this->scene->HandleGraphicsReset();
    }
    if (this->nextScene != nullptr && this->nextScene != this->scene)
    {
        this->nextScene->HandleGraphicsReset();
    }
}

void Engine::OnGraphicsCreate(System::SharedPtr<System::Object> sender, System::SharedPtr<System::EventArgs> e)
{
    this->UpdateView();
    if (this->scene != nullptr)
    {
        this->scene->HandleGraphicsCreate();
    }
    if (this->nextScene != nullptr && this->nextScene != this->scene)
    {
        this->nextScene->HandleGraphicsCreate();
    }
}

void Engine::OnActivated(System::SharedPtr<System::Object> sender, System::SharedPtr<System::EventArgs> args)
{
    Microsoft::Xna::Framework::Game::OnActivated(sender, args);
    if (this->scene != nullptr)
    {
        this->scene->GainFocus();
    }
}

void Engine::OnDeactivated(System::SharedPtr<System::Object> sender, System::SharedPtr<System::EventArgs> args)
{
    Microsoft::Xna::Framework::Game::OnDeactivated(sender, args);
    if (this->scene != nullptr)
    {
        this->scene->LoseFocus();
    }
}

void Engine::Initialize()
{
    Microsoft::Xna::Framework::Game::Initialize();
    MInput::Initialize();
    Tracker::Initialize();
    Engine::set_Pooler(System::MakeObject<Monocle::Pooler>());
    Engine::set_Commands(System::MakeObject<Monocle::Commands>());
}

void Engine::LoadContent()
{
    Microsoft::Xna::Framework::Game::LoadContent();
    VirtualContent::Reload();
    Monocle::Draw::Initialize(Microsoft::Xna::Framework::Game::get_GraphicsDevice());
}

void Engine::UnloadContent()
{
    Microsoft::Xna::Framework::Game::UnloadContent();
    VirtualContent::Unload();
}

void Engine::Update(System::SharedPtr<Microsoft::Xna::Framework::GameTime> gameTime)
{
    Engine::set_RawDeltaTime((float)gameTime->get_ElapsedGameTime().get_TotalSeconds());
    Engine::set_DeltaTime(Engine::get_RawDeltaTime() * Engine::TimeRate * Engine::TimeRateB);
    System::setter_add_wrap(&Engine::get_FrameCounter, &Engine::set_FrameCounter, UINT64_C(1));
    MInput::Update();
    if (Engine::ExitOnEscapeKeypress && MInput::get_Keyboard()->Pressed(Microsoft::Xna::Framework::Input::Keys::Escape))
    {
        Microsoft::Xna::Framework::Game::Exit();
        return;
    }
    if (Engine::OverloadGameLoop != nullptr)
    {
        Engine::OverloadGameLoop();
        Microsoft::Xna::Framework::Game::Update(gameTime);
        return;
    }
    if (Engine::DashAssistFreeze)
    {
        if (Input::Dash->get_Check() || !Engine::DashAssistFreezePress)
        {
            if (Input::Dash->get_Check())
            {
                Engine::DashAssistFreezePress = true;
            }
            if (this->scene != nullptr)
            {
                System::SharedPtr<PlayerDashAssist> entity = this->scene->get_Tracker()->GetEntity<System::SharedPtr<PlayerDashAssist> >();
                if (entity != nullptr)
                {
                    entity->Update();
                }
                if (System::ObjectExt::Is<Level>(this->scene))
                {
                    (System::AsCast<Celeste::Level>(this->scene))->UpdateTime();
                }
                this->scene->get_Entities()->UpdateLists();
            }
        }
        else
        {
            Engine::DashAssistFreeze = false;
        }
    }
    if (!Engine::DashAssistFreeze)
    {
        if (Engine::FreezeTimer > 0.f)
        {
            Engine::FreezeTimer = System::Math::Max(Engine::FreezeTimer - Engine::get_RawDeltaTime(), 0.f);
        }
        else if (this->scene != nullptr)
        {
            this->scene->BeforeUpdate();
            this->scene->Update();
            this->scene->AfterUpdate();
        }
    }
    if (Engine::get_Commands()->Open)
    {
        Engine::get_Commands()->UpdateOpen();
    }
    else if (Engine::get_Commands()->Enabled)
    {
        Engine::get_Commands()->UpdateClosed();
    }
    if (this->scene != this->nextScene)
    {
        System::SharedPtr<Monocle::Scene> from = this->scene;
        if (this->scene != nullptr)
        {
            this->scene->End();
        }
        this->scene = this->nextScene;
        this->OnSceneTransition(from, this->nextScene);
        if (this->scene != nullptr)
        {
            this->scene->Begin();
        }
    }
    Microsoft::Xna::Framework::Game::Update(gameTime);
}

void Engine::Draw(System::SharedPtr<Microsoft::Xna::Framework::GameTime> gameTime)
{
    this->RenderCore();
    Microsoft::Xna::Framework::Game::Draw(gameTime);
    if (Engine::get_Commands()->Open)
    {
        Engine::get_Commands()->Render();
    }
    this->fpsCounter++;
    this->counterElapsed += gameTime->get_ElapsedGameTime();
    if (this->counterElapsed >= System::TimeSpan::FromSeconds(1.0))
    {
        Engine::FPS = this->fpsCounter;
        this->fpsCounter = 0;
        this->counterElapsed -= System::TimeSpan::FromSeconds(1.0);
    }
}

void Engine::RenderCore()
{
    if (this->scene != nullptr)
    {
        this->scene->BeforeRender();
    }
    Microsoft::Xna::Framework::Game::get_GraphicsDevice()->SetRenderTarget(nullptr);
    Microsoft::Xna::Framework::Game::get_GraphicsDevice()->set_Viewport(Engine::get_Viewport());
    Microsoft::Xna::Framework::Game::get_GraphicsDevice()->Clear(Engine::ClearColor);
    if (this->scene != nullptr)
    {
        this->scene->Render();
        this->scene->AfterRender();
    }
}

void Engine::OnExiting(System::SharedPtr<System::Object> sender, System::SharedPtr<System::EventArgs> args)
{
    Microsoft::Xna::Framework::Game::OnExiting(sender, args);
    MInput::Shutdown();
}

void Engine::RunWithLogging()
{
    try
    {
        Microsoft::Xna::Framework::Game::Run();
    }
    catch (System::Exception& ex)
    {
        System::Console::WriteLine(System::ObjectExt::ToString(ex));
        ErrorLog::Write(ex);
        ErrorLog::Open();
    }
    
}

void Engine::OnSceneTransition(System::SharedPtr<Monocle::Scene> from, System::SharedPtr<Monocle::Scene> to)
{
    System::GC::Collect();
    System::GC::WaitForPendingFinalizers();
    Engine::TimeRate = 1.f;
    Engine::DashAssistFreeze = false;
}

void Engine::SetWindowed(int32_t width, int32_t height)
{
    if (width > 0 && height > 0)
    {
        Engine::resizing = true;
        Engine::get_Graphics()->set_PreferredBackBufferWidth(width);
        Engine::get_Graphics()->set_PreferredBackBufferHeight(height);
        Engine::get_Graphics()->set_IsFullScreen(false);
        Engine::get_Graphics()->ApplyChanges();
        System::Console::WriteLine(System::StringExtra::Concat(System::MakeArray<System::SharedPtr<System::Object>>({System::ExplicitCast<System::Object>(u"WINDOW-"), System::ExplicitCast<System::Object>(width), System::ExplicitCast<System::Object>(u"x"), System::ExplicitCast<System::Object>(height)})));
        Engine::resizing = false;
    }
}

void Engine::SetFullscreen()
{
    Engine::resizing = true;
    Engine::get_Graphics()->set_PreferredBackBufferWidth(Engine::get_Graphics()->get_GraphicsDevice()->get_Adapter()->get_CurrentDisplayMode()->get_Width());
    Engine::get_Graphics()->set_PreferredBackBufferHeight(Engine::get_Graphics()->get_GraphicsDevice()->get_Adapter()->get_CurrentDisplayMode()->get_Height());
    Engine::get_Graphics()->set_IsFullScreen(true);
    Engine::get_Graphics()->ApplyChanges();
    System::Console::WriteLine(u"FULLSCREEN");
    Engine::resizing = false;
}

void Engine::UpdateView()
{
    float num = (float)Microsoft::Xna::Framework::Game::get_GraphicsDevice()->get_PresentationParameters()->get_BackBufferWidth();
    float num2 = (float)Microsoft::Xna::Framework::Game::get_GraphicsDevice()->get_PresentationParameters()->get_BackBufferHeight();
    if (num / (float)Engine::get_Width() > num2 / (float)Engine::get_Height())
    {
        Engine::set_ViewWidth((int32_t)(num2 / (float)Engine::get_Height() * (float)Engine::get_Width()));
        Engine::set_ViewHeight((int32_t)num2);
    }
    else
    {
        Engine::set_ViewWidth((int32_t)num);
        Engine::set_ViewHeight((int32_t)(num / (float)Engine::get_Width() * (float)Engine::get_Height()));
    }
    float num3 = (float)Engine::get_ViewHeight() / (float)Engine::get_ViewWidth();
    System::setter_sub_wrap(&Engine::get_ViewWidth, &Engine::set_ViewWidth, Engine::get_ViewPadding() * 2);
    System::setter_sub_wrap(&Engine::get_ViewHeight, &Engine::set_ViewHeight, (int32_t)(num3 * (float)Engine::get_ViewPadding() * 2.f));
    Engine::ScreenMatrix = Microsoft::Xna::Framework::Matrix::CreateScale((float)Engine::get_ViewWidth() / (float)Engine::get_Width());
    Engine::set_Viewport([&]{ auto tmp_0 = Microsoft::Xna::Framework::Graphics::Viewport(); tmp_0.set_X((int32_t)(num / 2.f - (float)(Engine::get_ViewWidth() / 2))); tmp_0.set_Y((int32_t)(num2 / 2.f - (float)(Engine::get_ViewHeight() / 2))); tmp_0.set_Width(Engine::get_ViewWidth()); tmp_0.set_Height(Engine::get_ViewHeight()); tmp_0.set_MinDepth(0.f); tmp_0.set_MaxDepth(1.f); return tmp_0; }());
}

Engine::__StaticConstructor__::__StaticConstructor__()
{
    AssemblyDirectory = System::IO::Path::GetDirectoryName(System::Reflection::Assembly::GetEntryAssembly()->get_Location());
}

Engine::~Engine()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Engine::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Microsoft::Xna::Framework::Game::GetSharedMembers(result);
    
    result.Add("Monocle::Engine::Version", this->Version);
    result.Add("Monocle::Engine::counterElapsed", this->counterElapsed);
    result.Add("Monocle::Engine::scene", this->scene);
    result.Add("Monocle::Engine::nextScene", this->nextScene);
}
#endif

} // namespace Monocle
