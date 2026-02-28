#include "Monocle/QuaternionExt.h"

namespace Monocle {

Microsoft::Xna::Framework::Quaternion QuaternionExt::Conjugated(Microsoft::Xna::Framework::Quaternion q)
{
    Microsoft::Xna::Framework::Quaternion result = q;
    result.Conjugate();
    return result;
}

Microsoft::Xna::Framework::Quaternion QuaternionExt::LookAt(Microsoft::Xna::Framework::Quaternion q, Microsoft::Xna::Framework::Vector3 from, Microsoft::Xna::Framework::Vector3 to, Microsoft::Xna::Framework::Vector3 up)
{
    return Microsoft::Xna::Framework::Quaternion::CreateFromRotationMatrix(Microsoft::Xna::Framework::Matrix::CreateLookAt(from, to, up));
}

Microsoft::Xna::Framework::Quaternion QuaternionExt::LookAt(Microsoft::Xna::Framework::Quaternion q, Microsoft::Xna::Framework::Vector3 direction, Microsoft::Xna::Framework::Vector3 up)
{
    return Microsoft::Xna::Framework::Quaternion::CreateFromRotationMatrix(Microsoft::Xna::Framework::Matrix::CreateLookAt(Microsoft::Xna::Framework::Vector3::get_Zero(), direction, up));
}

Microsoft::Xna::Framework::Vector3 QuaternionExt::Forward(Microsoft::Xna::Framework::Quaternion q)
{
    return Microsoft::Xna::Framework::Vector3::Transform(Microsoft::Xna::Framework::Vector3::get_Forward(), QuaternionExt::Conjugated(q));
}

Microsoft::Xna::Framework::Vector3 QuaternionExt::Left(Microsoft::Xna::Framework::Quaternion q)
{
    return Microsoft::Xna::Framework::Vector3::Transform(Microsoft::Xna::Framework::Vector3::get_Left(), QuaternionExt::Conjugated(q));
}

Microsoft::Xna::Framework::Vector3 QuaternionExt::Up(Microsoft::Xna::Framework::Quaternion q)
{
    return Microsoft::Xna::Framework::Vector3::Transform(Microsoft::Xna::Framework::Vector3::get_Up(), QuaternionExt::Conjugated(q));
}

} // namespace Monocle
