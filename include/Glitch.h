#pragma once


namespace Monocle
{
class VirtualRenderTarget;
} // namespace Monocle
namespace System
{
template <typename> class SmartPtr;
template <typename T0> using SharedPtr = System::SmartPtr<T0>;
} // namespace System

namespace Celeste {

// Token: 0x02000313 RID: 787
class Glitch
{
    typedef Glitch ThisType;
    
public:

    static float Value;
    
    static void Apply(System::SharedPtr<Monocle::VirtualRenderTarget> source, float timer, float seed, float amplitude);
    
public:
    Glitch() = delete;
};

} // namespace Celeste


