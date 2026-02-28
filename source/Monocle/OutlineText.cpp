#include "Monocle/OutlineText.h"

#include <system/string.h>

#include "Monocle/Draw.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(2410343702u, ::Monocle::OutlineText, ThisTypeBaseTypesInfo);

OutlineText::OutlineText(System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> font, System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, Text::HorizontalAlign horizontalAlign /* = Monocle::Text::HorizontalAlign::Center*/, Text::VerticalAlign verticalAlign /* = Monocle::Text::VerticalAlign::Center*/)
    : Text(font, text, position, color, horizontalAlign, verticalAlign)
    , OutlineColor(Microsoft::Xna::Framework::Color::get_Black()), OutlineOffset(1)
{
}

OutlineText::OutlineText(System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> font, System::String text, Microsoft::Xna::Framework::Vector2 position, Text::HorizontalAlign horizontalAlign /* = Monocle::Text::HorizontalAlign::Center*/, Text::VerticalAlign verticalAlign /* = Monocle::Text::VerticalAlign::Center*/)
    : OutlineText(font, text, position, Microsoft::Xna::Framework::Color::get_White(), horizontalAlign, verticalAlign)
{
}

OutlineText::OutlineText(System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> font, System::String text)
    : OutlineText(font, text, Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Color::get_White(), Monocle::Text::HorizontalAlign::Center, Monocle::Text::VerticalAlign::Center)
{
}

void OutlineText::Render()
{
    for (int32_t i = -1; i < 2; i++)
    {
        for (int32_t j = -1; j < 2; j++)
        {
            if (i != 0 || j != 0)
            {
                Draw::get_SpriteBatch()->DrawString(Monocle::Text::get_Font(), Monocle::Text::get_DrawText(), Monocle::Text::get_RenderPosition() + Microsoft::Xna::Framework::Vector2((float)(i * this->OutlineOffset), (float)(j * this->OutlineOffset)), this->OutlineColor, this->Rotation, this->Origin, this->Scale, this->Effects, 0.f);
            }
        }
    }
    Monocle::Text::Render();
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void OutlineText::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Text::GetSharedMembers(result);
    
    result.Add("Monocle::OutlineText::OutlineColor", this->OutlineColor);
}
#endif

} // namespace Monocle
