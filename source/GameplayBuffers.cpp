#include "GameplayBuffers.h"

#include <system/string.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator.h>

#include "Monocle/VirtualRenderTarget.h"
#include "Monocle/VirtualContent.h"


using namespace Monocle;
namespace Celeste {

System::SharedPtr<Monocle::VirtualRenderTarget> GameplayBuffers::Gameplay;
System::SharedPtr<Monocle::VirtualRenderTarget> GameplayBuffers::Level;
System::SharedPtr<Monocle::VirtualRenderTarget> GameplayBuffers::ResortDust;
System::SharedPtr<Monocle::VirtualRenderTarget> GameplayBuffers::LightBuffer;
System::SharedPtr<Monocle::VirtualRenderTarget> GameplayBuffers::Light;
System::SharedPtr<Monocle::VirtualRenderTarget> GameplayBuffers::Displacement;
System::SharedPtr<Monocle::VirtualRenderTarget> GameplayBuffers::MirrorSources;
System::SharedPtr<Monocle::VirtualRenderTarget> GameplayBuffers::MirrorMasks;
System::SharedPtr<Monocle::VirtualRenderTarget> GameplayBuffers::SpeedRings;
System::SharedPtr<Monocle::VirtualRenderTarget> GameplayBuffers::Lightning;
System::SharedPtr<Monocle::VirtualRenderTarget> GameplayBuffers::TempA;
System::SharedPtr<Monocle::VirtualRenderTarget> GameplayBuffers::TempB;
System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::VirtualRenderTarget>>> GameplayBuffers::all = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<VirtualRenderTarget>>>();

void GameplayBuffers::Create()
{
    GameplayBuffers::Unload();
    GameplayBuffers::Gameplay = GameplayBuffers::Create(320, 180);
    GameplayBuffers::Level = GameplayBuffers::Create(320, 180);
    GameplayBuffers::ResortDust = GameplayBuffers::Create(320, 180);
    GameplayBuffers::Light = GameplayBuffers::Create(320, 180);
    GameplayBuffers::Displacement = GameplayBuffers::Create(320, 180);
    GameplayBuffers::LightBuffer = GameplayBuffers::Create(1024, 1024);
    GameplayBuffers::MirrorSources = GameplayBuffers::Create(384, 244);
    GameplayBuffers::MirrorMasks = GameplayBuffers::Create(384, 244);
    GameplayBuffers::SpeedRings = GameplayBuffers::Create(512, 512);
    GameplayBuffers::Lightning = GameplayBuffers::Create(160, 160);
    GameplayBuffers::TempA = GameplayBuffers::Create(320, 180);
    GameplayBuffers::TempB = GameplayBuffers::Create(320, 180);
}

System::SharedPtr<Monocle::VirtualRenderTarget> GameplayBuffers::Create(int32_t width, int32_t height)
{
    System::SharedPtr<VirtualRenderTarget> virtualRenderTarget = VirtualContent::CreateRenderTarget(System::String(u"gameplay-buffer-") + GameplayBuffers::all->get_Count(), width, height, false, true, 0);
    GameplayBuffers::all->Add(virtualRenderTarget);
    return virtualRenderTarget;
}

void GameplayBuffers::Unload()
{
    
    {
        auto virtualRenderTarget_enumerator = (GameplayBuffers::all)->GetEnumerator();
        while (virtualRenderTarget_enumerator->MoveNext())
        {
            auto&& virtualRenderTarget = virtualRenderTarget_enumerator->get_Current();
            
            virtualRenderTarget->Dispose();
        }
    }
    GameplayBuffers::all->Clear();
}

} // namespace Celeste
