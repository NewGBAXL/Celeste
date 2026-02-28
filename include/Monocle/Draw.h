#pragma once

#include <system/object.h>
#include <system/enum_helpers.h>
#include <cstdint>

#include "Monocle/Renderer.h"

namespace Microsoft
{
namespace Xna
{
namespace Framework
{
class Color;
namespace Graphics
{
class GraphicsDevice;
enum class SpriteEffects;
} // namespace Graphics
class Vector2;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Collider;
class Engine;
class MTexture;
class RendererList;
} // namespace Monocle
namespace System
{
class String;
} // namespace System

namespace Monocle {

// Token: 0x02000129 RID: 297
class Draw
{
    typedef Draw ThisType;
    
    friend class Engine;
    friend class RendererList;
    
public:

    static System::SharedPtr<Monocle::Renderer> get_Renderer();
    static System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteBatch> get_SpriteBatch();
    static System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> get_DefaultFont();
    
    static System::SharedPtr<MTexture> Particle;
    static System::SharedPtr<MTexture> Pixel;
    
    static void UseDebugPixelTexture();
    static void Point(Microsoft::Xna::Framework::Vector2 at, Microsoft::Xna::Framework::Color color);
    static void Line(Microsoft::Xna::Framework::Vector2 start, Microsoft::Xna::Framework::Vector2 end, Microsoft::Xna::Framework::Color color);
    static void Line(Microsoft::Xna::Framework::Vector2 start, Microsoft::Xna::Framework::Vector2 end, Microsoft::Xna::Framework::Color color, float thickness);
    static void Line(float x1, float y1, float x2, float y2, Microsoft::Xna::Framework::Color color);
    static void Line(float x1, float y1, float x2, float y2, Microsoft::Xna::Framework::Color color, float thickness);
    static void LineAngle(Microsoft::Xna::Framework::Vector2 start, float angle, float length, Microsoft::Xna::Framework::Color color);
    static void LineAngle(Microsoft::Xna::Framework::Vector2 start, float angle, float length, Microsoft::Xna::Framework::Color color, float thickness);
    static void LineAngle(float startX, float startY, float angle, float length, Microsoft::Xna::Framework::Color color);
    static void Circle(Microsoft::Xna::Framework::Vector2 position, float radius, Microsoft::Xna::Framework::Color color, int32_t resolution);
    static void Circle(float x, float y, float radius, Microsoft::Xna::Framework::Color color, int32_t resolution);
    static void Circle(Microsoft::Xna::Framework::Vector2 position, float radius, Microsoft::Xna::Framework::Color color, float thickness, int32_t resolution);
    static void Circle(float x, float y, float radius, Microsoft::Xna::Framework::Color color, float thickness, int32_t resolution);
    static void Rect(float x, float y, float width, float height, Microsoft::Xna::Framework::Color color);
    static void Rect(Microsoft::Xna::Framework::Vector2 position, float width, float height, Microsoft::Xna::Framework::Color color);
    static void Rect(Microsoft::Xna::Framework::Rectangle rect, Microsoft::Xna::Framework::Color color);
    static void Rect(System::SharedPtr<Collider> collider, Microsoft::Xna::Framework::Color color);
    static void HollowRect(float x, float y, float width, float height, Microsoft::Xna::Framework::Color color);
    static void HollowRect(Microsoft::Xna::Framework::Vector2 position, float width, float height, Microsoft::Xna::Framework::Color color);
    static void HollowRect(Microsoft::Xna::Framework::Rectangle rect, Microsoft::Xna::Framework::Color color);
    static void HollowRect(System::SharedPtr<Collider> collider, Microsoft::Xna::Framework::Color color);
    static void Text(System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> font, System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color);
    static void Text(System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> font, System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Vector2 origin, Microsoft::Xna::Framework::Vector2 scale, float rotation);
    static void TextJustified(System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> font, System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Vector2 justify);
    static void TextJustified(System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> font, System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, float scale, Microsoft::Xna::Framework::Vector2 justify);
    static void TextCentered(System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> font, System::String text, Microsoft::Xna::Framework::Vector2 position);
    static void TextCentered(System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> font, System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color);
    static void TextCentered(System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> font, System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, float scale);
    static void TextCentered(System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> font, System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, float scale, float rotation);
    static void OutlineTextCentered(System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> font, System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, float scale);
    static void OutlineTextCentered(System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> font, System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Color outlineColor);
    static void OutlineTextCentered(System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> font, System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Color outlineColor, float scale);
    static void OutlineTextJustify(System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> font, System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Color outlineColor, Microsoft::Xna::Framework::Vector2 justify);
    static void OutlineTextJustify(System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> font, System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Color outlineColor, Microsoft::Xna::Framework::Vector2 justify, float scale);
    static void SineTextureH(System::SharedPtr<MTexture> tex, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 origin, Microsoft::Xna::Framework::Vector2 scale, float rotation, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Graphics::SpriteEffects effects, float sineCounter, float amplitude = 2.f, int32_t sliceSize = 2, float sliceAdd = 0.7853982f);
    static void SineTextureV(System::SharedPtr<MTexture> tex, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 origin, Microsoft::Xna::Framework::Vector2 scale, float rotation, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Graphics::SpriteEffects effects, float sineCounter, float amplitude = 2.f, int32_t sliceSize = 2, float sliceAdd = 0.7853982f);
    static void TextureBannerV(System::SharedPtr<MTexture> tex, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 origin, Microsoft::Xna::Framework::Vector2 scale, float rotation, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Graphics::SpriteEffects effects, float sineCounter, float amplitude = 2.f, int32_t sliceSize = 2, float sliceAdd = 0.7853982f);
    
protected:

    static void set_Renderer(System::SharedPtr<Monocle::Renderer> value);
    
    static void Initialize(System::SharedPtr<Microsoft::Xna::Framework::Graphics::GraphicsDevice> graphicsDevice);
    
private:

    static System::SharedPtr<Monocle::Renderer> pr_Renderer;
    static System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteBatch> pr_SpriteBatch;
    
    static void set_SpriteBatch(System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteBatch> value);
    
    static System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> pr_DefaultFont;
    
    static void set_DefaultFont(System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> value);
    
    static Microsoft::Xna::Framework::Rectangle rect;
    
public:
    Draw() = delete;
};

} // namespace Monocle


