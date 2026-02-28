#include "Monocle/Draw.h"

#include <system/string.h>
#include <system/nullable.h>

#include "Monocle/VirtualTexture.h"
#include "Monocle/VirtualContent.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Collider.h"
#include "Monocle/Calc.h"

namespace Monocle {

System::SharedPtr<Monocle::Renderer> Draw::pr_Renderer;
System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteBatch> Draw::pr_SpriteBatch;
System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> Draw::pr_DefaultFont;
System::SharedPtr<MTexture> Draw::Particle;
System::SharedPtr<MTexture> Draw::Pixel;
Microsoft::Xna::Framework::Rectangle Draw::rect;

System::SharedPtr<Monocle::Renderer> Draw::get_Renderer()
{
    return pr_Renderer;
}

void Draw::set_Renderer(System::SharedPtr<Monocle::Renderer> value)
{
    pr_Renderer = value;
}

System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteBatch> Draw::get_SpriteBatch()
{
    return pr_SpriteBatch;
}

void Draw::set_SpriteBatch(System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteBatch> value)
{
    pr_SpriteBatch = value;
}

System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> Draw::get_DefaultFont()
{
    return pr_DefaultFont;
}

void Draw::set_DefaultFont(System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> value)
{
    pr_DefaultFont = value;
}

void Draw::Initialize(System::SharedPtr<Microsoft::Xna::Framework::Graphics::GraphicsDevice> graphicsDevice)
{
    Draw::set_SpriteBatch(System::MakeObject<Microsoft::Xna::Framework::Graphics::SpriteBatch>(graphicsDevice));
    Draw::set_DefaultFont(Engine::get_Instance()->get_Content()->Load<System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> >(u"Monocle\\MonocleDefault"));
    Draw::UseDebugPixelTexture();
}

void Draw::UseDebugPixelTexture()
{
    System::SharedPtr<MTexture> parent = System::MakeObject<MTexture>(VirtualContent::CreateTexture(u"debug-pixel", 3, 3, Microsoft::Xna::Framework::Color::get_White()));
    Draw::Pixel = System::MakeObject<MTexture>(parent, 1, 1, 1, 1);
    Draw::Particle = System::MakeObject<MTexture>(parent, 1, 1, 1, 1);
}

void Draw::Point(Microsoft::Xna::Framework::Vector2 at, Microsoft::Xna::Framework::Color color)
{
    Draw::get_SpriteBatch()->Draw(Draw::Pixel->get_Texture()->Texture, at, System::Nullable<Microsoft::Xna::Framework::Rectangle>(Draw::Pixel->get_ClipRect()), color, 0.f, Microsoft::Xna::Framework::Vector2::get_Zero(), 1.f, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void Draw::Line(Microsoft::Xna::Framework::Vector2 start, Microsoft::Xna::Framework::Vector2 end, Microsoft::Xna::Framework::Color color)
{
    Draw::LineAngle(start, Calc::Angle(start, end), Microsoft::Xna::Framework::Vector2::Distance(start, end), color);
}

void Draw::Line(Microsoft::Xna::Framework::Vector2 start, Microsoft::Xna::Framework::Vector2 end, Microsoft::Xna::Framework::Color color, float thickness)
{
    Draw::LineAngle(start, Calc::Angle(start, end), Microsoft::Xna::Framework::Vector2::Distance(start, end), color, thickness);
}

void Draw::Line(float x1, float y1, float x2, float y2, Microsoft::Xna::Framework::Color color)
{
    Draw::Line(Microsoft::Xna::Framework::Vector2(x1, y1), Microsoft::Xna::Framework::Vector2(x2, y2), color);
}

void Draw::Line(float x1, float y1, float x2, float y2, Microsoft::Xna::Framework::Color color, float thickness)
{
    Draw::Line(Microsoft::Xna::Framework::Vector2(x1, y1), Microsoft::Xna::Framework::Vector2(x2, y2), color, thickness);
}

void Draw::LineAngle(Microsoft::Xna::Framework::Vector2 start, float angle, float length, Microsoft::Xna::Framework::Color color)
{
    Draw::get_SpriteBatch()->Draw(Draw::Pixel->get_Texture()->Texture, start, System::Nullable<Microsoft::Xna::Framework::Rectangle>(Draw::Pixel->get_ClipRect()), color, angle, Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Vector2(length, 1.f), Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void Draw::LineAngle(Microsoft::Xna::Framework::Vector2 start, float angle, float length, Microsoft::Xna::Framework::Color color, float thickness)
{
    Draw::get_SpriteBatch()->Draw(Draw::Pixel->get_Texture()->Texture, start, System::Nullable<Microsoft::Xna::Framework::Rectangle>(Draw::Pixel->get_ClipRect()), color, angle, Microsoft::Xna::Framework::Vector2(0.f, 0.5f), Microsoft::Xna::Framework::Vector2(length, thickness), Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void Draw::LineAngle(float startX, float startY, float angle, float length, Microsoft::Xna::Framework::Color color)
{
    Draw::LineAngle(Microsoft::Xna::Framework::Vector2(startX, startY), angle, length, color);
}

void Draw::Circle(Microsoft::Xna::Framework::Vector2 position, float radius, Microsoft::Xna::Framework::Color color, int32_t resolution)
{
    Microsoft::Xna::Framework::Vector2 vector = Microsoft::Xna::Framework::Vector2::get_UnitX() * radius;
    Microsoft::Xna::Framework::Vector2 value = Calc::Perpendicular(vector);
    for (int32_t i = 1; i <= resolution; i++)
    {
        Microsoft::Xna::Framework::Vector2 vector2 = Calc::AngleToVector((float)i * 1.5707964f / (float)resolution, radius);
        Microsoft::Xna::Framework::Vector2 vector3 = Calc::Perpendicular(vector2);
        Draw::Line(position + vector, position + vector2, color);
        Draw::Line(position - vector, position - vector2, color);
        Draw::Line(position + value, position + vector3, color);
        Draw::Line(position - value, position - vector3, color);
        vector = vector2;
        value = vector3;
    }
}

void Draw::Circle(float x, float y, float radius, Microsoft::Xna::Framework::Color color, int32_t resolution)
{
    Draw::Circle(Microsoft::Xna::Framework::Vector2(x, y), radius, color, resolution);
}

void Draw::Circle(Microsoft::Xna::Framework::Vector2 position, float radius, Microsoft::Xna::Framework::Color color, float thickness, int32_t resolution)
{
    Microsoft::Xna::Framework::Vector2 vector = Microsoft::Xna::Framework::Vector2::get_UnitX() * radius;
    Microsoft::Xna::Framework::Vector2 value = Calc::Perpendicular(vector);
    for (int32_t i = 1; i <= resolution; i++)
    {
        Microsoft::Xna::Framework::Vector2 vector2 = Calc::AngleToVector((float)i * 1.5707964f / (float)resolution, radius);
        Microsoft::Xna::Framework::Vector2 vector3 = Calc::Perpendicular(vector2);
        Draw::Line(position + vector, position + vector2, color, thickness);
        Draw::Line(position - vector, position - vector2, color, thickness);
        Draw::Line(position + value, position + vector3, color, thickness);
        Draw::Line(position - value, position - vector3, color, thickness);
        vector = vector2;
        value = vector3;
    }
}

void Draw::Circle(float x, float y, float radius, Microsoft::Xna::Framework::Color color, float thickness, int32_t resolution)
{
    Draw::Circle(Microsoft::Xna::Framework::Vector2(x, y), radius, color, thickness, resolution);
}

void Draw::Rect(float x, float y, float width, float height, Microsoft::Xna::Framework::Color color)
{
    Draw::rect.X = (int32_t)x;
    Draw::rect.Y = (int32_t)y;
    Draw::rect.Width = (int32_t)width;
    Draw::rect.Height = (int32_t)height;
    Draw::get_SpriteBatch()->Draw(Draw::Pixel->get_Texture()->Texture, Draw::rect, System::Nullable<Microsoft::Xna::Framework::Rectangle>(Draw::Pixel->get_ClipRect()), color);
}

void Draw::Rect(Microsoft::Xna::Framework::Vector2 position, float width, float height, Microsoft::Xna::Framework::Color color)
{
    Draw::Rect(position.X, position.Y, width, height, color);
}

void Draw::Rect(Microsoft::Xna::Framework::Rectangle rect, Microsoft::Xna::Framework::Color color)
{
    Draw::rect = rect;
    Draw::get_SpriteBatch()->Draw(Draw::Pixel->get_Texture()->Texture, rect, System::Nullable<Microsoft::Xna::Framework::Rectangle>(Draw::Pixel->get_ClipRect()), color);
}

void Draw::Rect(System::SharedPtr<Collider> collider, Microsoft::Xna::Framework::Color color)
{
    Draw::Rect(collider->get_AbsoluteLeft(), collider->get_AbsoluteTop(), collider->get_Width(), collider->get_Height(), color);
}

void Draw::HollowRect(float x, float y, float width, float height, Microsoft::Xna::Framework::Color color)
{
    Draw::rect.X = (int32_t)x;
    Draw::rect.Y = (int32_t)y;
    Draw::rect.Width = (int32_t)width;
    Draw::rect.Height = 1;
    Draw::get_SpriteBatch()->Draw(Draw::Pixel->get_Texture()->Texture, Draw::rect, System::Nullable<Microsoft::Xna::Framework::Rectangle>(Draw::Pixel->get_ClipRect()), color);
    Draw::rect.Y = Draw::rect.Y + ((int32_t)height - 1);
    Draw::get_SpriteBatch()->Draw(Draw::Pixel->get_Texture()->Texture, Draw::rect, System::Nullable<Microsoft::Xna::Framework::Rectangle>(Draw::Pixel->get_ClipRect()), color);
    Draw::rect.Y = Draw::rect.Y - ((int32_t)height - 1);
    Draw::rect.Width = 1;
    Draw::rect.Height = (int32_t)height;
    Draw::get_SpriteBatch()->Draw(Draw::Pixel->get_Texture()->Texture, Draw::rect, System::Nullable<Microsoft::Xna::Framework::Rectangle>(Draw::Pixel->get_ClipRect()), color);
    Draw::rect.X = Draw::rect.X + ((int32_t)width - 1);
    Draw::get_SpriteBatch()->Draw(Draw::Pixel->get_Texture()->Texture, Draw::rect, System::Nullable<Microsoft::Xna::Framework::Rectangle>(Draw::Pixel->get_ClipRect()), color);
}

void Draw::HollowRect(Microsoft::Xna::Framework::Vector2 position, float width, float height, Microsoft::Xna::Framework::Color color)
{
    Draw::HollowRect(position.X, position.Y, width, height, color);
}

void Draw::HollowRect(Microsoft::Xna::Framework::Rectangle rect, Microsoft::Xna::Framework::Color color)
{
    Draw::HollowRect((float)rect.X, (float)rect.Y, (float)rect.Width, (float)rect.Height, color);
}

void Draw::HollowRect(System::SharedPtr<Collider> collider, Microsoft::Xna::Framework::Color color)
{
    Draw::HollowRect(collider->get_AbsoluteLeft(), collider->get_AbsoluteTop(), collider->get_Width(), collider->get_Height(), color);
}

void Draw::Text(System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> font, System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color)
{
    Draw::get_SpriteBatch()->DrawString(font, text, Calc::Floor(position), color);
}

void Draw::Text(System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> font, System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Vector2 origin, Microsoft::Xna::Framework::Vector2 scale, float rotation)
{
    Draw::get_SpriteBatch()->DrawString(font, text, Calc::Floor(position), color, rotation, origin, scale, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void Draw::TextJustified(System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> font, System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Vector2 justify)
{
    Microsoft::Xna::Framework::Vector2 origin = font->MeasureString(text);
    origin.X *= justify.X;
    origin.Y *= justify.Y;
    Draw::get_SpriteBatch()->DrawString(font, text, Calc::Floor(position), color, 0.f, origin, 1.f, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void Draw::TextJustified(System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> font, System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, float scale, Microsoft::Xna::Framework::Vector2 justify)
{
    Microsoft::Xna::Framework::Vector2 origin = font->MeasureString(text);
    origin.X *= justify.X;
    origin.Y *= justify.Y;
    Draw::get_SpriteBatch()->DrawString(font, text, Calc::Floor(position), color, 0.f, origin, scale, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void Draw::TextCentered(System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> font, System::String text, Microsoft::Xna::Framework::Vector2 position)
{
    Draw::Text(font, text, position - font->MeasureString(text) * 0.5f, Microsoft::Xna::Framework::Color::get_White());
}

void Draw::TextCentered(System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> font, System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color)
{
    Draw::Text(font, text, position - font->MeasureString(text) * 0.5f, color);
}

void Draw::TextCentered(System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> font, System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, float scale)
{
    Draw::Text(font, text, position, color, font->MeasureString(text) * 0.5f, Microsoft::Xna::Framework::Vector2::get_One() * scale, 0.f);
}

void Draw::TextCentered(System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> font, System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, float scale, float rotation)
{
    Draw::Text(font, text, position, color, font->MeasureString(text) * 0.5f, Microsoft::Xna::Framework::Vector2::get_One() * scale, rotation);
}

void Draw::OutlineTextCentered(System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> font, System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, float scale)
{
    Microsoft::Xna::Framework::Vector2 origin = font->MeasureString(text) / 2.f;
    for (int32_t i = -1; i < 2; i++)
    {
        for (int32_t j = -1; j < 2; j++)
        {
            if (i != 0 || j != 0)
            {
                Draw::get_SpriteBatch()->DrawString(font, text, Calc::Floor(position) + Microsoft::Xna::Framework::Vector2((float)i, (float)j), Microsoft::Xna::Framework::Color::get_Black(), 0.f, origin, scale, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
            }
        }
    }
    Draw::get_SpriteBatch()->DrawString(font, text, Calc::Floor(position), color, 0.f, origin, scale, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void Draw::OutlineTextCentered(System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> font, System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Color outlineColor)
{
    Microsoft::Xna::Framework::Vector2 origin = font->MeasureString(text) / 2.f;
    for (int32_t i = -1; i < 2; i++)
    {
        for (int32_t j = -1; j < 2; j++)
        {
            if (i != 0 || j != 0)
            {
                Draw::get_SpriteBatch()->DrawString(font, text, Calc::Floor(position) + Microsoft::Xna::Framework::Vector2((float)i, (float)j), outlineColor, 0.f, origin, 1.f, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
            }
        }
    }
    Draw::get_SpriteBatch()->DrawString(font, text, Calc::Floor(position), color, 0.f, origin, 1.f, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void Draw::OutlineTextCentered(System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> font, System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Color outlineColor, float scale)
{
    Microsoft::Xna::Framework::Vector2 origin = font->MeasureString(text) / 2.f;
    for (int32_t i = -1; i < 2; i++)
    {
        for (int32_t j = -1; j < 2; j++)
        {
            if (i != 0 || j != 0)
            {
                Draw::get_SpriteBatch()->DrawString(font, text, Calc::Floor(position) + Microsoft::Xna::Framework::Vector2((float)i, (float)j), outlineColor, 0.f, origin, scale, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
            }
        }
    }
    Draw::get_SpriteBatch()->DrawString(font, text, Calc::Floor(position), color, 0.f, origin, scale, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void Draw::OutlineTextJustify(System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> font, System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Color outlineColor, Microsoft::Xna::Framework::Vector2 justify)
{
    Microsoft::Xna::Framework::Vector2 origin = font->MeasureString(text) * justify;
    for (int32_t i = -1; i < 2; i++)
    {
        for (int32_t j = -1; j < 2; j++)
        {
            if (i != 0 || j != 0)
            {
                Draw::get_SpriteBatch()->DrawString(font, text, Calc::Floor(position) + Microsoft::Xna::Framework::Vector2((float)i, (float)j), outlineColor, 0.f, origin, 1.f, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
            }
        }
    }
    Draw::get_SpriteBatch()->DrawString(font, text, Calc::Floor(position), color, 0.f, origin, 1.f, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void Draw::OutlineTextJustify(System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> font, System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Color outlineColor, Microsoft::Xna::Framework::Vector2 justify, float scale)
{
    Microsoft::Xna::Framework::Vector2 origin = font->MeasureString(text) * justify;
    for (int32_t i = -1; i < 2; i++)
    {
        for (int32_t j = -1; j < 2; j++)
        {
            if (i != 0 || j != 0)
            {
                Draw::get_SpriteBatch()->DrawString(font, text, Calc::Floor(position) + Microsoft::Xna::Framework::Vector2((float)i, (float)j), outlineColor, 0.f, origin, scale, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
            }
        }
    }
    Draw::get_SpriteBatch()->DrawString(font, text, Calc::Floor(position), color, 0.f, origin, scale, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void Draw::SineTextureH(System::SharedPtr<MTexture> tex, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 origin, Microsoft::Xna::Framework::Vector2 scale, float rotation, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Graphics::SpriteEffects effects, float sineCounter, float amplitude /* = 2.f*/, int32_t sliceSize /* = 2*/, float sliceAdd /* = 0.7853982f*/)
{
    position = Calc::Floor(position);
    Microsoft::Xna::Framework::Rectangle clipRect = tex->get_ClipRect();
    clipRect.Width = sliceSize;
    int32_t num = 0;
    while (clipRect.X < tex->get_ClipRect().X + tex->get_ClipRect().Width)
    {
        Microsoft::Xna::Framework::Vector2 value((float)(sliceSize * num), (float)System::Math::Round(System::Math::Sin((double)(sineCounter + sliceAdd * (float)num)) * (double)amplitude));
        Draw::get_SpriteBatch()->Draw(tex->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(clipRect), color, rotation, origin - value, scale, effects, 0.f);
        num++;
        clipRect.X += sliceSize;
        clipRect.Width = System::Math::Min(sliceSize, tex->get_ClipRect().X + tex->get_ClipRect().Width - clipRect.X);
    }
}

void Draw::SineTextureV(System::SharedPtr<MTexture> tex, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 origin, Microsoft::Xna::Framework::Vector2 scale, float rotation, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Graphics::SpriteEffects effects, float sineCounter, float amplitude /* = 2.f*/, int32_t sliceSize /* = 2*/, float sliceAdd /* = 0.7853982f*/)
{
    position = Calc::Floor(position);
    Microsoft::Xna::Framework::Rectangle clipRect = tex->get_ClipRect();
    clipRect.Height = sliceSize;
    int32_t num = 0;
    while (clipRect.Y < tex->get_ClipRect().Y + tex->get_ClipRect().Height)
    {
        Microsoft::Xna::Framework::Vector2 value((float)System::Math::Round(System::Math::Sin((double)(sineCounter + sliceAdd * (float)num)) * (double)amplitude), (float)(sliceSize * num));
        Draw::get_SpriteBatch()->Draw(tex->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(clipRect), color, rotation, origin - value, scale, effects, 0.f);
        num++;
        clipRect.Y += sliceSize;
        clipRect.Height = System::Math::Min(sliceSize, tex->get_ClipRect().Y + tex->get_ClipRect().Height - clipRect.Y);
    }
}

void Draw::TextureBannerV(System::SharedPtr<MTexture> tex, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 origin, Microsoft::Xna::Framework::Vector2 scale, float rotation, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Graphics::SpriteEffects effects, float sineCounter, float amplitude /* = 2.f*/, int32_t sliceSize /* = 2*/, float sliceAdd /* = 0.7853982f*/)
{
    position = Calc::Floor(position);
    Microsoft::Xna::Framework::Rectangle clipRect = tex->get_ClipRect();
    clipRect.Height = sliceSize;
    int32_t num = 0;
    while (clipRect.Y < tex->get_ClipRect().Y + tex->get_ClipRect().Height)
    {
        float num2 = (float)(clipRect.Y - tex->get_ClipRect().Y) / (float)tex->get_ClipRect().Height;
        clipRect.Height = (int32_t)Microsoft::Xna::Framework::MathHelper::Lerp((float)sliceSize, 1.f, num2);
        clipRect.Height = System::Math::Min(sliceSize, tex->get_ClipRect().Y + tex->get_ClipRect().Height - clipRect.Y);
        Microsoft::Xna::Framework::Vector2 value((float)System::Math::Round(System::Math::Sin((double)(sineCounter + sliceAdd * (float)num)) * (double)amplitude * (double)num2), (float)(clipRect.Y - tex->get_ClipRect().Y));
        Draw::get_SpriteBatch()->Draw(tex->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(clipRect), color, rotation, origin - value, scale, effects, 0.f);
        num++;
        clipRect.Y += clipRect.Height;
    }
}

} // namespace Monocle
