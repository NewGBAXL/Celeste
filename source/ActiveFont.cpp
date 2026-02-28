#include "ActiveFont.h"

#include <system/string.h>

#include "Monocle/PixelFontSize.h"
#include "Monocle/PixelFont.h"
#include "Language.h"
#include "Fonts.h"
#include "Dialog.h"


using namespace Monocle;
namespace Celeste {

System::SharedPtr<Monocle::PixelFont> ActiveFont::get_Font()
{
    return Fonts::Get(Dialog::Language->FontFace);
}

System::SharedPtr<Monocle::PixelFontSize> ActiveFont::get_FontSize()
{
    return ActiveFont::get_Font()->Get(ActiveFont::get_BaseSize());
}

float ActiveFont::get_BaseSize()
{
    return Dialog::Language->FontFaceSize;
}

float ActiveFont::get_LineHeight()
{
    return (float)ActiveFont::get_Font()->Get(ActiveFont::get_BaseSize())->LineHeight;
}

Microsoft::Xna::Framework::Vector2 ActiveFont::Measure(char16_t text)
{
    return ActiveFont::get_Font()->Get(ActiveFont::get_BaseSize())->Measure(text);
}

Microsoft::Xna::Framework::Vector2 ActiveFont::Measure(System::String text)
{
    return ActiveFont::get_Font()->Get(ActiveFont::get_BaseSize())->Measure(text);
}

float ActiveFont::WidthToNextLine(System::String text, int32_t start)
{
    return ActiveFont::get_Font()->Get(ActiveFont::get_BaseSize())->WidthToNextLine(text, start);
}

float ActiveFont::HeightOf(System::String text)
{
    return ActiveFont::get_Font()->Get(ActiveFont::get_BaseSize())->HeightOf(text);
}

void ActiveFont::Draw(char16_t character, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Vector2 scale, Microsoft::Xna::Framework::Color color)
{
    ActiveFont::get_Font()->Draw(ActiveFont::get_BaseSize(), character, position, justify, scale, color);
}

void ActiveFont::Draw(System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Vector2 scale, Microsoft::Xna::Framework::Color color, float edgeDepth, Microsoft::Xna::Framework::Color edgeColor, float stroke, Microsoft::Xna::Framework::Color strokeColor)
{
    ActiveFont::get_Font()->Draw(ActiveFont::get_BaseSize(), text, position, justify, scale, color, edgeDepth, edgeColor, stroke, strokeColor);
}

void ActiveFont::Draw(System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color)
{
    ActiveFont::Draw(text, position, Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Vector2::get_One(), color, 0.f, Microsoft::Xna::Framework::Color::get_Transparent(), 0.f, Microsoft::Xna::Framework::Color::get_Transparent());
}

void ActiveFont::Draw(System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Vector2 scale, Microsoft::Xna::Framework::Color color)
{
    ActiveFont::Draw(text, position, justify, scale, color, 0.f, Microsoft::Xna::Framework::Color::get_Transparent(), 0.f, Microsoft::Xna::Framework::Color::get_Transparent());
}

void ActiveFont::DrawOutline(System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Vector2 scale, Microsoft::Xna::Framework::Color color, float stroke, Microsoft::Xna::Framework::Color strokeColor)
{
    ActiveFont::Draw(text, position, justify, scale, color, 0.f, Microsoft::Xna::Framework::Color::get_Transparent(), stroke, strokeColor);
}

void ActiveFont::DrawEdgeOutline(System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Vector2 scale, Microsoft::Xna::Framework::Color color, float edgeDepth, Microsoft::Xna::Framework::Color edgeColor, float stroke /* = 0.f*/, Microsoft::Xna::Framework::Color strokeColor /* = System::Default<Microsoft::Xna::Framework::Color>()*/)
{
    ActiveFont::Draw(text, position, justify, scale, color, edgeDepth, edgeColor, stroke, strokeColor);
}

} // namespace Celeste
