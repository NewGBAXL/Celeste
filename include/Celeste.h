#pragma once

#include <system/nullable.h>
#include <system/array.h>
#include <cstdint>

#include "Monocle/Engine.h"
#include "AreaKey.h"

namespace Celeste
{
class AutoSplitterInfo;
class DisconnectedControllerUI;
} // namespace Celeste
int main(int, char**);
namespace Microsoft
{
namespace Xna
{
namespace Framework
{
class GameTime;
class Vector2;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Coroutine;
class Engine;
class Scene;
class VirtualRenderTarget;
} // namespace Monocle
namespace System
{
namespace Diagnostics
{
class Stopwatch;
} // namespace Diagnostics
} // namespace System

namespace Celeste {

// Token: 0x0200037F RID: 895
class Celeste : public Monocle::Engine
{
    typedef Celeste ThisType;
    typedef Monocle::Engine BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
    friend int ::main(int, char**);
    
public:

    enum class PlayModes
    {
        Normal,
        Debug,
        Event,
        Demo
    };
    
    
public:

    static Microsoft::Xna::Framework::Vector2 get_TargetCenter();
    static bool get_IsMainThread();
    
    static const int32_t GameWidth;
    static const int32_t GameHeight;
    static const int32_t TargetWidth;
    static const int32_t TargetHeight;
    static Celeste::Celeste::PlayModes PlayMode;
    static const System::String EventName;
    static const bool Beta;
    static const System::String PLATFORM;
    static System::SharedPtr<Celeste::Celeste> Instance;
    static System::SharedPtr<Monocle::VirtualRenderTarget> HudTarget;
    static System::SharedPtr<Monocle::VirtualRenderTarget> WipeTarget;
    static System::SharedPtr<DisconnectedControllerUI> DisconnectUI;
    System::SharedPtr<Celeste::AutoSplitterInfo> AutoSplitterInfo;
    static System::SharedPtr<Monocle::Coroutine> SaveRoutine;
    static System::SharedPtr<System::Diagnostics::Stopwatch> LoadTimer;
    static System::SharedPtr<AppId_t> SteamID;
    
    Celeste();
    
    static void Freeze(float time);
    static void ReloadAssets(bool levels, bool graphics, bool hires, System::Nullable<AreaKey> area = nullptr);
    static void ReloadLevels(System::Nullable<AreaKey> area = nullptr);
    static void ReloadGraphics(bool hires);
    static void ReloadPortraits();
    static void ReloadDialog();
    static bool PauseAnywhere();
    
protected:

    void Initialize() override;
    void LoadContent() override;
    void Update(System::SharedPtr<Microsoft::Xna::Framework::GameTime> gameTime) override;
    void OnSceneTransition(System::SharedPtr<Monocle::Scene> last, System::SharedPtr<Monocle::Scene> next) override;
    void RenderCore() override;
    
    virtual ~Celeste();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool firstLoad;
    static int32_t _mainThreadId;
    
    static void Main(System::ArrayPtr<System::String> args);
    static void CallProcess(System::String path, System::String args = u"", bool createWindow = false);
    
};

} // namespace Celeste


