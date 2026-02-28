#pragma once

#include <system/shared_ptr.h>

namespace Microsoft
{
namespace Xna
{
namespace Framework
{
namespace Graphics
{
class Effect;
} // namespace Graphics
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class MTexture;
} // namespace Monocle

namespace Celeste {

// Token: 0x0200030A RID: 778
class ColorGrade
{
    typedef ColorGrade ThisType;
    
public:

    static System::SharedPtr<Microsoft::Xna::Framework::Graphics::Effect> get_Effect();
    static float get_Percent();
    static void set_Percent(float value);
    
    static bool Enabled;
    
    static void Set(System::SharedPtr<Monocle::MTexture> grade);
    static void Set(System::SharedPtr<Monocle::MTexture> fromTex, System::SharedPtr<Monocle::MTexture> toTex, float p);
    
private:

    static System::SharedPtr<Monocle::MTexture> from;
    static System::SharedPtr<Monocle::MTexture> to;
    static float percent;
    
public:
    ColorGrade() = delete;
};

} // namespace Celeste


