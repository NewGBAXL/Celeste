#include "Monocle/Camera.h"

#include <system/string_extra.h>
#include <system/setters_wrap.h>
#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/math.h>
#include <system/exceptions.h>
#include <system/default.h>
#include <system/array.h>

#include "Monocle/Engine.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(1298628926u, ::Monocle::Camera, ThisTypeBaseTypesInfo);

Microsoft::Xna::Framework::Matrix Camera::get_Matrix()
{
    if (this->changed)
    {
        this->UpdateMatrices();
    }
    return this->matrix;
}

Microsoft::Xna::Framework::Matrix Camera::get_Inverse()
{
    if (this->changed)
    {
        this->UpdateMatrices();
    }
    return this->inverse;
}

Microsoft::Xna::Framework::Vector2 Camera::get_Position()
{
    return this->position;
}

void Camera::set_Position(Microsoft::Xna::Framework::Vector2 value)
{
    this->changed = true;
    this->position = value;
}

Microsoft::Xna::Framework::Vector2 Camera::get_Origin()
{
    return this->origin;
}

void Camera::set_Origin(Microsoft::Xna::Framework::Vector2 value)
{
    this->changed = true;
    this->origin = value;
}

float Camera::get_X()
{
    return this->position.X;
}

void Camera::set_X(float value)
{
    this->changed = true;
    this->position.X = value;
}

float Camera::get_Y()
{
    return this->position.Y;
}

void Camera::set_Y(float value)
{
    this->changed = true;
    this->position.Y = value;
}

float Camera::get_Zoom()
{
    return this->zoom.X;
}

void Camera::set_Zoom(float value)
{
    this->changed = true;
    this->zoom.Y = value;
    this->zoom.X = value;
}

float Camera::get_Angle()
{
    return this->angle;
}

void Camera::set_Angle(float value)
{
    this->changed = true;
    this->angle = value;
}

float Camera::get_Left()
{
    if (this->changed)
    {
        this->UpdateMatrices();
    }
    return Microsoft::Xna::Framework::Vector2::Transform(Microsoft::Xna::Framework::Vector2::get_Zero(), this->get_Inverse()).X;
}

void Camera::set_Left(float value)
{
    if (this->changed)
    {
        this->UpdateMatrices();
    }
    this->set_X(Microsoft::Xna::Framework::Vector2::Transform(Microsoft::Xna::Framework::Vector2::get_UnitX() * value, this->get_Matrix()).X);
}

float Camera::get_Right()
{
    if (this->changed)
    {
        this->UpdateMatrices();
    }
    return Microsoft::Xna::Framework::Vector2::Transform(Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)this->Viewport.get_Width(), this->get_Inverse()).X;
}

void Camera::set_Right(float value)
{
    throw System::NotImplementedException();
}

float Camera::get_Top()
{
    if (this->changed)
    {
        this->UpdateMatrices();
    }
    return Microsoft::Xna::Framework::Vector2::Transform(Microsoft::Xna::Framework::Vector2::get_Zero(), this->get_Inverse()).Y;
}

void Camera::set_Top(float value)
{
    if (this->changed)
    {
        this->UpdateMatrices();
    }
    this->set_Y(Microsoft::Xna::Framework::Vector2::Transform(Microsoft::Xna::Framework::Vector2::get_UnitY() * value, this->get_Matrix()).Y);
}

float Camera::get_Bottom()
{
    if (this->changed)
    {
        this->UpdateMatrices();
    }
    return Microsoft::Xna::Framework::Vector2::Transform(Microsoft::Xna::Framework::Vector2::get_UnitY() * (float)this->Viewport.get_Height(), this->get_Inverse()).Y;
}

void Camera::set_Bottom(float value)
{
    throw System::NotImplementedException();
}

Camera::Camera() : matrix(Microsoft::Xna::Framework::Matrix::get_Identity())
    , inverse(Microsoft::Xna::Framework::Matrix::get_Identity()), changed(false)
    , position(Microsoft::Xna::Framework::Vector2::get_Zero()), zoom(Microsoft::Xna::Framework::Vector2::get_One())
    , origin(Microsoft::Xna::Framework::Vector2::get_Zero()), angle(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Viewport = System::Default<Microsoft::Xna::Framework::Graphics::Viewport>();
    this->Viewport.set_Width(Engine::get_Width());
    this->Viewport.set_Height(Engine::get_Height());
    this->UpdateMatrices();
}

Camera::Camera(int32_t width, int32_t height) : matrix(Microsoft::Xna::Framework::Matrix::get_Identity())
    , inverse(Microsoft::Xna::Framework::Matrix::get_Identity()), changed(false)
    , position(Microsoft::Xna::Framework::Vector2::get_Zero()), zoom(Microsoft::Xna::Framework::Vector2::get_One())
    , origin(Microsoft::Xna::Framework::Vector2::get_Zero()), angle(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Viewport = System::Default<Microsoft::Xna::Framework::Graphics::Viewport>();
    this->Viewport.set_Width(width);
    this->Viewport.set_Height(height);
    this->UpdateMatrices();
}

System::String Camera::ToString_NonConst()
{
    return System::StringExtra::Concat(System::MakeArray<System::SharedPtr<System::Object>>({System::ExplicitCast<System::Object>(u"Camera:\n\tViewport: { "), System::ExplicitCast<System::Object>(this->Viewport.get_X()), System::ExplicitCast<System::Object>(u", "), System::ExplicitCast<System::Object>(this->Viewport.get_Y()), System::ExplicitCast<System::Object>(u", "), System::ExplicitCast<System::Object>(this->Viewport.get_Width()), System::ExplicitCast<System::Object>(u", "), System::ExplicitCast<System::Object>(this->Viewport.get_Height()), System::ExplicitCast<System::Object>(u" }\n\tPosition: { "), System::ExplicitCast<System::Object>(this->position.X), System::ExplicitCast<System::Object>(u", "), System::ExplicitCast<System::Object>(this->position.Y), System::ExplicitCast<System::Object>(u" }\n\tOrigin: { "), System::ExplicitCast<System::Object>(this->origin.X), System::ExplicitCast<System::Object>(u", "), System::ExplicitCast<System::Object>(this->origin.Y), System::ExplicitCast<System::Object>(u" }\n\tZoom: { "), System::ExplicitCast<System::Object>(this->zoom.X), System::ExplicitCast<System::Object>(u", "), System::ExplicitCast<System::Object>(this->zoom.Y), System::ExplicitCast<System::Object>(u" }\n\tAngle: "), System::ExplicitCast<System::Object>(this->angle)}));
}

void Camera::UpdateMatrices()
{
    this->matrix = Microsoft::Xna::Framework::Matrix::get_Identity() * Microsoft::Xna::Framework::Matrix::CreateTranslation(Microsoft::Xna::Framework::Vector3(-Microsoft::Xna::Framework::Vector2((float)((int32_t)System::Math::Floor((double)this->position.X)), (float)((int32_t)System::Math::Floor((double)this->position.Y))), 0.f)) * Microsoft::Xna::Framework::Matrix::CreateRotationZ(this->angle) * Microsoft::Xna::Framework::Matrix::CreateScale(Microsoft::Xna::Framework::Vector3(this->zoom, 1.f)) * Microsoft::Xna::Framework::Matrix::CreateTranslation(Microsoft::Xna::Framework::Vector3(Microsoft::Xna::Framework::Vector2((float)((int32_t)System::Math::Floor((double)this->origin.X)), (float)((int32_t)System::Math::Floor((double)this->origin.Y))), 0.f));
    this->inverse = get_Matrix().Invert(this->matrix);
    this->changed = false;
}

void Camera::CopyFrom(System::SharedPtr<Camera> other)
{
    this->position = other->position;
    this->origin = other->origin;
    this->angle = other->angle;
    this->zoom = other->zoom;
    this->changed = true;
}

void Camera::CenterOrigin()
{
    this->origin = Microsoft::Xna::Framework::Vector2((float)this->Viewport.get_Width() / 2.f, (float)this->Viewport.get_Height() / 2.f);
    this->changed = true;
}

void Camera::RoundPosition()
{
    this->position.X = (float)System::Math::Round((double)this->position.X);
    this->position.Y = (float)System::Math::Round((double)this->position.Y);
    this->changed = true;
}

Microsoft::Xna::Framework::Vector2 Camera::ScreenToCamera(Microsoft::Xna::Framework::Vector2 position)
{
    return Microsoft::Xna::Framework::Vector2::Transform(position, this->get_Inverse());
}

Microsoft::Xna::Framework::Vector2 Camera::CameraToScreen(Microsoft::Xna::Framework::Vector2 position)
{
    return Microsoft::Xna::Framework::Vector2::Transform(position, this->get_Matrix());
}

void Camera::Approach(Microsoft::Xna::Framework::Vector2 position, float ease)
{
    System::setter_add_wrap(static_cast<Camera*>(this), &Camera::get_Position, &Camera::set_Position, (position - this->get_Position()) * ease);
}

void Camera::Approach(Microsoft::Xna::Framework::Vector2 position, float ease, float maxDistance)
{
    Microsoft::Xna::Framework::Vector2 vector = (position - this->get_Position()) * ease;
    if (vector.Length() > maxDistance)
    {
        System::setter_add_wrap(static_cast<Camera*>(this), &Camera::get_Position, &Camera::set_Position, Microsoft::Xna::Framework::Vector2::Normalize(vector) * maxDistance);
        return;
    }
    System::setter_add_wrap(static_cast<Camera*>(this), &Camera::get_Position, &Camera::set_Position, vector);
}

System::String Camera::ToString() const
{
    using Type = typename std::remove_const<typename std::remove_reference<decltype(*this)>::type>::type;
    using TypePtr = typename std::add_pointer<Type>::type;
    return const_cast<TypePtr>(this)->ToString_NonConst();
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Camera::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Monocle::Camera::Viewport", this->Viewport);
    result.Add("Monocle::Camera::matrix", this->matrix);
    result.Add("Monocle::Camera::inverse", this->inverse);
    result.Add("Monocle::Camera::position", this->position);
    result.Add("Monocle::Camera::zoom", this->zoom);
    result.Add("Monocle::Camera::origin", this->origin);
}
#endif

} // namespace Monocle
