#include "Monocle/Collider.h"

#include <system/object_ext.h>
#include <system/exceptions.h>
#include <cstdint>

#include "Monocle/Hitbox.h"
#include "Monocle/Grid.h"
#include "Monocle/Entity.h"
#include "Monocle/ColliderList.h"
#include "Monocle/Circle.h"
#include "Monocle/Camera.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(2298738221u, ::Monocle::Collider, ThisTypeBaseTypesInfo);

System::SharedPtr<Monocle::Entity> Collider::get_Entity()
{
    return pr_Entity;
}

void Collider::set_Entity(System::SharedPtr<Monocle::Entity> value)
{
    pr_Entity = value;
}

float Collider::get_CenterX()
{
    return this->get_Left() + this->get_Width() / 2.f;
}

void Collider::set_CenterX(float value)
{
    this->set_Left(value - this->get_Width() / 2.f);
}

float Collider::get_CenterY()
{
    return this->get_Top() + this->get_Height() / 2.f;
}

void Collider::set_CenterY(float value)
{
    this->set_Top(value - this->get_Height() / 2.f);
}

Microsoft::Xna::Framework::Vector2 Collider::get_TopLeft()
{
    return Microsoft::Xna::Framework::Vector2(this->get_Left(), this->get_Top());
}

void Collider::set_TopLeft(Microsoft::Xna::Framework::Vector2 value)
{
    this->set_Left(value.X);
    this->set_Top(value.Y);
}

Microsoft::Xna::Framework::Vector2 Collider::get_TopCenter()
{
    return Microsoft::Xna::Framework::Vector2(this->get_CenterX(), this->get_Top());
}

void Collider::set_TopCenter(Microsoft::Xna::Framework::Vector2 value)
{
    this->set_CenterX(value.X);
    this->set_Top(value.Y);
}

Microsoft::Xna::Framework::Vector2 Collider::get_TopRight()
{
    return Microsoft::Xna::Framework::Vector2(this->get_Right(), this->get_Top());
}

void Collider::set_TopRight(Microsoft::Xna::Framework::Vector2 value)
{
    this->set_Right(value.X);
    this->set_Top(value.Y);
}

Microsoft::Xna::Framework::Vector2 Collider::get_CenterLeft()
{
    return Microsoft::Xna::Framework::Vector2(this->get_Left(), this->get_CenterY());
}

void Collider::set_CenterLeft(Microsoft::Xna::Framework::Vector2 value)
{
    this->set_Left(value.X);
    this->set_CenterY(value.Y);
}

Microsoft::Xna::Framework::Vector2 Collider::get_Center()
{
    return Microsoft::Xna::Framework::Vector2(this->get_CenterX(), this->get_CenterY());
}

void Collider::set_Center(Microsoft::Xna::Framework::Vector2 value)
{
    this->set_CenterX(value.X);
    this->set_CenterY(value.Y);
}

Microsoft::Xna::Framework::Vector2 Collider::get_Size()
{
    return Microsoft::Xna::Framework::Vector2(this->get_Width(), this->get_Height());
}

Microsoft::Xna::Framework::Vector2 Collider::get_HalfSize()
{
    return this->get_Size() * 0.5f;
}

Microsoft::Xna::Framework::Vector2 Collider::get_CenterRight()
{
    return Microsoft::Xna::Framework::Vector2(this->get_Right(), this->get_CenterY());
}

void Collider::set_CenterRight(Microsoft::Xna::Framework::Vector2 value)
{
    this->set_Right(value.X);
    this->set_CenterY(value.Y);
}

Microsoft::Xna::Framework::Vector2 Collider::get_BottomLeft()
{
    return Microsoft::Xna::Framework::Vector2(this->get_Left(), this->get_Bottom());
}

void Collider::set_BottomLeft(Microsoft::Xna::Framework::Vector2 value)
{
    this->set_Left(value.X);
    this->set_Bottom(value.Y);
}

Microsoft::Xna::Framework::Vector2 Collider::get_BottomCenter()
{
    return Microsoft::Xna::Framework::Vector2(this->get_CenterX(), this->get_Bottom());
}

void Collider::set_BottomCenter(Microsoft::Xna::Framework::Vector2 value)
{
    this->set_CenterX(value.X);
    this->set_Bottom(value.Y);
}

Microsoft::Xna::Framework::Vector2 Collider::get_BottomRight()
{
    return Microsoft::Xna::Framework::Vector2(this->get_Right(), this->get_Bottom());
}

void Collider::set_BottomRight(Microsoft::Xna::Framework::Vector2 value)
{
    this->set_Right(value.X);
    this->set_Bottom(value.Y);
}

Microsoft::Xna::Framework::Vector2 Collider::get_AbsolutePosition()
{
    if (this->get_Entity() != nullptr)
    {
        return this->get_Entity()->Position + this->Position;
    }
    return this->Position;
}

float Collider::get_AbsoluteX()
{
    if (this->get_Entity() != nullptr)
    {
        return this->get_Entity()->Position.X + this->Position.X;
    }
    return this->Position.X;
}

float Collider::get_AbsoluteY()
{
    if (this->get_Entity() != nullptr)
    {
        return this->get_Entity()->Position.Y + this->Position.Y;
    }
    return this->Position.Y;
}

float Collider::get_AbsoluteTop()
{
    if (this->get_Entity() != nullptr)
    {
        return this->get_Top() + this->get_Entity()->Position.Y;
    }
    return this->get_Top();
}

float Collider::get_AbsoluteBottom()
{
    if (this->get_Entity() != nullptr)
    {
        return this->get_Bottom() + this->get_Entity()->Position.Y;
    }
    return this->get_Bottom();
}

float Collider::get_AbsoluteLeft()
{
    if (this->get_Entity() != nullptr)
    {
        return this->get_Left() + this->get_Entity()->Position.X;
    }
    return this->get_Left();
}

float Collider::get_AbsoluteRight()
{
    if (this->get_Entity() != nullptr)
    {
        return this->get_Right() + this->get_Entity()->Position.X;
    }
    return this->get_Right();
}

Microsoft::Xna::Framework::Rectangle Collider::get_Bounds()
{
    return Microsoft::Xna::Framework::Rectangle((int32_t)this->get_AbsoluteLeft(), (int32_t)this->get_AbsoluteTop(), (int32_t)this->get_Width(), (int32_t)this->get_Height());
}

void Collider::Added(System::SharedPtr<Monocle::Entity> entity)
{
    this->set_Entity(entity);
}

void Collider::Removed()
{
    this->set_Entity(nullptr);
}

bool Collider::Collide(System::SharedPtr<Monocle::Entity> entity)
{
    return this->Collide(entity->get_Collider());
}

bool Collider::Collide(System::SharedPtr<Collider> collider)
{
    if (System::ObjectExt::Is<Hitbox>(collider))
    {
        return this->Collide(System::AsCast<Monocle::Hitbox>(collider));
    }
    if (System::ObjectExt::Is<Grid>(collider))
    {
        return this->Collide(System::AsCast<Monocle::Grid>(collider));
    }
    if (System::ObjectExt::Is<ColliderList>(collider))
    {
        return this->Collide(System::AsCast<Monocle::ColliderList>(collider));
    }
    if (System::ObjectExt::Is<Circle>(collider))
    {
        return this->Collide(System::AsCast<Monocle::Circle>(collider));
    }
    throw System::Exception(u"Collisions against the collider type are not implemented!");
}

void Collider::CenterOrigin()
{
    this->Position.X = -this->get_Width() / 2.f;
    this->Position.Y = -this->get_Height() / 2.f;
}

void Collider::Render(System::SharedPtr<Camera> camera)
{
    this->Render(camera, Microsoft::Xna::Framework::Color::get_Red());
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Collider::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Monocle::Collider::Position", this->Position);
    result.Add("Monocle::Collider::pr_Entity", this->pr_Entity);
}
#endif

} // namespace Monocle
