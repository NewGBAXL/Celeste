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
class ColliderList;
class Grid;
class Hitbox;
} // namespace Monocle

namespace Monocle {

// Token: 0x020000E9 RID: 233
class Circle : public Collider
{
    typedef Circle ThisType;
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
    
    float Radius;
    
    Circle(float radius, float x = 0.f, float y = 0.f);
    
    System::SharedPtr<Collider> Clone() override;
    void Render(System::SharedPtr<Camera> camera, Microsoft::Xna::Framework::Color color) override;
    bool Collide(Microsoft::Xna::Framework::Vector2 point) override;
    bool Collide(Microsoft::Xna::Framework::Rectangle rect) override;
    bool Collide(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to) override;
    bool Collide(System::SharedPtr<Circle> circle) override;
    bool Collide(System::SharedPtr<Hitbox> hitbox) override;
    bool Collide(System::SharedPtr<Grid> grid) override;
    bool Collide(System::SharedPtr<ColliderList> list) override;
    
protected:

    virtual ~Circle();
    
};

} // namespace Monocle


