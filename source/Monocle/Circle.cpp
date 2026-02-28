#include "Monocle/Circle.h"

#include <system/object.h>
#include <cstdint>

#include "Monocle/Hitbox.h"
#include "Monocle/Grid.h"
#include "Monocle/Draw.h"
#include "Monocle/ColliderList.h"
#include "Monocle/Collide.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(1416260745u, ::Monocle::Circle, ThisTypeBaseTypesInfo);

float Circle::get_Width()
{
    return this->Radius * 2.f;
}

void Circle::set_Width(float value)
{
    this->Radius = value / 2.f;
}

float Circle::get_Height()
{
    return this->Radius * 2.f;
}

void Circle::set_Height(float value)
{
    this->Radius = value / 2.f;
}

float Circle::get_Left()
{
    return this->Position.X - this->Radius;
}

void Circle::set_Left(float value)
{
    this->Position.X = value + this->Radius;
}

float Circle::get_Top()
{
    return this->Position.Y - this->Radius;
}

void Circle::set_Top(float value)
{
    this->Position.Y = value + this->Radius;
}

float Circle::get_Right()
{
    return this->Position.X + this->Radius;
}

void Circle::set_Right(float value)
{
    this->Position.X = value - this->Radius;
}

float Circle::get_Bottom()
{
    return this->Position.Y + this->Radius;
}

void Circle::set_Bottom(float value)
{
    this->Position.Y = value - this->Radius;
}

Circle::Circle(float radius, float x /* = 0.f*/, float y /* = 0.f*/) : Radius(0)
{
    this->Radius = radius;
    this->Position.X = x;
    this->Position.Y = y;
}

System::SharedPtr<Collider> Circle::Clone()
{
    return System::MakeObject<Circle>(this->Radius, this->Position.X, this->Position.Y);
}

void Circle::Render(System::SharedPtr<Camera> camera, Microsoft::Xna::Framework::Color color)
{
    Draw::Circle(Monocle::Collider::get_AbsolutePosition(), this->Radius, color, 4);
}

bool Circle::Collide(Microsoft::Xna::Framework::Vector2 point)
{
    return Monocle::Collide::CircleToPoint(Monocle::Collider::get_AbsolutePosition(), this->Radius, point);
}

bool Circle::Collide(Microsoft::Xna::Framework::Rectangle rect)
{
    return Monocle::Collide::RectToCircle(rect, Monocle::Collider::get_AbsolutePosition(), this->Radius);
}

bool Circle::Collide(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to)
{
    return Monocle::Collide::CircleToLine(Monocle::Collider::get_AbsolutePosition(), this->Radius, from, to);
}

bool Circle::Collide(System::SharedPtr<Circle> circle)
{
    return Microsoft::Xna::Framework::Vector2::DistanceSquared(Monocle::Collider::get_AbsolutePosition(), circle->get_AbsolutePosition()) < (this->Radius + circle->Radius) * (this->Radius + circle->Radius);
}

bool Circle::Collide(System::SharedPtr<Hitbox> hitbox)
{
    return hitbox->Collide(System::MakeSharedPtr(this));
}

bool Circle::Collide(System::SharedPtr<Grid> grid)
{
    return grid->Collide(System::MakeSharedPtr(this));
}

bool Circle::Collide(System::SharedPtr<ColliderList> list)
{
    return list->Collide(System::MakeSharedPtr(this));
}

Circle::~Circle()
{
}

} // namespace Monocle
