#pragma once

#include <system/default.h>
#include <cstdint>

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
class PixelFont;
class PixelFontSize;
} // namespace Monocle
namespace System
{
template <typename> class SmartPtr;
template <typename T0> using SharedPtr = System::SmartPtr<T0>;
class String;
} // namespace System

namespace Celeste {

// Token: 0x02000310 RID: 784
class ActiveFont
{
    typedef ActiveFont ThisType;
    
public:

    static System::SharedPtr<Monocle::PixelFont> get_Font();
    static System::SharedPtr<Monocle::PixelFontSize> get_FontSize();
    static float get_BaseSize();
    static float get_LineHeight();
    
    static Microsoft::Xna::Framework::Vector2 Measure(char16_t text);
    static Microsoft::Xna::Framework::Vector2 Measure(System::String text);
    static float WidthToNextLine(System::String text, int32_t start);
    static float HeightOf(System::String text);
    static void Draw(char16_t character, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Vector2 scale, Microsoft::Xna::Framework::Color color);
    static void Draw(System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color);
    static void Draw(System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Vector2 scale, Microsoft::Xna::Framework::Color color);
    static void DrawOutline(System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Vector2 scale, Microsoft::Xna::Framework::Color color, float stroke, Microsoft::Xna::Framework::Color strokeColor);
    static void DrawEdgeOutline(System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Vector2 scale, Microsoft::Xna::Framework::Color color, float edgeDepth, Microsoft::Xna::Framework::Color edgeColor, float stroke = 0.f, Microsoft::Xna::Framework::Color strokeColor = System::Default<Microsoft::Xna::Framework::Color>());
    
private:

    static void Draw(System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Vector2 scale, Microsoft::Xna::Framework::Color color, float edgeDepth, Microsoft::Xna::Framework::Color edgeColor, float stroke, Microsoft::Xna::Framework::Color strokeColor);
    
public:
    ActiveFont() = delete;
};

} // namespace Celeste


