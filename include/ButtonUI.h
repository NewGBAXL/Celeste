#pragma once


namespace Microsoft
{
namespace Xna
{
namespace Framework
{
class Vector2;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class VirtualButton;
} // namespace Monocle
namespace System
{
template <typename> class SmartPtr;
template <typename T0> using SharedPtr = System::SmartPtr<T0>;
class String;
} // namespace System

namespace Celeste {

// Token: 0x0200021A RID: 538
class ButtonUI
{
    typedef ButtonUI ThisType;
    
public:

    static float Width(System::String label, System::SharedPtr<Monocle::VirtualButton> button);
    static void Render(Microsoft::Xna::Framework::Vector2 position, System::String label, System::SharedPtr<Monocle::VirtualButton> button, float scale, float justifyX = 0.5f, float wiggle = 0.f, float alpha = 1.f);
    
private:

    static void DrawText(System::String text, Microsoft::Xna::Framework::Vector2 position, float justify, float scale, float alpha);
    
public:
    ButtonUI() = delete;
};

} // namespace Celeste


