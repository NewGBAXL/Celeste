#pragma once

#include <cstdint>

#include "Monocle/Text.h"

namespace Microsoft
{
namespace Xna
{
namespace Framework
{
namespace Graphics
{
class SpriteFont;
} // namespace Graphics
class Vector2;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Text;
} // namespace Monocle
namespace System
{
class String;
} // namespace System

namespace Monocle {

// Token: 0x020000F7 RID: 247
class OutlineText : public Text
{
    typedef OutlineText ThisType;
    typedef Text BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    Microsoft::Xna::Framework::Color OutlineColor;
    int32_t OutlineOffset;
    
    OutlineText(System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> font, System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, Text::HorizontalAlign horizontalAlign = Monocle::Text::HorizontalAlign::Center, Text::VerticalAlign verticalAlign = Monocle::Text::VerticalAlign::Center);
    OutlineText(System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> font, System::String text, Microsoft::Xna::Framework::Vector2 position, Text::HorizontalAlign horizontalAlign = Monocle::Text::HorizontalAlign::Center, Text::VerticalAlign verticalAlign = Monocle::Text::VerticalAlign::Center);
    OutlineText(System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> font, System::String text);
    
    void Render() override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Monocle


