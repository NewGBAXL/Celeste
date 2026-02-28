#pragma once

#include <system/string.h>
#include <system/default.h>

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
class Atlas;
class PixelFontSize;
class VirtualTexture;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class List;
} // namespace Generic
} // namespace Collections
namespace Xml
{
class XmlElement;
} // namespace Xml
} // namespace System

namespace Monocle {

// Token: 0x0200012F RID: 303
class PixelFont : public System::Object
{
    typedef PixelFont ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::String Face;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<PixelFontSize>>> Sizes;
    
    PixelFont(System::String face);
    
    System::SharedPtr<PixelFontSize> AddFontSize(System::String path, System::SharedPtr<Atlas> atlas = nullptr, bool outline = false);
    System::SharedPtr<PixelFontSize> AddFontSize(System::String path, System::SharedPtr<System::Xml::XmlElement> data, System::SharedPtr<Atlas> atlas = nullptr, bool outline = false);
    System::SharedPtr<PixelFontSize> Get(float size);
    bool Has(float size);
    void Draw(float baseSize, char16_t character, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Vector2 scale, Microsoft::Xna::Framework::Color color);
    void Draw(float baseSize, System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Vector2 scale, Microsoft::Xna::Framework::Color color, float edgeDepth, Microsoft::Xna::Framework::Color edgeColor, float stroke, Microsoft::Xna::Framework::Color strokeColor);
    void Draw(float baseSize, System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color);
    void Draw(float baseSize, System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Vector2 scale, Microsoft::Xna::Framework::Color color);
    void DrawOutline(float baseSize, System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Vector2 scale, Microsoft::Xna::Framework::Color color, float stroke, Microsoft::Xna::Framework::Color strokeColor);
    void DrawEdgeOutline(float baseSize, System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Vector2 scale, Microsoft::Xna::Framework::Color color, float edgeDepth, Microsoft::Xna::Framework::Color edgeColor, float stroke = 0.f, Microsoft::Xna::Framework::Color strokeColor = System::Default<Microsoft::Xna::Framework::Color>());
    void Dispose();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<VirtualTexture>>> managedTextures;
    
};

} // namespace Monocle


