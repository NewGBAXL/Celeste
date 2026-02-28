#include "Monocle/GraphicsComponent.h"

#include "Monocle/Entity.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(2494826297u, ::Monocle::GraphicsComponent, ThisTypeBaseTypesInfo);

float GraphicsComponent::get_X()
{
    return this->Position.X;
}

void GraphicsComponent::set_X(float value)
{
    this->Position.X = value;
}

float GraphicsComponent::get_Y()
{
    return this->Position.Y;
}

void GraphicsComponent::set_Y(float value)
{
    this->Position.Y = value;
}

bool GraphicsComponent::get_FlipX()
{
    return (this->Effects & Microsoft::Xna::Framework::Graphics::SpriteEffects::FlipHorizontally) == Microsoft::Xna::Framework::Graphics::SpriteEffects::FlipHorizontally;
}

void GraphicsComponent::set_FlipX(bool value)
{
    this->Effects = (value ? (this->Effects | Microsoft::Xna::Framework::Graphics::SpriteEffects::FlipHorizontally) : (this->Effects & ~Microsoft::Xna::Framework::Graphics::SpriteEffects::FlipHorizontally));
}

bool GraphicsComponent::get_FlipY()
{
    return (this->Effects & Microsoft::Xna::Framework::Graphics::SpriteEffects::FlipVertically) == Microsoft::Xna::Framework::Graphics::SpriteEffects::FlipVertically;
}

void GraphicsComponent::set_FlipY(bool value)
{
    this->Effects = (value ? (this->Effects | Microsoft::Xna::Framework::Graphics::SpriteEffects::FlipVertically) : (this->Effects & ~Microsoft::Xna::Framework::Graphics::SpriteEffects::FlipVertically));
}

Microsoft::Xna::Framework::Vector2 GraphicsComponent::get_RenderPosition()
{
    return ((Monocle::Component::get_Entity() == nullptr) ? Microsoft::Xna::Framework::Vector2::get_Zero() : Monocle::Component::get_Entity()->Position) + this->Position;
}

void GraphicsComponent::set_RenderPosition(Microsoft::Xna::Framework::Vector2 value)
{
    this->Position = value - ((Monocle::Component::get_Entity() == nullptr) ? Microsoft::Xna::Framework::Vector2::get_Zero() : Monocle::Component::get_Entity()->Position);
}

GraphicsComponent::GraphicsComponent(bool active) : Component(active, true)
    , Scale(Microsoft::Xna::Framework::Vector2::get_One()), Rotation(0)
    , Color(Microsoft::Xna::Framework::Color::get_White())
    , Effects(((Microsoft::Xna::Framework::Graphics::SpriteEffects)0))
{
}

void GraphicsComponent::DrawOutline(int32_t offset /* = 1*/)
{
    this->DrawOutline(Microsoft::Xna::Framework::Color::get_Black(), offset);
}

void GraphicsComponent::DrawOutline(Microsoft::Xna::Framework::Color color, int32_t offset /* = 1*/)
{
    Microsoft::Xna::Framework::Vector2 position = this->Position;
    Microsoft::Xna::Framework::Color color2 = this->Color;
    this->Color = color;
    for (int32_t i = -1; i < 2; i++)
    {
        for (int32_t j = -1; j < 2; j++)
        {
            if (i != 0 || j != 0)
            {
                this->Position = position + Microsoft::Xna::Framework::Vector2((float)(i * offset), (float)(j * offset));
                this->Render();
            }
        }
    }
    this->Position = position;
    this->Color = color2;
}

void GraphicsComponent::DrawSimpleOutline()
{
    Microsoft::Xna::Framework::Vector2 position = this->Position;
    Microsoft::Xna::Framework::Color color = this->Color;
    this->Color = Microsoft::Xna::Framework::Color::get_Black();
    this->Position = position + Microsoft::Xna::Framework::Vector2(-1.f, 0.f);
    this->Render();
    this->Position = position + Microsoft::Xna::Framework::Vector2(0.f, -1.f);
    this->Render();
    this->Position = position + Microsoft::Xna::Framework::Vector2(1.f, 0.f);
    this->Render();
    this->Position = position + Microsoft::Xna::Framework::Vector2(0.f, 1.f);
    this->Render();
    this->Position = position;
    this->Color = color;
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void GraphicsComponent::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Component::GetSharedMembers(result);
    
    result.Add("Monocle::GraphicsComponent::Position", this->Position);
    result.Add("Monocle::GraphicsComponent::Origin", this->Origin);
    result.Add("Monocle::GraphicsComponent::Scale", this->Scale);
    result.Add("Monocle::GraphicsComponent::Color", this->Color);
    result.Add("Monocle::GraphicsComponent::Effects", this->Effects);
}
#endif

} // namespace Monocle
