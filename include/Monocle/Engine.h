#pragma once

#include <system/version.h>
#include <system/timespan.h>
#include <system/string.h>
#include <system/action.h>
#include <cstdint>

#include "Monocle/Pooler.h"
#include "Monocle/Commands_.h"

namespace Microsoft
{
namespace Xna
{
namespace Framework
{
class GameTime;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Pooler;
class Scene;
} // namespace Monocle
namespace System
{
class EventArgs;
} // namespace System

namespace Monocle {

// Token: 0x02000105 RID: 261
class Engine : public Microsoft::Xna::Framework::Game
{
    typedef Engine ThisType;
    typedef Microsoft::Xna::Framework::Game BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static System::SharedPtr<Engine> get_Instance();
    static System::SharedPtr<Microsoft::Xna::Framework::GraphicsDeviceManager> get_Graphics();
    static System::SharedPtr<Monocle::Commands> get_Commands();
    static System::SharedPtr<Monocle::Pooler> get_Pooler();
    static int32_t get_Width();
    static int32_t get_Height();
    static int32_t get_ViewWidth();
    static int32_t get_ViewHeight();
    static int32_t get_ViewPadding();
    static void set_ViewPadding(int32_t value);
    static float get_DeltaTime();
    static float get_RawDeltaTime();
    static uint64_t get_FrameCounter();
    static System::String get_ContentDirectory();
    static System::SharedPtr<Monocle::Scene> get_Scene();
    static void set_Scene(System::SharedPtr<Monocle::Scene> value);
    static Microsoft::Xna::Framework::Graphics::Viewport get_Viewport();
    
    System::String Title;
    System::Version Version;
    static System::Action<> OverloadGameLoop;
    static float TimeRate;
    static float TimeRateB;
    static float FreezeTimer;
    static bool DashAssistFreeze;
    static bool DashAssistFreezePress;
    static int32_t FPS;
    static Microsoft::Xna::Framework::Color ClearColor;
    static bool ExitOnEscapeKeypress;
    static Microsoft::Xna::Framework::Matrix ScreenMatrix;
    
    Engine(int32_t width, int32_t height, int32_t windowWidth, int32_t windowHeight, System::String windowTitle, bool fullscreen, bool vsync);
    
    void RunWithLogging();
    static void SetWindowed(int32_t width, int32_t height);
    static void SetFullscreen();
    
protected:

    virtual void OnClientSizeChanged(System::SharedPtr<System::Object> sender, System::SharedPtr<System::EventArgs> e);
    virtual void OnGraphicsReset(System::SharedPtr<System::Object> sender, System::SharedPtr<System::EventArgs> e);
    virtual void OnGraphicsCreate(System::SharedPtr<System::Object> sender, System::SharedPtr<System::EventArgs> e);
    void OnActivated(System::SharedPtr<System::Object> sender, System::SharedPtr<System::EventArgs> args) override;
    void OnDeactivated(System::SharedPtr<System::Object> sender, System::SharedPtr<System::EventArgs> args) override;
    void Initialize() override;
    void LoadContent() override;
    void UnloadContent() override;
    void Update(System::SharedPtr<Microsoft::Xna::Framework::GameTime> gameTime) override;
    void Draw(System::SharedPtr<Microsoft::Xna::Framework::GameTime> gameTime) override;
    virtual void RenderCore();
    void OnExiting(System::SharedPtr<System::Object> sender, System::SharedPtr<System::EventArgs> args) override;
    virtual void OnSceneTransition(System::SharedPtr<Monocle::Scene> from, System::SharedPtr<Monocle::Scene> to);
    
    virtual ~Engine();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static System::SharedPtr<Engine> pr_Instance;
    
    static void set_Instance(System::SharedPtr<Engine> value);
    
    static System::SharedPtr<Microsoft::Xna::Framework::GraphicsDeviceManager> pr_Graphics;
    
    static void set_Graphics(System::SharedPtr<Microsoft::Xna::Framework::GraphicsDeviceManager> value);
    
    static System::SharedPtr<Monocle::Commands> pr_Commands;
    
    static void set_Commands(System::SharedPtr<Monocle::Commands> value);
    
    static System::SharedPtr<Monocle::Pooler> pr_Pooler;
    
    static void set_Pooler(System::SharedPtr<Monocle::Pooler> value);
    
    static int32_t pr_Width;
    
    static void set_Width(int32_t value);
    
    static int32_t pr_Height;
    
    static void set_Height(int32_t value);
    
    static int32_t pr_ViewWidth;
    
    static void set_ViewWidth(int32_t value);
    
    static int32_t pr_ViewHeight;
    
    static void set_ViewHeight(int32_t value);
    
    static float pr_DeltaTime;
    
    static void set_DeltaTime(float value);
    
    static float pr_RawDeltaTime;
    
    static void set_RawDeltaTime(float value);
    
    static uint64_t pr_FrameCounter;
    
    static void set_FrameCounter(uint64_t value);
    
    static Microsoft::Xna::Framework::Graphics::Viewport pr_Viewport;
    
    static void set_Viewport(Microsoft::Xna::Framework::Graphics::Viewport value);
    
    static int32_t viewPadding;
    static bool resizing;
    System::TimeSpan counterElapsed;
    int32_t fpsCounter;
    static System::String AssemblyDirectory;
    System::SharedPtr<Monocle::Scene> scene;
    System::SharedPtr<Monocle::Scene> nextScene;
    
    void UpdateView();
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
};

} // namespace Monocle


