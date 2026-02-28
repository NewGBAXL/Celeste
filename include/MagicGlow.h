#pragma once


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
class Matrix;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace System
{
template <typename> class SmartPtr;
template <typename T0> using SharedPtr = System::SmartPtr<T0>;
} // namespace System

namespace Celeste {

// Token: 0x02000388 RID: 904
class MagicGlow
{
    typedef MagicGlow ThisType;
    
public:

    static void Render(System::SharedPtr<Microsoft::Xna::Framework::Graphics::Texture2D> texture, float noiseEase, float direction, Microsoft::Xna::Framework::Matrix matrix);
    
public:
    MagicGlow() = delete;
};

} // namespace Celeste


