#pragma once

#include <system/enum_helpers.h>

namespace Microsoft
{
namespace Xna
{
namespace Framework
{
class Rectangle;
class Vector2;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Entity;
enum class PointSectors;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class IEnumerable;
template <typename> class List;
} // namespace Generic
} // namespace Collections
template <typename> class SmartPtr;
template <typename T0> using SharedPtr = System::SmartPtr<T0>;
} // namespace System

namespace Monocle {

// Token: 0x020000EB RID: 235
class Collide
{
    typedef Collide ThisType;
    
public:

    static bool Check(System::SharedPtr<Entity> a, System::SharedPtr<Entity> b);
    static bool Check(System::SharedPtr<Entity> a, System::SharedPtr<Entity> b, Microsoft::Xna::Framework::Vector2 at);
    static bool Check(System::SharedPtr<Entity> a, System::SharedPtr<System::Collections::Generic::IEnumerable<System::SharedPtr<Entity>>> b);
    static bool Check(System::SharedPtr<Entity> a, System::SharedPtr<System::Collections::Generic::IEnumerable<System::SharedPtr<Entity>>> b, Microsoft::Xna::Framework::Vector2 at);
    static System::SharedPtr<Entity> First(System::SharedPtr<Entity> a, System::SharedPtr<System::Collections::Generic::IEnumerable<System::SharedPtr<Entity>>> b);
    static System::SharedPtr<Entity> First(System::SharedPtr<Entity> a, System::SharedPtr<System::Collections::Generic::IEnumerable<System::SharedPtr<Entity>>> b, Microsoft::Xna::Framework::Vector2 at);
    static System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> All(System::SharedPtr<Entity> a, System::SharedPtr<System::Collections::Generic::IEnumerable<System::SharedPtr<Entity>>> b, System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> into);
    static System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> All(System::SharedPtr<Entity> a, System::SharedPtr<System::Collections::Generic::IEnumerable<System::SharedPtr<Entity>>> b, System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> into, Microsoft::Xna::Framework::Vector2 at);
    static System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> All(System::SharedPtr<Entity> a, System::SharedPtr<System::Collections::Generic::IEnumerable<System::SharedPtr<Entity>>> b);
    static System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> All(System::SharedPtr<Entity> a, System::SharedPtr<System::Collections::Generic::IEnumerable<System::SharedPtr<Entity>>> b, Microsoft::Xna::Framework::Vector2 at);
    static bool CheckPoint(System::SharedPtr<Entity> a, Microsoft::Xna::Framework::Vector2 point);
    static bool CheckPoint(System::SharedPtr<Entity> a, Microsoft::Xna::Framework::Vector2 point, Microsoft::Xna::Framework::Vector2 at);
    static bool CheckLine(System::SharedPtr<Entity> a, Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to);
    static bool CheckLine(System::SharedPtr<Entity> a, Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to, Microsoft::Xna::Framework::Vector2 at);
    static bool CheckRect(System::SharedPtr<Entity> a, Microsoft::Xna::Framework::Rectangle rect);
    static bool CheckRect(System::SharedPtr<Entity> a, Microsoft::Xna::Framework::Rectangle rect, Microsoft::Xna::Framework::Vector2 at);
    static bool LineCheck(Microsoft::Xna::Framework::Vector2 a1, Microsoft::Xna::Framework::Vector2 a2, Microsoft::Xna::Framework::Vector2 b1, Microsoft::Xna::Framework::Vector2 b2);
    static bool LineCheck(Microsoft::Xna::Framework::Vector2 a1, Microsoft::Xna::Framework::Vector2 a2, Microsoft::Xna::Framework::Vector2 b1, Microsoft::Xna::Framework::Vector2 b2, Microsoft::Xna::Framework::Vector2& intersection);
    static bool CircleToLine(Microsoft::Xna::Framework::Vector2 cPosiition, float cRadius, Microsoft::Xna::Framework::Vector2 lineFrom, Microsoft::Xna::Framework::Vector2 lineTo);
    static bool CircleToPoint(Microsoft::Xna::Framework::Vector2 cPosition, float cRadius, Microsoft::Xna::Framework::Vector2 point);
    static bool CircleToRect(Microsoft::Xna::Framework::Vector2 cPosition, float cRadius, float rX, float rY, float rW, float rH);
    static bool CircleToRect(Microsoft::Xna::Framework::Vector2 cPosition, float cRadius, Microsoft::Xna::Framework::Rectangle rect);
    static bool RectToCircle(float rX, float rY, float rW, float rH, Microsoft::Xna::Framework::Vector2 cPosition, float cRadius);
    static bool RectToCircle(Microsoft::Xna::Framework::Rectangle rect, Microsoft::Xna::Framework::Vector2 cPosition, float cRadius);
    static bool RectToLine(float rX, float rY, float rW, float rH, Microsoft::Xna::Framework::Vector2 lineFrom, Microsoft::Xna::Framework::Vector2 lineTo);
    static bool RectToLine(Microsoft::Xna::Framework::Rectangle rect, Microsoft::Xna::Framework::Vector2 lineFrom, Microsoft::Xna::Framework::Vector2 lineTo);
    static bool RectToPoint(float rX, float rY, float rW, float rH, Microsoft::Xna::Framework::Vector2 point);
    static bool RectToPoint(Microsoft::Xna::Framework::Rectangle rect, Microsoft::Xna::Framework::Vector2 point);
    static PointSectors GetSector(Microsoft::Xna::Framework::Rectangle rect, Microsoft::Xna::Framework::Vector2 point);
    static PointSectors GetSector(float rX, float rY, float rW, float rH, Microsoft::Xna::Framework::Vector2 point);
    
public:
    Collide() = delete;
};

} // namespace Monocle


