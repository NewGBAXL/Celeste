#pragma once

#include <system/shared_ptr.h>
#include <cstdint>

namespace Microsoft
{
namespace Xna
{
namespace Framework
{
class Color;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Engine;
class VirtualAsset;
class VirtualRenderTarget;
class VirtualTexture;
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
class String;
} // namespace System

namespace Monocle {

// Token: 0x0200013D RID: 317
class VirtualContent
{
    typedef VirtualContent ThisType;
    
    friend class Engine;
    friend class VirtualRenderTarget;
    friend class VirtualTexture;
    
public:

    static int32_t get_Count();
    
    static System::SharedPtr<VirtualTexture> CreateTexture(System::String path);
    static System::SharedPtr<VirtualTexture> CreateTexture(System::String name, int32_t width, int32_t height, Microsoft::Xna::Framework::Color color);
    static System::SharedPtr<VirtualRenderTarget> CreateRenderTarget(System::String name, int32_t width, int32_t height, bool depth = false, bool preserve = true, int32_t multiSampleCount = 0);
    static void BySize();
    static void ByName();
    
protected:

    static void Remove(System::SharedPtr<VirtualAsset> asset);
    static void Reload();
    static void Unload();
    
private:

    static System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<VirtualAsset>>> assets;
    static bool reloading;
    
public:
    VirtualContent() = delete;
};

} // namespace Monocle


