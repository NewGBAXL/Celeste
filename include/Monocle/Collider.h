#pragma once

#include <system/object.h>

namespace Microsoft
{
namespace Xna
{
namespace Framework
{
class Color;
class Rectangle;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Camera;
class Circle;
class ColliderList;
class Entity;
class Grid;
class Hitbox;
} // namespace Monocle

namespace Monocle {

// Token: 0x020000EC RID: 236
class Collider : public System::Object
{
    typedef Collider ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
    friend class Entity;
    friend class ColliderList;
    
public:

    System::SharedPtr<Monocle::Entity> get_Entity();
    virtual float get_Width() = 0;
    virtual void set_Width(float value) = 0;
    virtual float get_Height() = 0;
    virtual void set_Height(float value) = 0;
    virtual float get_Top() = 0;
    virtual void set_Top(float value) = 0;
    virtual float get_Bottom() = 0;
    virtual void set_Bottom(float value) = 0;
    virtual float get_Left() = 0;
    virtual void set_Left(float value) = 0;
    virtual float get_Right() = 0;
    virtual void set_Right(float value) = 0;
    float get_CenterX();
    void set_CenterX(float value);
    float get_CenterY();
    void set_CenterY(float value);
    Microsoft::Xna::Framework::Vector2 get_TopLeft();
    void set_TopLeft(Microsoft::Xna::Framework::Vector2 value);
    Microsoft::Xna::Framework::Vector2 get_TopCenter();
    void set_TopCenter(Microsoft::Xna::Framework::Vector2 value);
    Microsoft::Xna::Framework::Vector2 get_TopRight();
    void set_TopRight(Microsoft::Xna::Framework::Vector2 value);
    Microsoft::Xna::Framework::Vector2 get_CenterLeft();
    void set_CenterLeft(Microsoft::Xna::Framework::Vector2 value);
    Microsoft::Xna::Framework::Vector2 get_Center();
    void set_Center(Microsoft::Xna::Framework::Vector2 value);
    Microsoft::Xna::Framework::Vector2 get_Size();
    Microsoft::Xna::Framework::Vector2 get_HalfSize();
    Microsoft::Xna::Framework::Vector2 get_CenterRight();
    void set_CenterRight(Microsoft::Xna::Framework::Vector2 value);
    Microsoft::Xna::Framework::Vector2 get_BottomLeft();
    void set_BottomLeft(Microsoft::Xna::Framework::Vector2 value);
    Microsoft::Xna::Framework::Vector2 get_BottomCenter();
    void set_BottomCenter(Microsoft::Xna::Framework::Vector2 value);
    Microsoft::Xna::Framework::Vector2 get_BottomRight();
    void set_BottomRight(Microsoft::Xna::Framework::Vector2 value);
    Microsoft::Xna::Framework::Vector2 get_AbsolutePosition();
    float get_AbsoluteX();
    float get_AbsoluteY();
    float get_AbsoluteTop();
    float get_AbsoluteBottom();
    float get_AbsoluteLeft();
    float get_AbsoluteRight();
    Microsoft::Xna::Framework::Rectangle get_Bounds();
    
    Microsoft::Xna::Framework::Vector2 Position;
    
    bool Collide(System::SharedPtr<Monocle::Entity> entity);
    bool Collide(System::SharedPtr<Collider> collider);
    virtual bool Collide(Microsoft::Xna::Framework::Vector2 point) = 0;
    virtual bool Collide(Microsoft::Xna::Framework::Rectangle rect) = 0;
    virtual bool Collide(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to) = 0;
    virtual bool Collide(System::SharedPtr<Hitbox> hitbox) = 0;
    virtual bool Collide(System::SharedPtr<Grid> grid) = 0;
    virtual bool Collide(System::SharedPtr<Circle> circle) = 0;
    virtual bool Collide(System::SharedPtr<ColliderList> list) = 0;
    virtual System::SharedPtr<Collider> Clone() = 0;
    virtual void Render(System::SharedPtr<Camera> camera, Microsoft::Xna::Framework::Color color) = 0;
    void CenterOrigin();
    void Render(System::SharedPtr<Camera> camera);
    
protected:

    virtual void Added(System::SharedPtr<Monocle::Entity> entity);
    virtual void Removed();
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Monocle::Entity> pr_Entity;
    
    void set_Entity(System::SharedPtr<Monocle::Entity> value);
    
};

} // namespace Monocle


