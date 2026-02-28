#pragma once

#include <system/string.h>
#include <system/enum_helpers.h>
#include <cstdint>

namespace Microsoft
{
namespace Xna
{
namespace Framework
{
class Color;
namespace Graphics
{
enum class SpriteEffects;
} // namespace Graphics
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class VirtualTexture;
} // namespace Monocle

namespace Monocle {

// Token: 0x02000108 RID: 264
class MTexture : public System::Object
{
    typedef MTexture ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::SharedPtr<VirtualTexture> get_Texture();
    Microsoft::Xna::Framework::Rectangle get_ClipRect();
    Microsoft::Xna::Framework::Vector2 get_DrawOffset();
    int32_t get_Width();
    int32_t get_Height();
    Microsoft::Xna::Framework::Vector2 get_Center();
    float get_LeftUV();
    float get_RightUV();
    float get_TopUV();
    float get_BottomUV();
    int32_t get_TotalPixels();
    
    System::String AtlasPath;
    
    MTexture();
    MTexture(System::SharedPtr<VirtualTexture> texture);
    MTexture(System::SharedPtr<MTexture> parent, int32_t x, int32_t y, int32_t width, int32_t height);
    MTexture(System::SharedPtr<MTexture> parent, Microsoft::Xna::Framework::Rectangle clipRect);
    MTexture(System::SharedPtr<MTexture> parent, System::String atlasPath, Microsoft::Xna::Framework::Rectangle clipRect, Microsoft::Xna::Framework::Vector2 drawOffset, int32_t width, int32_t height);
    MTexture(System::SharedPtr<MTexture> parent, System::String atlasPath, Microsoft::Xna::Framework::Rectangle clipRect);
    MTexture(System::SharedPtr<VirtualTexture> texture, Microsoft::Xna::Framework::Vector2 drawOffset, int32_t frameWidth, int32_t frameHeight);
    
    void Unload();
    System::SharedPtr<MTexture> GetSubtexture(int32_t x, int32_t y, int32_t width, int32_t height, System::SharedPtr<MTexture> applyTo = nullptr);
    System::SharedPtr<MTexture> GetSubtexture(Microsoft::Xna::Framework::Rectangle rect);
    Microsoft::Xna::Framework::Rectangle GetRelativeRect(Microsoft::Xna::Framework::Rectangle rect);
    Microsoft::Xna::Framework::Rectangle GetRelativeRect(int32_t x, int32_t y, int32_t width, int32_t height);
    void Draw(Microsoft::Xna::Framework::Vector2 position);
    void Draw(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 origin);
    void Draw(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 origin, Microsoft::Xna::Framework::Color color);
    void Draw(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 origin, Microsoft::Xna::Framework::Color color, float scale);
    void Draw(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 origin, Microsoft::Xna::Framework::Color color, float scale, float rotation);
    void Draw(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 origin, Microsoft::Xna::Framework::Color color, float scale, float rotation, Microsoft::Xna::Framework::Graphics::SpriteEffects flip);
    void Draw(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 origin, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Vector2 scale);
    void Draw(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 origin, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Vector2 scale, float rotation);
    void Draw(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 origin, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Vector2 scale, float rotation, Microsoft::Xna::Framework::Graphics::SpriteEffects flip);
    void Draw(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 origin, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Vector2 scale, float rotation, Microsoft::Xna::Framework::Rectangle clip);
    void DrawCentered(Microsoft::Xna::Framework::Vector2 position);
    void DrawCentered(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color);
    void DrawCentered(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, float scale);
    void DrawCentered(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, float scale, float rotation);
    void DrawCentered(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, float scale, float rotation, Microsoft::Xna::Framework::Graphics::SpriteEffects flip);
    void DrawCentered(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Vector2 scale);
    void DrawCentered(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Vector2 scale, float rotation);
    void DrawCentered(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Vector2 scale, float rotation, Microsoft::Xna::Framework::Graphics::SpriteEffects flip);
    void DrawJustified(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify);
    void DrawJustified(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Color color);
    void DrawJustified(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Color color, float scale);
    void DrawJustified(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Color color, float scale, float rotation);
    void DrawJustified(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Color color, float scale, float rotation, Microsoft::Xna::Framework::Graphics::SpriteEffects flip);
    void DrawJustified(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Vector2 scale);
    void DrawJustified(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Vector2 scale, float rotation);
    void DrawJustified(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Vector2 scale, float rotation, Microsoft::Xna::Framework::Graphics::SpriteEffects flip);
    void DrawOutline(Microsoft::Xna::Framework::Vector2 position);
    void DrawOutline(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 origin);
    void DrawOutline(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 origin, Microsoft::Xna::Framework::Color color);
    void DrawOutline(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 origin, Microsoft::Xna::Framework::Color color, float scale);
    void DrawOutline(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 origin, Microsoft::Xna::Framework::Color color, float scale, float rotation);
    void DrawOutline(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 origin, Microsoft::Xna::Framework::Color color, float scale, float rotation, Microsoft::Xna::Framework::Graphics::SpriteEffects flip);
    void DrawOutline(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 origin, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Vector2 scale);
    void DrawOutline(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 origin, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Vector2 scale, float rotation);
    void DrawOutline(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 origin, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Vector2 scale, float rotation, Microsoft::Xna::Framework::Graphics::SpriteEffects flip);
    void DrawOutlineCentered(Microsoft::Xna::Framework::Vector2 position);
    void DrawOutlineCentered(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color);
    void DrawOutlineCentered(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, float scale);
    void DrawOutlineCentered(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, float scale, float rotation);
    void DrawOutlineCentered(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, float scale, float rotation, Microsoft::Xna::Framework::Graphics::SpriteEffects flip);
    void DrawOutlineCentered(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Vector2 scale);
    void DrawOutlineCentered(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Vector2 scale, float rotation);
    void DrawOutlineCentered(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Vector2 scale, float rotation, Microsoft::Xna::Framework::Graphics::SpriteEffects flip);
    void DrawOutlineJustified(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify);
    void DrawOutlineJustified(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Color color);
    void DrawOutlineJustified(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Color color, float scale);
    void DrawOutlineJustified(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Color color, float scale, float rotation);
    void DrawOutlineJustified(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Color color, float scale, float rotation, Microsoft::Xna::Framework::Graphics::SpriteEffects flip);
    void DrawOutlineJustified(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Vector2 scale);
    void DrawOutlineJustified(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Vector2 scale, float rotation);
    void DrawOutlineJustified(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Vector2 scale, float rotation, Microsoft::Xna::Framework::Graphics::SpriteEffects flip);
    System::String ToString() const override;
    
protected:

    virtual ~MTexture();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<VirtualTexture> pr_Texture;
    
    void set_Texture(System::SharedPtr<VirtualTexture> value);
    
    Microsoft::Xna::Framework::Rectangle pr_ClipRect;
    
    void set_ClipRect(Microsoft::Xna::Framework::Rectangle value);
    
    Microsoft::Xna::Framework::Vector2 pr_DrawOffset;
    
    void set_DrawOffset(Microsoft::Xna::Framework::Vector2 value);
    
    int32_t pr_Width;
    
    void set_Width(int32_t value);
    
    int32_t pr_Height;
    
    void set_Height(int32_t value);
    
    Microsoft::Xna::Framework::Vector2 pr_Center;
    
    void set_Center(Microsoft::Xna::Framework::Vector2 value);
    
    float pr_LeftUV;
    
    void set_LeftUV(float value);
    
    float pr_RightUV;
    
    void set_RightUV(float value);
    
    float pr_TopUV;
    
    void set_TopUV(float value);
    
    float pr_BottomUV;
    
    void set_BottomUV(float value);
    
    void SetUtil();
    System::String ToString_NonConst();
    
};

} // namespace Monocle


