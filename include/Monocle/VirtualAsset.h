#pragma once

#include <system/string.h>
#include <cstdint>

namespace Celeste
{
class BlackholeBG;
class BreathingMinigame;
class CS02_Journal;
class CS03_Memo;
class DustEdges;
class GaussianBlur;
class GFX;
class LightingRenderer;
class MirrorSurfaces;
class MountainModel;
namespace Pico8
{
class Emulator;
} // namespace Pico8
class Poem;
class Postcard;
class Skybox;
class TempleMirrorPortal;
class TrailManager;
class WaveDashPresentation;
} // namespace Celeste
namespace Monocle
{
class MTexture;
class VirtualContent;
class VirtualRenderTarget;
class VirtualTexture;
} // namespace Monocle

namespace Monocle {

// Token: 0x0200013A RID: 314
class VirtualAsset : public System::Object
{
    typedef VirtualAsset ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
    friend class Celeste::BlackholeBG;
    friend class Celeste::BreathingMinigame;
    friend class Celeste::CS02_Journal;
    friend class Celeste::CS03_Memo;
    friend class Celeste::DustEdges;
    friend class Celeste::GaussianBlur;
    friend class Celeste::GFX;
    friend class Celeste::LightingRenderer;
    friend class Celeste::MirrorSurfaces;
    friend class MTexture;
    friend class VirtualContent;
    friend class VirtualRenderTarget;
    friend class VirtualTexture;
    friend class Celeste::MountainModel;
    friend class Celeste::Pico8::Emulator;
    friend class Celeste::Poem;
    friend class Celeste::Postcard;
    friend class Celeste::Skybox;
    friend class Celeste::TempleMirrorPortal;
    friend class Celeste::TrailManager;
    friend class Celeste::WaveDashPresentation;
    
public:

    System::String get_Name();
    int32_t get_Width();
    int32_t get_Height();
    
    virtual void Dispose();
    
    VirtualAsset();
    
protected:

    void set_Name(System::String value);
    void set_Width(int32_t value);
    void set_Height(int32_t value);
    
    virtual void Unload();
    virtual void Reload();
    
private:

    System::String pr_Name;
    int32_t pr_Width;
    int32_t pr_Height;
    
};

} // namespace Monocle


