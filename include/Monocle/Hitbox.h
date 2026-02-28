#pragma once

#include "Monocle/Collider.h"

namespace Microsoft
{
namespace Xna
{
namespace Framework
{
class Color;
class Rectangle;
class Vector2;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Camera;
class Circle;
class ColliderList;
class Grid;
} // namespace Monocle

namespace Monocle {

// Token: 0x020000EF RID: 239
class Hitbox : public Collider
{
    typedef Hitbox ThisType;
    typedef Collider BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    float get_Width() override;
    void set_Width(float value) override;
    float get_Height() override;
    void set_Height(float value) override;
    float get_Left() override;
    void set_Left(float value) override;
    float get_Top() override;
    void set_Top(float value) override;
    float get_Right() override;
    void set_Right(float value) override;
    float get_Bottom() override;
    void set_Bottom(float value) override;
    
    Hitbox(float width, float height, float x = 0.f, float y = 0.f);
    
    bool Intersects(System::SharedPtr<Hitbox> hitbox);
    bool Intersects(float x, float y, float width, float height);
    System::SharedPtr<Collider> Clone() override;
    void Render(System::SharedPtr<Camera> camera, Microsoft::Xna::Framework::Color color) override;
    void SetFromRectangle(Microsoft::Xna::Framework::Rectangle rect);
    void Set(float x, float y, float w, float h);
    void GetTopEdge(Microsoft::Xna::Framework::Vector2& from, Microsoft::Xna::Framework::Vector2& to);
    void GetBottomEdge(Microsoft::Xna::Framework::Vector2& from, Microsoft::Xna::Framework::Vector2& to);
    void GetLeftEdge(Microsoft::Xna::Framework::Vector2& from, Microsoft::Xna::Framework::Vector2& to);
    void GetRightEdge(Microsoft::Xna::Framework::Vector2& from, Microsoft::Xna::Framework::Vector2& to);
    bool Collide(Microsoft::Xna::Framework::Vector2 point) override;
    bool Collide(Microsoft::Xna::Framework::Rectangle rect) override;
    bool Collide(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to) override;
    bool Collide(System::SharedPtr<Hitbox> hitbox) override;
    bool Collide(System::SharedPtr<Grid> grid) override;
    bool Collide(System::SharedPtr<Circle> circle) override;
    bool Collide(System::SharedPtr<ColliderList> list) override;
    
protected:

    virtual ~Hitbox();
    
private:

    float width;
    float height;
    
};

} // namespace Monocle


