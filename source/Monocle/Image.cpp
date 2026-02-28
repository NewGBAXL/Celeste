#include "Monocle/Image.h"

#include <system/object.h>
#include <system/enum_helpers.h>
#include <cstdint>

#include "Monocle/MTexture.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(550420802u, ::Monocle::Image, ThisTypeBaseTypesInfo);

float Image::get_Width()
{
    return (float)this->Texture->get_Width();
}

float Image::get_Height()
{
    return (float)this->Texture->get_Height();
}

Image::Image(System::SharedPtr<MTexture> texture) : GraphicsComponent(false), TEST(false)
{
    this->Texture = texture;
}

Image::Image(System::SharedPtr<MTexture> texture, bool active) : GraphicsComponent(active), TEST(false)
{
    this->Texture = texture;
}

MEMBER_FUNCTION_MAKE_OBJECT_DEFINITION(Image, CODEPORTING_ARGS(System::SharedPtr<MTexture> texture, bool active), CODEPORTING_ARGS(texture,active));

void Image::Render()
{
    if (this->Texture != nullptr)
    {
        this->Texture->Draw(Monocle::GraphicsComponent::get_RenderPosition(), this->Origin, this->Color, this->Scale, this->Rotation, this->Effects);
    }
}

System::SharedPtr<Image> Image::SetOrigin(float x, float y)
{
    this->Origin.X = x;
    this->Origin.Y = y;
    return System::MakeSharedPtr(this);
}

System::SharedPtr<Image> Image::CenterOrigin()
{
    this->Origin.X = this->get_Width() / 2.f;
    this->Origin.Y = this->get_Height() / 2.f;
    return System::MakeSharedPtr(this);
}

System::SharedPtr<Image> Image::JustifyOrigin(Microsoft::Xna::Framework::Vector2 at)
{
    this->Origin.X = this->get_Width() * at.X;
    this->Origin.Y = this->get_Height() * at.Y;
    return System::MakeSharedPtr(this);
}

System::SharedPtr<Image> Image::JustifyOrigin(float x, float y)
{
    this->Origin.X = this->get_Width() * x;
    this->Origin.Y = this->get_Height() * y;
    return System::MakeSharedPtr(this);
}

System::SharedPtr<Image> Image::SetColor(Microsoft::Xna::Framework::Color color)
{
    this->Color = color;
    return System::MakeSharedPtr(this);
}

Image::~Image()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Image::GetSharedMembers(System::Object::shared_members_type& result) const
{
    GraphicsComponent::GetSharedMembers(result);
    
    result.Add("Monocle::Image::Texture", this->Texture);
}
#endif

} // namespace Monocle
