#pragma once


namespace Microsoft
{
namespace Xna
{
namespace Framework
{
class Quaternion;
class Vector3;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft

namespace Monocle {

// Token: 0x02000122 RID: 290
class QuaternionExt
{
    typedef QuaternionExt ThisType;
    
public:

    static Microsoft::Xna::Framework::Quaternion Conjugated(Microsoft::Xna::Framework::Quaternion q);
    static Microsoft::Xna::Framework::Quaternion LookAt(Microsoft::Xna::Framework::Quaternion q, Microsoft::Xna::Framework::Vector3 from, Microsoft::Xna::Framework::Vector3 to, Microsoft::Xna::Framework::Vector3 up);
    static Microsoft::Xna::Framework::Quaternion LookAt(Microsoft::Xna::Framework::Quaternion q, Microsoft::Xna::Framework::Vector3 direction, Microsoft::Xna::Framework::Vector3 up);
    static Microsoft::Xna::Framework::Vector3 Forward(Microsoft::Xna::Framework::Quaternion q);
    static Microsoft::Xna::Framework::Vector3 Left(Microsoft::Xna::Framework::Quaternion q);
    static Microsoft::Xna::Framework::Vector3 Up(Microsoft::Xna::Framework::Quaternion q);
    
public:
    QuaternionExt() = delete;
};

} // namespace Monocle


