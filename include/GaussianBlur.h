#pragma once

#include <system/array.h>

namespace Microsoft
{
namespace Xna
{
namespace Framework
{
namespace Graphics
{
class Texture2D;
} // namespace Graphics
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class VirtualRenderTarget;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000360 RID: 864
class GaussianBlur
{
    typedef GaussianBlur ThisType;
    
public:

    enum class Samples
    {
        Three,
        Five,
        Nine
    };
    
    enum class Direction
    {
        Both,
        Horizontal,
        Vertical
    };
    
    
public:

    static System::SharedPtr<Microsoft::Xna::Framework::Graphics::Texture2D> Blur(System::SharedPtr<Microsoft::Xna::Framework::Graphics::Texture2D> texture, System::SharedPtr<Monocle::VirtualRenderTarget> temp, System::SharedPtr<Monocle::VirtualRenderTarget> output, float fade = 0.f, bool clear = true, GaussianBlur::Samples samples = Celeste::GaussianBlur::Samples::Nine, float sampleScale = 1.f, GaussianBlur::Direction direction = Celeste::GaussianBlur::Direction::Both, float alpha = 1.f);
    
private:

    static System::ArrayPtr<System::String> techniques;
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
public:
    GaussianBlur() = delete;
};

} // namespace Celeste


