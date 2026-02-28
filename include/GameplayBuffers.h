#pragma once

#include <system/shared_ptr.h>
#include <cstdint>

namespace Monocle
{
class VirtualRenderTarget;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class List;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000308 RID: 776
class GameplayBuffers
{
    typedef GameplayBuffers ThisType;
    
public:

    static System::SharedPtr<Monocle::VirtualRenderTarget> Gameplay;
    static System::SharedPtr<Monocle::VirtualRenderTarget> Level;
    static System::SharedPtr<Monocle::VirtualRenderTarget> ResortDust;
    static System::SharedPtr<Monocle::VirtualRenderTarget> LightBuffer;
    static System::SharedPtr<Monocle::VirtualRenderTarget> Light;
    static System::SharedPtr<Monocle::VirtualRenderTarget> Displacement;
    static System::SharedPtr<Monocle::VirtualRenderTarget> MirrorSources;
    static System::SharedPtr<Monocle::VirtualRenderTarget> MirrorMasks;
    static System::SharedPtr<Monocle::VirtualRenderTarget> SpeedRings;
    static System::SharedPtr<Monocle::VirtualRenderTarget> Lightning;
    static System::SharedPtr<Monocle::VirtualRenderTarget> TempA;
    static System::SharedPtr<Monocle::VirtualRenderTarget> TempB;
    
    static void Create();
    static void Unload();
    
private:

    static System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::VirtualRenderTarget>>> all;
    
    static System::SharedPtr<Monocle::VirtualRenderTarget> Create(int32_t width, int32_t height);
    
public:
    GameplayBuffers() = delete;
};

} // namespace Celeste


