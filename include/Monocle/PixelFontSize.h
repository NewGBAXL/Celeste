#pragma once

#include <system/object.h>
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
class MTexture;
class PixelFontCharacter;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename, typename> class Dictionary;
template <typename> class List;
} // namespace Generic
} // namespace Collections
class String;
namespace Text
{
class StringBuilder;
} // namespace Text
} // namespace System

namespace Monocle {

// Token: 0x0200012E RID: 302
class PixelFontSize : public System::Object
{
    typedef PixelFontSize ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<MTexture>>> Textures;
    System::SharedPtr<System::Collections::Generic::Dictionary<int32_t, System::SharedPtr<PixelFontCharacter>>> Characters;
    int32_t LineHeight;
    float Size;
    bool Outline;
    
    System::String AutoNewline(System::String text, int32_t width);
    System::SharedPtr<PixelFontCharacter> Get(int32_t id);
    Microsoft::Xna::Framework::Vector2 Measure(char16_t text);
    Microsoft::Xna::Framework::Vector2 Measure(System::String text);
    float WidthToNextLine(System::String text, int32_t start);
    float HeightOf(System::String text);
    void Draw(char16_t character, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Vector2 scale, Microsoft::Xna::Framework::Color color);
    void Draw(System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Vector2 scale, Microsoft::Xna::Framework::Color color, float edgeDepth, Microsoft::Xna::Framework::Color edgeColor, float stroke, Microsoft::Xna::Framework::Color strokeColor);
    void Draw(System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color);
    void Draw(System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Vector2 scale, Microsoft::Xna::Framework::Color color);
    void DrawOutline(System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Vector2 scale, Microsoft::Xna::Framework::Color color, float stroke, Microsoft::Xna::Framework::Color strokeColor);
    void DrawEdgeOutline(System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Vector2 scale, Microsoft::Xna::Framework::Color color, float edgeDepth, Microsoft::Xna::Framework::Color edgeColor, float stroke = 0.f, Microsoft::Xna::Framework::Color strokeColor = System::Default<Microsoft::Xna::Framework::Color>());
    
    PixelFontSize();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<System::Text::StringBuilder> temp;
    
};

} // namespace Monocle


