#include "Monocle/Hitbox.h"

#include "Monocle/Grid.h"
#include "Monocle/Draw.h"
#include "Monocle/ColliderList.h"
#include "Monocle/Collide.h"
#include "Monocle/Circle.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(534439313u, ::Monocle::Hitbox, ThisTypeBaseTypesInfo);

float Hitbox::get_Width()
{
    return this->width;
}

void Hitbox::set_Width(float value)
{
    this->width = value;
}

float Hitbox::get_Height()
{
    return this->height;
}

void Hitbox::set_Height(float value)
{
    this->height = value;
}

float Hitbox::get_Left()
{
    return this->Position.X;
}

void Hitbox::set_Left(float value)
{
    this->Position.X = value;
}

float Hitbox::get_Top()
{
    return this->Position.Y;
}

void Hitbox::set_Top(float value)
{
    this->Position.Y = value;
}

float Hitbox::get_Right()
{
    return this->Position.X + this->get_Width();
}

void Hitbox::set_Right(float value)
{
    this->Position.X = value - this->get_Width();
}

float Hitbox::get_Bottom()
{
    return this->Position.Y + this->get_Height();
}

void Hitbox::set_Bottom(float value)
{
    this->Position.Y = value - this->get_Height();
}

Hitbox::Hitbox(float width, float height, float x /* = 0.f*/, float y /* = 0.f*/) : width(0), height(0)
{
    this->width = width;
    this->height = height;
    this->Position.X = x;
    this->Position.Y = y;
}

bool Hitbox::Intersects(System::SharedPtr<Hitbox> hitbox)
{
    return Monocle::Collider::get_AbsoluteLeft() < hitbox->get_AbsoluteRight() && Monocle::Collider::get_AbsoluteRight() > hitbox->get_AbsoluteLeft() && Monocle::Collider::get_AbsoluteBottom() > hitbox->get_AbsoluteTop() && Monocle::Collider::get_AbsoluteTop() < hitbox->get_AbsoluteBottom();
}

bool Hitbox::Intersects(float x, float y, float width, float height)
{
    return Monocle::Collider::get_AbsoluteRight() > x && Monocle::Collider::get_AbsoluteBottom() > y && Monocle::Collider::get_AbsoluteLeft() < x + width && Monocle::Collider::get_AbsoluteTop() < y + height;
}

System::SharedPtr<Collider> Hitbox::Clone()
{
    return System::MakeObject<Hitbox>(this->width, this->height, this->Position.X, this->Position.Y);
}

void Hitbox::Render(System::SharedPtr<Camera> camera, Microsoft::Xna::Framework::Color color)
{
    Draw::HollowRect(Monocle::Collider::get_AbsoluteX(), Monocle::Collider::get_AbsoluteY(), this->get_Width(), this->get_Height(), color);
}

void Hitbox::SetFromRectangle(Microsoft::Xna::Framework::Rectangle rect)
{
    this->Position = Microsoft::Xna::Framework::Vector2((float)rect.X, (float)rect.Y);
    this->set_Width((float)rect.Width);
    this->set_Height((float)rect.Height);
}

void Hitbox::Set(float x, float y, float w, float h)
{
    this->Position = Microsoft::Xna::Framework::Vector2(x, y);
    this->set_Width(w);
    this->set_Height(h);
}

void Hitbox::GetTopEdge(Microsoft::Xna::Framework::Vector2& from, Microsoft::Xna::Framework::Vector2& to)
{
    from.X = Monocle::Collider::get_AbsoluteLeft();
    to.X = Monocle::Collider::get_AbsoluteRight();
    from.Y = (to.Y = Monocle::Collider::get_AbsoluteTop());
}

void Hitbox::GetBottomEdge(Microsoft::Xna::Framework::Vector2& from, Microsoft::Xna::Framework::Vector2& to)
{
    from.X = Monocle::Collider::get_AbsoluteLeft();
    to.X = Monocle::Collider::get_AbsoluteRight();
    from.Y = (to.Y = Monocle::Collider::get_AbsoluteBottom());
}

void Hitbox::GetLeftEdge(Microsoft::Xna::Framework::Vector2& from, Microsoft::Xna::Framework::Vector2& to)
{
    from.Y = Monocle::Collider::get_AbsoluteTop();
    to.Y = Monocle::Collider::get_AbsoluteBottom();
    from.X = (to.X = Monocle::Collider::get_AbsoluteLeft());
}

void Hitbox::GetRightEdge(Microsoft::Xna::Framework::Vector2& from, Microsoft::Xna::Framework::Vector2& to)
{
    from.Y = Monocle::Collider::get_AbsoluteTop();
    to.Y = Monocle::Collider::get_AbsoluteBottom();
    from.X = (to.X = Monocle::Collider::get_AbsoluteRight());
}

bool Hitbox::Collide(Microsoft::Xna::Framework::Vector2 point)
{
    return Monocle::Collide::RectToPoint(Monocle::Collider::get_AbsoluteLeft(), Monocle::Collider::get_AbsoluteTop(), this->get_Width(), this->get_Height(), point);
}

bool Hitbox::Collide(Microsoft::Xna::Framework::Rectangle rect)
{
    return Monocle::Collider::get_AbsoluteRight() > (float)rect.get_Left() && Monocle::Collider::get_AbsoluteBottom() > (float)rect.get_Top() && Monocle::Collider::get_AbsoluteLeft() < (float)rect.get_Right() && Monocle::Collider::get_AbsoluteTop() < (float)rect.get_Bottom();
}

bool Hitbox::Collide(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to)
{
    return Monocle::Collide::RectToLine(Monocle::Collider::get_AbsoluteLeft(), Monocle::Collider::get_AbsoluteTop(), this->get_Width(), this->get_Height(), from, to);
}

bool Hitbox::Collide(System::SharedPtr<Hitbox> hitbox)
{
    return this->Intersects(hitbox);
}

bool Hitbox::Collide(System::SharedPtr<Grid> grid)
{
    return grid->Collide(Monocle::Collider::get_Bounds());
}

bool Hitbox::Collide(System::SharedPtr<Circle> circle)
{
    return Monocle::Collide::RectToCircle(Monocle::Collider::get_AbsoluteLeft(), Monocle::Collider::get_AbsoluteTop(), this->get_Width(), this->get_Height(), circle->get_AbsolutePosition(), circle->Radius);
}

bool Hitbox::Collide(System::SharedPtr<ColliderList> list)
{
    return list->Collide(System::MakeSharedPtr(this));
}

Hitbox::~Hitbox()
{
}

} // namespace Monocle
