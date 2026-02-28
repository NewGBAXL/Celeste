#include "Monocle/Text.h"

#include <system/scope_guard.h>

#include "Monocle/Draw.h"
#include "Monocle/Calc.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(4220762566u, ::Monocle::Text, ThisTypeBaseTypesInfo);

System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> Text::get_Font()
{
    return this->font;
}

void Text::set_Font(System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> value)
{
    this->font = value;
    this->UpdateSize();
}

System::String Text::get_DrawText()
{
    return this->text;
}

void Text::set_DrawText(System::String value)
{
    this->text = value;
    this->UpdateSize();
}

Text::HorizontalAlign Text::get_HorizontalOrigin()
{
    return this->horizontalOrigin;
}

void Text::set_HorizontalOrigin(Text::HorizontalAlign value)
{
    this->horizontalOrigin = value;
    this->UpdateCentering();
}

Text::VerticalAlign Text::get_VerticalOrigin()
{
    return this->verticalOrigin;
}

void Text::set_VerticalOrigin(Text::VerticalAlign value)
{
    this->verticalOrigin = value;
    this->UpdateCentering();
}

float Text::get_Width()
{
    return this->size.X;
}

float Text::get_Height()
{
    return this->size.Y;
}

Text::Text(System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> font, System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, Text::HorizontalAlign horizontalAlign /* = Monocle::Text::HorizontalAlign::Center*/, Text::VerticalAlign verticalAlign /* = Monocle::Text::VerticalAlign::Center*/)
    : GraphicsComponent(false), horizontalOrigin(((Monocle::Text::HorizontalAlign)0))
    , verticalOrigin(((Monocle::Text::VerticalAlign)0))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->font = font;
    this->text = text;
    this->Position = position;
    this->Color = color;
    this->horizontalOrigin = horizontalAlign;
    this->verticalOrigin = verticalAlign;
    this->UpdateSize();
}

Text::Text(System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> font, System::String text, Microsoft::Xna::Framework::Vector2 position, Text::HorizontalAlign horizontalAlign /* = Monocle::Text::HorizontalAlign::Center*/, Text::VerticalAlign verticalAlign /* = Monocle::Text::VerticalAlign::Center*/)
    : Text(font, text, position, Microsoft::Xna::Framework::Color::get_White(), horizontalAlign, verticalAlign)
{
}

void Text::UpdateSize()
{
    this->size = this->font->MeasureString(this->text);
    this->UpdateCentering();
}

void Text::UpdateCentering()
{
    if (this->horizontalOrigin == Monocle::Text::HorizontalAlign::Left)
    {
        this->Origin.X = 0.f;
    }
    else if (this->horizontalOrigin == Monocle::Text::HorizontalAlign::Center)
    {
        this->Origin.X = this->size.X / 2.f;
    }
    else
    {
        this->Origin.X = this->size.X;
    }
    if (this->verticalOrigin == Monocle::Text::VerticalAlign::Top)
    {
        this->Origin.Y = 0.f;
    }
    else if (this->verticalOrigin == Monocle::Text::VerticalAlign::Center)
    {
        this->Origin.Y = this->size.Y / 2.f;
    }
    else
    {
        this->Origin.Y = this->size.Y;
    }
    this->Origin = Calc::Floor(this->Origin);
}

void Text::Render()
{
    Draw::get_SpriteBatch()->DrawString(this->font, this->text, Monocle::GraphicsComponent::get_RenderPosition(), this->Color, this->Rotation, this->Origin, this->Scale, this->Effects, 0.f);
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Text::GetSharedMembers(System::Object::shared_members_type& result) const
{
    GraphicsComponent::GetSharedMembers(result);
    
    result.Add("Monocle::Text::font", this->font);
    result.Add("Monocle::Text::horizontalOrigin", this->horizontalOrigin);
    result.Add("Monocle::Text::verticalOrigin", this->verticalOrigin);
    result.Add("Monocle::Text::size", this->size);
}
#endif

} // namespace Monocle
