#include "Monocle/MTexture.h"

#include <system/string_extra.h>
#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/nullable.h>
#include <system/math.h>
#include <system/array.h>

#include "Monocle/VirtualTexture.h"
#include "Monocle/Draw.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(3980561991u, ::Monocle::MTexture, ThisTypeBaseTypesInfo);

System::SharedPtr<VirtualTexture> MTexture::get_Texture()
{
    return pr_Texture;
}

void MTexture::set_Texture(System::SharedPtr<VirtualTexture> value)
{
    pr_Texture = value;
}

Microsoft::Xna::Framework::Rectangle MTexture::get_ClipRect()
{
    return pr_ClipRect;
}

void MTexture::set_ClipRect(Microsoft::Xna::Framework::Rectangle value)
{
    pr_ClipRect = value;
}

Microsoft::Xna::Framework::Vector2 MTexture::get_DrawOffset()
{
    return pr_DrawOffset;
}

void MTexture::set_DrawOffset(Microsoft::Xna::Framework::Vector2 value)
{
    pr_DrawOffset = value;
}

int32_t MTexture::get_Width()
{
    return pr_Width;
}

void MTexture::set_Width(int32_t value)
{
    pr_Width = value;
}

int32_t MTexture::get_Height()
{
    return pr_Height;
}

void MTexture::set_Height(int32_t value)
{
    pr_Height = value;
}

Microsoft::Xna::Framework::Vector2 MTexture::get_Center()
{
    return pr_Center;
}

void MTexture::set_Center(Microsoft::Xna::Framework::Vector2 value)
{
    pr_Center = value;
}

float MTexture::get_LeftUV()
{
    return pr_LeftUV;
}

void MTexture::set_LeftUV(float value)
{
    pr_LeftUV = value;
}

float MTexture::get_RightUV()
{
    return pr_RightUV;
}

void MTexture::set_RightUV(float value)
{
    pr_RightUV = value;
}

float MTexture::get_TopUV()
{
    return pr_TopUV;
}

void MTexture::set_TopUV(float value)
{
    pr_TopUV = value;
}

float MTexture::get_BottomUV()
{
    return pr_BottomUV;
}

void MTexture::set_BottomUV(float value)
{
    pr_BottomUV = value;
}

int32_t MTexture::get_TotalPixels()
{
    return this->get_Width() * this->get_Height();
}

MTexture::MTexture() : pr_Width(0), pr_Height(0), pr_LeftUV(0), pr_RightUV(0), pr_TopUV(0), pr_BottomUV(0)
{
}

MTexture::MTexture(System::SharedPtr<VirtualTexture> texture) : pr_Width(0), pr_Height(0), pr_LeftUV(0), pr_RightUV(0)
    , pr_TopUV(0), pr_BottomUV(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->set_Texture(texture);
    this->AtlasPath.reset();
    this->set_ClipRect(Microsoft::Xna::Framework::Rectangle(0, 0, this->get_Texture()->get_Width(), this->get_Texture()->get_Height()));
    this->set_DrawOffset(Microsoft::Xna::Framework::Vector2::get_Zero());
    this->set_Width(this->get_ClipRect().Width);
    this->set_Height(this->get_ClipRect().Height);
    this->SetUtil();
}

MTexture::MTexture(System::SharedPtr<MTexture> parent, int32_t x, int32_t y, int32_t width, int32_t height)
    : pr_Width(0), pr_Height(0), pr_LeftUV(0), pr_RightUV(0), pr_TopUV(0), pr_BottomUV(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->set_Texture(parent->get_Texture());
    this->AtlasPath.reset();
    this->set_ClipRect(parent->GetRelativeRect(x, y, width, height));
    this->set_DrawOffset(Microsoft::Xna::Framework::Vector2(-System::Math::Min((float)x - parent->get_DrawOffset().X, 0.f), -System::Math::Min((float)y - parent->get_DrawOffset().Y, 0.f)));
    this->set_Width(width);
    this->set_Height(height);
    this->SetUtil();
}

MTexture::MTexture(System::SharedPtr<MTexture> parent, Microsoft::Xna::Framework::Rectangle clipRect)
    : MTexture(parent, clipRect.X, clipRect.Y, clipRect.Width, clipRect.Height)
{
}

MTexture::MTexture(System::SharedPtr<MTexture> parent, System::String atlasPath, Microsoft::Xna::Framework::Rectangle clipRect, Microsoft::Xna::Framework::Vector2 drawOffset, int32_t width, int32_t height)
    : pr_Width(0), pr_Height(0), pr_LeftUV(0), pr_RightUV(0), pr_TopUV(0), pr_BottomUV(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->set_Texture(parent->get_Texture());
    this->AtlasPath = atlasPath;
    this->set_ClipRect(parent->GetRelativeRect(clipRect));
    this->set_DrawOffset(drawOffset);
    this->set_Width(width);
    this->set_Height(height);
    this->SetUtil();
}

MTexture::MTexture(System::SharedPtr<MTexture> parent, System::String atlasPath, Microsoft::Xna::Framework::Rectangle clipRect)
    : MTexture(parent, clipRect)
{
    this->AtlasPath = atlasPath;
}

MTexture::MTexture(System::SharedPtr<VirtualTexture> texture, Microsoft::Xna::Framework::Vector2 drawOffset, int32_t frameWidth, int32_t frameHeight)
    : pr_Width(0), pr_Height(0), pr_LeftUV(0), pr_RightUV(0), pr_TopUV(0), pr_BottomUV(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->set_Texture(texture);
    this->set_ClipRect(Microsoft::Xna::Framework::Rectangle(0, 0, texture->get_Width(), texture->get_Height()));
    this->set_DrawOffset(drawOffset);
    this->set_Width(frameWidth);
    this->set_Height(frameHeight);
    this->SetUtil();
}

void MTexture::SetUtil()
{
    this->set_Center(Microsoft::Xna::Framework::Vector2((float)this->get_Width(), (float)this->get_Height()) * 0.5f);
    this->set_LeftUV((float)this->get_ClipRect().get_Left() / (float)this->get_Texture()->get_Width());
    this->set_RightUV((float)this->get_ClipRect().get_Right() / (float)this->get_Texture()->get_Width());
    this->set_TopUV((float)this->get_ClipRect().get_Top() / (float)this->get_Texture()->get_Height());
    this->set_BottomUV((float)this->get_ClipRect().get_Bottom() / (float)this->get_Texture()->get_Height());
}

void MTexture::Unload()
{
    this->get_Texture()->Dispose();
    this->set_Texture(nullptr);
}

System::SharedPtr<MTexture> MTexture::GetSubtexture(int32_t x, int32_t y, int32_t width, int32_t height, System::SharedPtr<MTexture> applyTo /* = nullptr*/)
{
    if (applyTo == nullptr)
    {
        return System::MakeObject<MTexture>(System::MakeSharedPtr(this), x, y, width, height);
    }
    applyTo->set_Texture(this->get_Texture());
    applyTo->AtlasPath.reset();
    applyTo->set_ClipRect(this->GetRelativeRect(x, y, width, height));
    applyTo->set_DrawOffset(Microsoft::Xna::Framework::Vector2(-System::Math::Min((float)x - this->get_DrawOffset().X, 0.f), -System::Math::Min((float)y - this->get_DrawOffset().Y, 0.f)));
    applyTo->set_Width(width);
    applyTo->set_Height(height);
    applyTo->SetUtil();
    return applyTo;
}

System::SharedPtr<MTexture> MTexture::GetSubtexture(Microsoft::Xna::Framework::Rectangle rect)
{
    return System::MakeObject<MTexture>(System::MakeSharedPtr(this), rect);
}

System::String MTexture::ToString_NonConst()
{
    if (this->AtlasPath != nullptr)
    {
        return this->AtlasPath;
    }
    if (this->get_Texture()->get_Path() != nullptr)
    {
        return this->get_Texture()->get_Path();
    }
    return System::StringExtra::Concat(System::MakeArray<System::SharedPtr<System::Object>>({System::ExplicitCast<System::Object>(u"Texture ["), System::ExplicitCast<System::Object>(this->get_Texture()->get_Width()), System::ExplicitCast<System::Object>(u", "), System::ExplicitCast<System::Object>(this->get_Texture()->get_Height()), System::ExplicitCast<System::Object>(u"]")}));
}

Microsoft::Xna::Framework::Rectangle MTexture::GetRelativeRect(Microsoft::Xna::Framework::Rectangle rect)
{
    return this->GetRelativeRect(rect.X, rect.Y, rect.Width, rect.Height);
}

Microsoft::Xna::Framework::Rectangle MTexture::GetRelativeRect(int32_t x, int32_t y, int32_t width, int32_t height)
{
    int32_t num = (int32_t)((float)this->get_ClipRect().X - this->get_DrawOffset().X + (float)x);
    int32_t num2 = (int32_t)((float)this->get_ClipRect().Y - this->get_DrawOffset().Y + (float)y);
    int32_t num3 = (int32_t)Microsoft::Xna::Framework::MathHelper::Clamp((float)num, (float)this->get_ClipRect().get_Left(), (float)this->get_ClipRect().get_Right());
    int32_t num4 = (int32_t)Microsoft::Xna::Framework::MathHelper::Clamp((float)num2, (float)this->get_ClipRect().get_Top(), (float)this->get_ClipRect().get_Bottom());
    int32_t width2 = System::Math::Max(0, System::Math::Min(num + width, this->get_ClipRect().get_Right()) - num3);
    int32_t height2 = System::Math::Max(0, System::Math::Min(num2 + height, this->get_ClipRect().get_Bottom()) - num4);
    return Microsoft::Xna::Framework::Rectangle(num3, num4, width2, height2);
}

void MTexture::Draw(Microsoft::Xna::Framework::Vector2 position)
{
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), Microsoft::Xna::Framework::Color::get_White(), 0.f, -this->get_DrawOffset(), 1.f, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void MTexture::Draw(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 origin)
{
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), Microsoft::Xna::Framework::Color::get_White(), 0.f, origin - this->get_DrawOffset(), 1.f, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void MTexture::Draw(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 origin, Microsoft::Xna::Framework::Color color)
{
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), color, 0.f, origin - this->get_DrawOffset(), 1.f, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void MTexture::Draw(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 origin, Microsoft::Xna::Framework::Color color, float scale)
{
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), color, 0.f, origin - this->get_DrawOffset(), scale, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void MTexture::Draw(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 origin, Microsoft::Xna::Framework::Color color, float scale, float rotation)
{
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), color, rotation, origin - this->get_DrawOffset(), scale, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void MTexture::Draw(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 origin, Microsoft::Xna::Framework::Color color, float scale, float rotation, Microsoft::Xna::Framework::Graphics::SpriteEffects flip)
{
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), color, rotation, origin - this->get_DrawOffset(), scale, flip, 0.f);
}

void MTexture::Draw(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 origin, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Vector2 scale)
{
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), color, 0.f, origin - this->get_DrawOffset(), scale, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void MTexture::Draw(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 origin, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Vector2 scale, float rotation)
{
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), color, rotation, origin - this->get_DrawOffset(), scale, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void MTexture::Draw(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 origin, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Vector2 scale, float rotation, Microsoft::Xna::Framework::Graphics::SpriteEffects flip)
{
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), color, rotation, origin - this->get_DrawOffset(), scale, flip, 0.f);
}

void MTexture::Draw(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 origin, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Vector2 scale, float rotation, Microsoft::Xna::Framework::Rectangle clip)
{
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->GetRelativeRect(clip)), color, rotation, origin - this->get_DrawOffset(), scale, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void MTexture::DrawCentered(Microsoft::Xna::Framework::Vector2 position)
{
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), Microsoft::Xna::Framework::Color::get_White(), 0.f, this->get_Center() - this->get_DrawOffset(), 1.f, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void MTexture::DrawCentered(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color)
{
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), color, 0.f, this->get_Center() - this->get_DrawOffset(), 1.f, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void MTexture::DrawCentered(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, float scale)
{
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), color, 0.f, this->get_Center() - this->get_DrawOffset(), scale, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void MTexture::DrawCentered(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, float scale, float rotation)
{
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), color, rotation, this->get_Center() - this->get_DrawOffset(), scale, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void MTexture::DrawCentered(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, float scale, float rotation, Microsoft::Xna::Framework::Graphics::SpriteEffects flip)
{
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), color, rotation, this->get_Center() - this->get_DrawOffset(), scale, flip, 0.f);
}

void MTexture::DrawCentered(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Vector2 scale)
{
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), color, 0.f, this->get_Center() - this->get_DrawOffset(), scale, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void MTexture::DrawCentered(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Vector2 scale, float rotation)
{
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), color, rotation, this->get_Center() - this->get_DrawOffset(), scale, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void MTexture::DrawCentered(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Vector2 scale, float rotation, Microsoft::Xna::Framework::Graphics::SpriteEffects flip)
{
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), color, rotation, this->get_Center() - this->get_DrawOffset(), scale, flip, 0.f);
}

void MTexture::DrawJustified(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify)
{
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), Microsoft::Xna::Framework::Color::get_White(), 0.f, Microsoft::Xna::Framework::Vector2((float)this->get_Width() * justify.X, (float)this->get_Height() * justify.Y) - this->get_DrawOffset(), 1.f, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void MTexture::DrawJustified(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Color color)
{
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), color, 0.f, Microsoft::Xna::Framework::Vector2((float)this->get_Width() * justify.X, (float)this->get_Height() * justify.Y) - this->get_DrawOffset(), 1.f, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void MTexture::DrawJustified(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Color color, float scale)
{
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), color, 0.f, Microsoft::Xna::Framework::Vector2((float)this->get_Width() * justify.X, (float)this->get_Height() * justify.Y) - this->get_DrawOffset(), scale, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void MTexture::DrawJustified(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Color color, float scale, float rotation)
{
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), color, rotation, Microsoft::Xna::Framework::Vector2((float)this->get_Width() * justify.X, (float)this->get_Height() * justify.Y) - this->get_DrawOffset(), scale, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void MTexture::DrawJustified(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Color color, float scale, float rotation, Microsoft::Xna::Framework::Graphics::SpriteEffects flip)
{
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), color, rotation, Microsoft::Xna::Framework::Vector2((float)this->get_Width() * justify.X, (float)this->get_Height() * justify.Y) - this->get_DrawOffset(), scale, flip, 0.f);
}

void MTexture::DrawJustified(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Vector2 scale)
{
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), color, 0.f, Microsoft::Xna::Framework::Vector2((float)this->get_Width() * justify.X, (float)this->get_Height() * justify.Y) - this->get_DrawOffset(), scale, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void MTexture::DrawJustified(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Vector2 scale, float rotation)
{
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), color, rotation, Microsoft::Xna::Framework::Vector2((float)this->get_Width() * justify.X, (float)this->get_Height() * justify.Y) - this->get_DrawOffset(), scale, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void MTexture::DrawJustified(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Vector2 scale, float rotation, Microsoft::Xna::Framework::Graphics::SpriteEffects flip)
{
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), color, rotation, Microsoft::Xna::Framework::Vector2((float)this->get_Width() * justify.X, (float)this->get_Height() * justify.Y) - this->get_DrawOffset(), scale, flip, 0.f);
}

void MTexture::DrawOutline(Microsoft::Xna::Framework::Vector2 position)
{
    for (int32_t i = -1; i <= 1; i++)
    {
        for (int32_t j = -1; j <= 1; j++)
        {
            if (i != 0 || j != 0)
            {
                Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position + Microsoft::Xna::Framework::Vector2((float)i, (float)j), System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), Microsoft::Xna::Framework::Color::get_Black(), 0.f, -this->get_DrawOffset(), 1.f, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
            }
        }
    }
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), Microsoft::Xna::Framework::Color::get_White(), 0.f, -this->get_DrawOffset(), 1.f, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void MTexture::DrawOutline(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 origin)
{
    for (int32_t i = -1; i <= 1; i++)
    {
        for (int32_t j = -1; j <= 1; j++)
        {
            if (i != 0 || j != 0)
            {
                Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position + Microsoft::Xna::Framework::Vector2((float)i, (float)j), System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), Microsoft::Xna::Framework::Color::get_Black(), 0.f, origin - this->get_DrawOffset(), 1.f, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
            }
        }
    }
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), Microsoft::Xna::Framework::Color::get_White(), 0.f, origin - this->get_DrawOffset(), 1.f, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void MTexture::DrawOutline(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 origin, Microsoft::Xna::Framework::Color color)
{
    for (int32_t i = -1; i <= 1; i++)
    {
        for (int32_t j = -1; j <= 1; j++)
        {
            if (i != 0 || j != 0)
            {
                Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position + Microsoft::Xna::Framework::Vector2((float)i, (float)j), System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), Microsoft::Xna::Framework::Color::get_Black(), 0.f, origin - this->get_DrawOffset(), 1.f, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
            }
        }
    }
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), color, 0.f, origin - this->get_DrawOffset(), 1.f, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void MTexture::DrawOutline(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 origin, Microsoft::Xna::Framework::Color color, float scale)
{
    for (int32_t i = -1; i <= 1; i++)
    {
        for (int32_t j = -1; j <= 1; j++)
        {
            if (i != 0 || j != 0)
            {
                Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position + Microsoft::Xna::Framework::Vector2((float)i, (float)j), System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), Microsoft::Xna::Framework::Color::get_Black(), 0.f, origin - this->get_DrawOffset(), scale, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
            }
        }
    }
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), color, 0.f, origin - this->get_DrawOffset(), scale, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void MTexture::DrawOutline(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 origin, Microsoft::Xna::Framework::Color color, float scale, float rotation)
{
    for (int32_t i = -1; i <= 1; i++)
    {
        for (int32_t j = -1; j <= 1; j++)
        {
            if (i != 0 || j != 0)
            {
                Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position + Microsoft::Xna::Framework::Vector2((float)i, (float)j), System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), Microsoft::Xna::Framework::Color::get_Black(), rotation, origin - this->get_DrawOffset(), scale, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
            }
        }
    }
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), color, rotation, origin - this->get_DrawOffset(), scale, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void MTexture::DrawOutline(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 origin, Microsoft::Xna::Framework::Color color, float scale, float rotation, Microsoft::Xna::Framework::Graphics::SpriteEffects flip)
{
    for (int32_t i = -1; i <= 1; i++)
    {
        for (int32_t j = -1; j <= 1; j++)
        {
            if (i != 0 || j != 0)
            {
                Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position + Microsoft::Xna::Framework::Vector2((float)i, (float)j), System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), Microsoft::Xna::Framework::Color::get_Black(), rotation, origin - this->get_DrawOffset(), scale, flip, 0.f);
            }
        }
    }
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), color, rotation, origin - this->get_DrawOffset(), scale, flip, 0.f);
}

void MTexture::DrawOutline(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 origin, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Vector2 scale)
{
    for (int32_t i = -1; i <= 1; i++)
    {
        for (int32_t j = -1; j <= 1; j++)
        {
            if (i != 0 || j != 0)
            {
                Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position + Microsoft::Xna::Framework::Vector2((float)i, (float)j), System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), Microsoft::Xna::Framework::Color::get_Black(), 0.f, origin - this->get_DrawOffset(), scale, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
            }
        }
    }
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), color, 0.f, origin - this->get_DrawOffset(), scale, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void MTexture::DrawOutline(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 origin, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Vector2 scale, float rotation)
{
    for (int32_t i = -1; i <= 1; i++)
    {
        for (int32_t j = -1; j <= 1; j++)
        {
            if (i != 0 || j != 0)
            {
                Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position + Microsoft::Xna::Framework::Vector2((float)i, (float)j), System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), Microsoft::Xna::Framework::Color::get_Black(), rotation, origin - this->get_DrawOffset(), scale, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
            }
        }
    }
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), color, rotation, origin - this->get_DrawOffset(), scale, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void MTexture::DrawOutline(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 origin, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Vector2 scale, float rotation, Microsoft::Xna::Framework::Graphics::SpriteEffects flip)
{
    for (int32_t i = -1; i <= 1; i++)
    {
        for (int32_t j = -1; j <= 1; j++)
        {
            if (i != 0 || j != 0)
            {
                Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position + Microsoft::Xna::Framework::Vector2((float)i, (float)j), System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), Microsoft::Xna::Framework::Color::get_Black(), rotation, origin - this->get_DrawOffset(), scale, flip, 0.f);
            }
        }
    }
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), color, rotation, origin - this->get_DrawOffset(), scale, flip, 0.f);
}

void MTexture::DrawOutlineCentered(Microsoft::Xna::Framework::Vector2 position)
{
    for (int32_t i = -1; i <= 1; i++)
    {
        for (int32_t j = -1; j <= 1; j++)
        {
            if (i != 0 || j != 0)
            {
                Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position + Microsoft::Xna::Framework::Vector2((float)i, (float)j), System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), Microsoft::Xna::Framework::Color::get_Black(), 0.f, this->get_Center() - this->get_DrawOffset(), 1.f, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
            }
        }
    }
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), Microsoft::Xna::Framework::Color::get_White(), 0.f, this->get_Center() - this->get_DrawOffset(), 1.f, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void MTexture::DrawOutlineCentered(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color)
{
    for (int32_t i = -1; i <= 1; i++)
    {
        for (int32_t j = -1; j <= 1; j++)
        {
            if (i != 0 || j != 0)
            {
                Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position + Microsoft::Xna::Framework::Vector2((float)i, (float)j), System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), Microsoft::Xna::Framework::Color::get_Black(), 0.f, this->get_Center() - this->get_DrawOffset(), 1.f, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
            }
        }
    }
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), color, 0.f, this->get_Center() - this->get_DrawOffset(), 1.f, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void MTexture::DrawOutlineCentered(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, float scale)
{
    for (int32_t i = -1; i <= 1; i++)
    {
        for (int32_t j = -1; j <= 1; j++)
        {
            if (i != 0 || j != 0)
            {
                Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position + Microsoft::Xna::Framework::Vector2((float)i, (float)j), System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), Microsoft::Xna::Framework::Color::get_Black(), 0.f, this->get_Center() - this->get_DrawOffset(), scale, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
            }
        }
    }
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), color, 0.f, this->get_Center() - this->get_DrawOffset(), scale, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void MTexture::DrawOutlineCentered(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, float scale, float rotation)
{
    for (int32_t i = -1; i <= 1; i++)
    {
        for (int32_t j = -1; j <= 1; j++)
        {
            if (i != 0 || j != 0)
            {
                Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position + Microsoft::Xna::Framework::Vector2((float)i, (float)j), System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), Microsoft::Xna::Framework::Color::get_Black(), rotation, this->get_Center() - this->get_DrawOffset(), scale, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
            }
        }
    }
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), color, rotation, this->get_Center() - this->get_DrawOffset(), scale, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void MTexture::DrawOutlineCentered(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, float scale, float rotation, Microsoft::Xna::Framework::Graphics::SpriteEffects flip)
{
    for (int32_t i = -1; i <= 1; i++)
    {
        for (int32_t j = -1; j <= 1; j++)
        {
            if (i != 0 || j != 0)
            {
                Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position + Microsoft::Xna::Framework::Vector2((float)i, (float)j), System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), Microsoft::Xna::Framework::Color::get_Black(), rotation, this->get_Center() - this->get_DrawOffset(), scale, flip, 0.f);
            }
        }
    }
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), color, rotation, this->get_Center() - this->get_DrawOffset(), scale, flip, 0.f);
}

void MTexture::DrawOutlineCentered(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Vector2 scale)
{
    for (int32_t i = -1; i <= 1; i++)
    {
        for (int32_t j = -1; j <= 1; j++)
        {
            if (i != 0 || j != 0)
            {
                Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position + Microsoft::Xna::Framework::Vector2((float)i, (float)j), System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), Microsoft::Xna::Framework::Color::get_Black(), 0.f, this->get_Center() - this->get_DrawOffset(), scale, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
            }
        }
    }
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), color, 0.f, this->get_Center() - this->get_DrawOffset(), scale, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void MTexture::DrawOutlineCentered(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Vector2 scale, float rotation)
{
    for (int32_t i = -1; i <= 1; i++)
    {
        for (int32_t j = -1; j <= 1; j++)
        {
            if (i != 0 || j != 0)
            {
                Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position + Microsoft::Xna::Framework::Vector2((float)i, (float)j), System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), Microsoft::Xna::Framework::Color::get_Black(), rotation, this->get_Center() - this->get_DrawOffset(), scale, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
            }
        }
    }
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), color, rotation, this->get_Center() - this->get_DrawOffset(), scale, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void MTexture::DrawOutlineCentered(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Vector2 scale, float rotation, Microsoft::Xna::Framework::Graphics::SpriteEffects flip)
{
    for (int32_t i = -1; i <= 1; i++)
    {
        for (int32_t j = -1; j <= 1; j++)
        {
            if (i != 0 || j != 0)
            {
                Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position + Microsoft::Xna::Framework::Vector2((float)i, (float)j), System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), Microsoft::Xna::Framework::Color::get_Black(), rotation, this->get_Center() - this->get_DrawOffset(), scale, flip, 0.f);
            }
        }
    }
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), color, rotation, this->get_Center() - this->get_DrawOffset(), scale, flip, 0.f);
}

void MTexture::DrawOutlineJustified(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify)
{
    for (int32_t i = -1; i <= 1; i++)
    {
        for (int32_t j = -1; j <= 1; j++)
        {
            if (i != 0 || j != 0)
            {
                Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position + Microsoft::Xna::Framework::Vector2((float)i, (float)j), System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), Microsoft::Xna::Framework::Color::get_Black(), 0.f, Microsoft::Xna::Framework::Vector2((float)this->get_Width() * justify.X, (float)this->get_Height() * justify.Y) - this->get_DrawOffset(), 1.f, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
            }
        }
    }
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), Microsoft::Xna::Framework::Color::get_White(), 0.f, Microsoft::Xna::Framework::Vector2((float)this->get_Width() * justify.X, (float)this->get_Height() * justify.Y) - this->get_DrawOffset(), 1.f, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void MTexture::DrawOutlineJustified(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Color color)
{
    for (int32_t i = -1; i <= 1; i++)
    {
        for (int32_t j = -1; j <= 1; j++)
        {
            if (i != 0 || j != 0)
            {
                Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position + Microsoft::Xna::Framework::Vector2((float)i, (float)j), System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), Microsoft::Xna::Framework::Color::get_Black(), 0.f, Microsoft::Xna::Framework::Vector2((float)this->get_Width() * justify.X, (float)this->get_Height() * justify.Y) - this->get_DrawOffset(), 1.f, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
            }
        }
    }
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), color, 0.f, Microsoft::Xna::Framework::Vector2((float)this->get_Width() * justify.X, (float)this->get_Height() * justify.Y) - this->get_DrawOffset(), 1.f, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void MTexture::DrawOutlineJustified(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Color color, float scale)
{
    for (int32_t i = -1; i <= 1; i++)
    {
        for (int32_t j = -1; j <= 1; j++)
        {
            if (i != 0 || j != 0)
            {
                Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position + Microsoft::Xna::Framework::Vector2((float)i, (float)j), System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), Microsoft::Xna::Framework::Color::get_Black(), 0.f, Microsoft::Xna::Framework::Vector2((float)this->get_Width() * justify.X, (float)this->get_Height() * justify.Y) - this->get_DrawOffset(), scale, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
            }
        }
    }
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), color, 0.f, Microsoft::Xna::Framework::Vector2((float)this->get_Width() * justify.X, (float)this->get_Height() * justify.Y) - this->get_DrawOffset(), scale, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void MTexture::DrawOutlineJustified(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Color color, float scale, float rotation)
{
    for (int32_t i = -1; i <= 1; i++)
    {
        for (int32_t j = -1; j <= 1; j++)
        {
            if (i != 0 || j != 0)
            {
                Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position + Microsoft::Xna::Framework::Vector2((float)i, (float)j), System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), Microsoft::Xna::Framework::Color::get_Black(), rotation, Microsoft::Xna::Framework::Vector2((float)this->get_Width() * justify.X, (float)this->get_Height() * justify.Y) - this->get_DrawOffset(), scale, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
            }
        }
    }
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), color, rotation, Microsoft::Xna::Framework::Vector2((float)this->get_Width() * justify.X, (float)this->get_Height() * justify.Y) - this->get_DrawOffset(), scale, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void MTexture::DrawOutlineJustified(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Color color, float scale, float rotation, Microsoft::Xna::Framework::Graphics::SpriteEffects flip)
{
    for (int32_t i = -1; i <= 1; i++)
    {
        for (int32_t j = -1; j <= 1; j++)
        {
            if (i != 0 || j != 0)
            {
                Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position + Microsoft::Xna::Framework::Vector2((float)i, (float)j), System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), Microsoft::Xna::Framework::Color::get_Black(), rotation, Microsoft::Xna::Framework::Vector2((float)this->get_Width() * justify.X, (float)this->get_Height() * justify.Y) - this->get_DrawOffset(), scale, flip, 0.f);
            }
        }
    }
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), color, rotation, Microsoft::Xna::Framework::Vector2((float)this->get_Width() * justify.X, (float)this->get_Height() * justify.Y) - this->get_DrawOffset(), scale, flip, 0.f);
}

void MTexture::DrawOutlineJustified(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Vector2 scale)
{
    for (int32_t i = -1; i <= 1; i++)
    {
        for (int32_t j = -1; j <= 1; j++)
        {
            if (i != 0 || j != 0)
            {
                Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position + Microsoft::Xna::Framework::Vector2((float)i, (float)j), System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), Microsoft::Xna::Framework::Color::get_Black(), 0.f, Microsoft::Xna::Framework::Vector2((float)this->get_Width() * justify.X, (float)this->get_Height() * justify.Y) - this->get_DrawOffset(), scale, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
            }
        }
    }
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), color, 0.f, Microsoft::Xna::Framework::Vector2((float)this->get_Width() * justify.X, (float)this->get_Height() * justify.Y) - this->get_DrawOffset(), scale, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void MTexture::DrawOutlineJustified(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Vector2 scale, float rotation)
{
    for (int32_t i = -1; i <= 1; i++)
    {
        for (int32_t j = -1; j <= 1; j++)
        {
            if (i != 0 || j != 0)
            {
                Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position + Microsoft::Xna::Framework::Vector2((float)i, (float)j), System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), Microsoft::Xna::Framework::Color::get_Black(), rotation, Microsoft::Xna::Framework::Vector2((float)this->get_Width() * justify.X, (float)this->get_Height() * justify.Y) - this->get_DrawOffset(), scale, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
            }
        }
    }
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), color, rotation, Microsoft::Xna::Framework::Vector2((float)this->get_Width() * justify.X, (float)this->get_Height() * justify.Y) - this->get_DrawOffset(), scale, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void MTexture::DrawOutlineJustified(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Vector2 scale, float rotation, Microsoft::Xna::Framework::Graphics::SpriteEffects flip)
{
    for (int32_t i = -1; i <= 1; i++)
    {
        for (int32_t j = -1; j <= 1; j++)
        {
            if (i != 0 || j != 0)
            {
                Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position + Microsoft::Xna::Framework::Vector2((float)i, (float)j), System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), Microsoft::Xna::Framework::Color::get_Black(), rotation, Microsoft::Xna::Framework::Vector2((float)this->get_Width() * justify.X, (float)this->get_Height() * justify.Y) - this->get_DrawOffset(), scale, flip, 0.f);
            }
        }
    }
    Monocle::Draw::get_SpriteBatch()->Draw(this->get_Texture()->Texture, position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->get_ClipRect()), color, rotation, Microsoft::Xna::Framework::Vector2((float)this->get_Width() * justify.X, (float)this->get_Height() * justify.Y) - this->get_DrawOffset(), scale, flip, 0.f);
}

MTexture::~MTexture()
{
}

System::String MTexture::ToString() const
{
    using Type = typename std::remove_const<typename std::remove_reference<decltype(*this)>::type>::type;
    using TypePtr = typename std::add_pointer<Type>::type;
    return const_cast<TypePtr>(this)->ToString_NonConst();
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void MTexture::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Monocle::MTexture::pr_Texture", this->pr_Texture);
    result.Add("Monocle::MTexture::pr_ClipRect", this->pr_ClipRect);
    result.Add("Monocle::MTexture::pr_DrawOffset", this->pr_DrawOffset);
    result.Add("Monocle::MTexture::pr_Center", this->pr_Center);
}
#endif

} // namespace Monocle
