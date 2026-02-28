#pragma once

#include "Monocle/GraphicsComponent.h"

namespace Microsoft
{
namespace Xna
{
namespace Framework
{
class Color;
namespace Graphics
{
class SpriteFont;
} // namespace Graphics
} // namespace Framework
} // namespace Xna
} // namespace Microsoft

namespace Monocle {

// Token: 0x020000F8 RID: 248
class Text : public GraphicsComponent
{
    typedef Text ThisType;
    typedef GraphicsComponent BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    enum class HorizontalAlign
    {
        Left,
        Center,
        Right
    };
    
    enum class VerticalAlign
    {
        Top,
        Center,
        Bottom
    };
    
    
public:

    System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> get_Font();
    void set_Font(System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> value);
    System::String get_DrawText();
    void set_DrawText(System::String value);
    Text::HorizontalAlign get_HorizontalOrigin();
    void set_HorizontalOrigin(Text::HorizontalAlign value);
    Text::VerticalAlign get_VerticalOrigin();
    void set_VerticalOrigin(Text::VerticalAlign value);
    float get_Width();
    float get_Height();
    
    Text(System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> font, System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, Text::HorizontalAlign horizontalAlign = Monocle::Text::HorizontalAlign::Center, Text::VerticalAlign verticalAlign = Monocle::Text::VerticalAlign::Center);
    Text(System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> font, System::String text, Microsoft::Xna::Framework::Vector2 position, Text::HorizontalAlign horizontalAlign = Monocle::Text::HorizontalAlign::Center, Text::VerticalAlign verticalAlign = Monocle::Text::VerticalAlign::Center);
    
    void Render() override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> font;
    System::String text;
    Text::HorizontalAlign horizontalOrigin;
    Text::VerticalAlign verticalOrigin;
    Microsoft::Xna::Framework::Vector2 size;
    
    void UpdateSize();
    void UpdateCentering();
    
};

} // namespace Monocle


