#include "Monocle/Collide.h"

#include <system/object.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator.h>
#include <system/collections/ienumerable.h>

#include "Monocle/PointSectors.h"
#include "Monocle/Entity.h"
#include "Monocle/Collider.h"
#include "Monocle/Calc.h"

namespace Monocle {

bool Collide::Check(System::SharedPtr<Entity> a, System::SharedPtr<Entity> b)
{
    return a->get_Collider() != nullptr && b->get_Collider() != nullptr && (a != b && b->Collidable) && a->get_Collider()->Collide(b);
}

bool Collide::Check(System::SharedPtr<Entity> a, System::SharedPtr<Entity> b, Microsoft::Xna::Framework::Vector2 at)
{
    Microsoft::Xna::Framework::Vector2 position = a->Position;
    a->Position = at;
    bool result = Collide::Check(a, b);
    a->Position = position;
    return result;
}

bool Collide::Check(System::SharedPtr<Entity> a, System::SharedPtr<System::Collections::Generic::IEnumerable<System::SharedPtr<Entity>>> b)
{
    
    {
        auto b2_enumerator = (b)->GetEnumerator();
        while (b2_enumerator->MoveNext())
        {
            auto&& b2 = b2_enumerator->get_Current();
            
            if (Collide::Check(a, b2))
            {
                return true;
            }
        }
    }
    return false;
}

bool Collide::Check(System::SharedPtr<Entity> a, System::SharedPtr<System::Collections::Generic::IEnumerable<System::SharedPtr<Entity>>> b, Microsoft::Xna::Framework::Vector2 at)
{
    Microsoft::Xna::Framework::Vector2 position = a->Position;
    a->Position = at;
    bool result = Collide::Check(a, b);
    a->Position = position;
    return result;
}

System::SharedPtr<Entity> Collide::First(System::SharedPtr<Entity> a, System::SharedPtr<System::Collections::Generic::IEnumerable<System::SharedPtr<Entity>>> b)
{
    
    {
        auto entity_enumerator = (b)->GetEnumerator();
        while (entity_enumerator->MoveNext())
        {
            auto&& entity = entity_enumerator->get_Current();
            
            if (Collide::Check(a, entity))
            {
                return entity;
            }
        }
    }
    return nullptr;
}

System::SharedPtr<Entity> Collide::First(System::SharedPtr<Entity> a, System::SharedPtr<System::Collections::Generic::IEnumerable<System::SharedPtr<Entity>>> b, Microsoft::Xna::Framework::Vector2 at)
{
    Microsoft::Xna::Framework::Vector2 position = a->Position;
    a->Position = at;
    System::SharedPtr<Entity> result = Collide::First(a, b);
    a->Position = position;
    return result;
}

System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> Collide::All(System::SharedPtr<Entity> a, System::SharedPtr<System::Collections::Generic::IEnumerable<System::SharedPtr<Entity>>> b, System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> into)
{
    
    {
        auto entity_enumerator = (b)->GetEnumerator();
        while (entity_enumerator->MoveNext())
        {
            auto&& entity = entity_enumerator->get_Current();
            
            if (Collide::Check(a, entity))
            {
                into->Add(entity);
            }
        }
    }
    return into;
}

System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> Collide::All(System::SharedPtr<Entity> a, System::SharedPtr<System::Collections::Generic::IEnumerable<System::SharedPtr<Entity>>> b, System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> into, Microsoft::Xna::Framework::Vector2 at)
{
    Microsoft::Xna::Framework::Vector2 position = a->Position;
    a->Position = at;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> result = Collide::All(a, b, into);
    a->Position = position;
    return result;
}

System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> Collide::All(System::SharedPtr<Entity> a, System::SharedPtr<System::Collections::Generic::IEnumerable<System::SharedPtr<Entity>>> b)
{
    return Collide::All(a, b, System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Entity>>>());
}

System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> Collide::All(System::SharedPtr<Entity> a, System::SharedPtr<System::Collections::Generic::IEnumerable<System::SharedPtr<Entity>>> b, Microsoft::Xna::Framework::Vector2 at)
{
    return Collide::All(a, b, System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Entity>>>(), at);
}

bool Collide::CheckPoint(System::SharedPtr<Entity> a, Microsoft::Xna::Framework::Vector2 point)
{
    return a->get_Collider() != nullptr && a->get_Collider()->Collide(point);
}

bool Collide::CheckPoint(System::SharedPtr<Entity> a, Microsoft::Xna::Framework::Vector2 point, Microsoft::Xna::Framework::Vector2 at)
{
    Microsoft::Xna::Framework::Vector2 position = a->Position;
    a->Position = at;
    bool result = Collide::CheckPoint(a, point);
    a->Position = position;
    return result;
}

bool Collide::CheckLine(System::SharedPtr<Entity> a, Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to)
{
    return a->get_Collider() != nullptr && a->get_Collider()->Collide(from, to);
}

bool Collide::CheckLine(System::SharedPtr<Entity> a, Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to, Microsoft::Xna::Framework::Vector2 at)
{
    Microsoft::Xna::Framework::Vector2 position = a->Position;
    a->Position = at;
    bool result = Collide::CheckLine(a, from, to);
    a->Position = position;
    return result;
}

bool Collide::CheckRect(System::SharedPtr<Entity> a, Microsoft::Xna::Framework::Rectangle rect)
{
    return a->get_Collider() != nullptr && a->get_Collider()->Collide(rect);
}

bool Collide::CheckRect(System::SharedPtr<Entity> a, Microsoft::Xna::Framework::Rectangle rect, Microsoft::Xna::Framework::Vector2 at)
{
    Microsoft::Xna::Framework::Vector2 position = a->Position;
    a->Position = at;
    bool result = Collide::CheckRect(a, rect);
    a->Position = position;
    return result;
}

bool Collide::LineCheck(Microsoft::Xna::Framework::Vector2 a1, Microsoft::Xna::Framework::Vector2 a2, Microsoft::Xna::Framework::Vector2 b1, Microsoft::Xna::Framework::Vector2 b2)
{
    Microsoft::Xna::Framework::Vector2 vector = a2 - a1;
    Microsoft::Xna::Framework::Vector2 vector2 = b2 - b1;
    float num = vector.X * vector2.Y - vector.Y * vector2.X;
    if (num == 0.f)
    {
        return false;
    }
    Microsoft::Xna::Framework::Vector2 vector3 = b1 - a1;
    float num2 = (vector3.X * vector2.Y - vector3.Y * vector2.X) / num;
    if (num2 < 0.f || num2 > 1.f)
    {
        return false;
    }
    float num3 = (vector3.X * vector.Y - vector3.Y * vector.X) / num;
    return num3 >= 0.f && num3 <= 1.f;
}

bool Collide::LineCheck(Microsoft::Xna::Framework::Vector2 a1, Microsoft::Xna::Framework::Vector2 a2, Microsoft::Xna::Framework::Vector2 b1, Microsoft::Xna::Framework::Vector2 b2, Microsoft::Xna::Framework::Vector2& intersection)
{
    intersection = Microsoft::Xna::Framework::Vector2::get_Zero();
    Microsoft::Xna::Framework::Vector2 vector = a2 - a1;
    Microsoft::Xna::Framework::Vector2 vector2 = b2 - b1;
    float num = vector.X * vector2.Y - vector.Y * vector2.X;
    if (num == 0.f)
    {
        return false;
    }
    Microsoft::Xna::Framework::Vector2 vector3 = b1 - a1;
    float num2 = (vector3.X * vector2.Y - vector3.Y * vector2.X) / num;
    if (num2 < 0.f || num2 > 1.f)
    {
        return false;
    }
    float num3 = (vector3.X * vector.Y - vector3.Y * vector.X) / num;
    if (num3 < 0.f || num3 > 1.f)
    {
        return false;
    }
    intersection = a1 + num2 * vector;
    return true;
}

bool Collide::CircleToLine(Microsoft::Xna::Framework::Vector2 cPosiition, float cRadius, Microsoft::Xna::Framework::Vector2 lineFrom, Microsoft::Xna::Framework::Vector2 lineTo)
{
    return Microsoft::Xna::Framework::Vector2::DistanceSquared(cPosiition, Calc::ClosestPointOnLine(lineFrom, lineTo, cPosiition)) < cRadius * cRadius;
}

bool Collide::CircleToPoint(Microsoft::Xna::Framework::Vector2 cPosition, float cRadius, Microsoft::Xna::Framework::Vector2 point)
{
    return Microsoft::Xna::Framework::Vector2::DistanceSquared(cPosition, point) < cRadius * cRadius;
}

bool Collide::CircleToRect(Microsoft::Xna::Framework::Vector2 cPosition, float cRadius, float rX, float rY, float rW, float rH)
{
    return Collide::RectToCircle(rX, rY, rW, rH, cPosition, cRadius);
}

bool Collide::CircleToRect(Microsoft::Xna::Framework::Vector2 cPosition, float cRadius, Microsoft::Xna::Framework::Rectangle rect)
{
    return Collide::RectToCircle(rect, cPosition, cRadius);
}

bool Collide::RectToCircle(float rX, float rY, float rW, float rH, Microsoft::Xna::Framework::Vector2 cPosition, float cRadius)
{
    if (Collide::RectToPoint(rX, rY, rW, rH, cPosition))
    {
        return true;
    }
    PointSectors sector = Collide::GetSector(rX, rY, rW, rH, cPosition);
    if ((sector & Monocle::PointSectors::Top) != Monocle::PointSectors::Center)
    {
        Microsoft::Xna::Framework::Vector2 lineFrom(rX, rY);
        Microsoft::Xna::Framework::Vector2 lineTo(rX + rW, rY);
        if (Collide::CircleToLine(cPosition, cRadius, lineFrom, lineTo))
        {
            return true;
        }
    }
    if ((sector & Monocle::PointSectors::Bottom) != Monocle::PointSectors::Center)
    {
        Microsoft::Xna::Framework::Vector2 lineFrom(rX, rY + rH);
        Microsoft::Xna::Framework::Vector2 lineTo(rX + rW, rY + rH);
        if (Collide::CircleToLine(cPosition, cRadius, lineFrom, lineTo))
        {
            return true;
        }
    }
    if ((sector & Monocle::PointSectors::Left) != Monocle::PointSectors::Center)
    {
        Microsoft::Xna::Framework::Vector2 lineFrom(rX, rY);
        Microsoft::Xna::Framework::Vector2 lineTo(rX, rY + rH);
        if (Collide::CircleToLine(cPosition, cRadius, lineFrom, lineTo))
        {
            return true;
        }
    }
    if ((sector & Monocle::PointSectors::Right) != Monocle::PointSectors::Center)
    {
        Microsoft::Xna::Framework::Vector2 lineFrom(rX + rW, rY);
        Microsoft::Xna::Framework::Vector2 lineTo(rX + rW, rY + rH);
        if (Collide::CircleToLine(cPosition, cRadius, lineFrom, lineTo))
        {
            return true;
        }
    }
    return false;
}

bool Collide::RectToCircle(Microsoft::Xna::Framework::Rectangle rect, Microsoft::Xna::Framework::Vector2 cPosition, float cRadius)
{
    return Collide::RectToCircle((float)rect.X, (float)rect.Y, (float)rect.Width, (float)rect.Height, cPosition, cRadius);
}

bool Collide::RectToLine(float rX, float rY, float rW, float rH, Microsoft::Xna::Framework::Vector2 lineFrom, Microsoft::Xna::Framework::Vector2 lineTo)
{
    PointSectors sector = Collide::GetSector(rX, rY, rW, rH, lineFrom);
    PointSectors sector2 = Collide::GetSector(rX, rY, rW, rH, lineTo);
    if (sector == Monocle::PointSectors::Center || sector2 == Monocle::PointSectors::Center)
    {
        return true;
    }
    if ((sector & sector2) != Monocle::PointSectors::Center)
    {
        return false;
    }
    PointSectors pointSectors = sector | sector2;
    if ((pointSectors & Monocle::PointSectors::Top) != Monocle::PointSectors::Center)
    {
        Microsoft::Xna::Framework::Vector2 a(rX, rY);
        Microsoft::Xna::Framework::Vector2 a2(rX + rW, rY);
        if (Collide::LineCheck(a, a2, lineFrom, lineTo))
        {
            return true;
        }
    }
    if ((pointSectors & Monocle::PointSectors::Bottom) != Monocle::PointSectors::Center)
    {
        Microsoft::Xna::Framework::Vector2 a3(rX, rY + rH);
        Microsoft::Xna::Framework::Vector2 a2(rX + rW, rY + rH);
        if (Collide::LineCheck(a3, a2, lineFrom, lineTo))
        {
            return true;
        }
    }
    if ((pointSectors & Monocle::PointSectors::Left) != Monocle::PointSectors::Center)
    {
        Microsoft::Xna::Framework::Vector2 a4(rX, rY);
        Microsoft::Xna::Framework::Vector2 a2(rX, rY + rH);
        if (Collide::LineCheck(a4, a2, lineFrom, lineTo))
        {
            return true;
        }
    }
    if ((pointSectors & Monocle::PointSectors::Right) != Monocle::PointSectors::Center)
    {
        Microsoft::Xna::Framework::Vector2 a5(rX + rW, rY);
        Microsoft::Xna::Framework::Vector2 a2(rX + rW, rY + rH);
        if (Collide::LineCheck(a5, a2, lineFrom, lineTo))
        {
            return true;
        }
    }
    return false;
}

bool Collide::RectToLine(Microsoft::Xna::Framework::Rectangle rect, Microsoft::Xna::Framework::Vector2 lineFrom, Microsoft::Xna::Framework::Vector2 lineTo)
{
    return Collide::RectToLine((float)rect.X, (float)rect.Y, (float)rect.Width, (float)rect.Height, lineFrom, lineTo);
}

bool Collide::RectToPoint(float rX, float rY, float rW, float rH, Microsoft::Xna::Framework::Vector2 point)
{
    return point.X >= rX && point.Y >= rY && point.X < rX + rW && point.Y < rY + rH;
}

bool Collide::RectToPoint(Microsoft::Xna::Framework::Rectangle rect, Microsoft::Xna::Framework::Vector2 point)
{
    return Collide::RectToPoint((float)rect.X, (float)rect.Y, (float)rect.Width, (float)rect.Height, point);
}

PointSectors Collide::GetSector(Microsoft::Xna::Framework::Rectangle rect, Microsoft::Xna::Framework::Vector2 point)
{
    PointSectors pointSectors = Monocle::PointSectors::Center;
    if (point.X < (float)rect.get_Left())
    {
        pointSectors |= Monocle::PointSectors::Left;
    }
    else if (point.X >= (float)rect.get_Right())
    {
        pointSectors |= Monocle::PointSectors::Right;
    }
    if (point.Y < (float)rect.get_Top())
    {
        pointSectors |= Monocle::PointSectors::Top;
    }
    else if (point.Y >= (float)rect.get_Bottom())
    {
        pointSectors |= Monocle::PointSectors::Bottom;
    }
    return pointSectors;
}

PointSectors Collide::GetSector(float rX, float rY, float rW, float rH, Microsoft::Xna::Framework::Vector2 point)
{
    PointSectors pointSectors = Monocle::PointSectors::Center;
    if (point.X < rX)
    {
        pointSectors |= Monocle::PointSectors::Left;
    }
    else if (point.X >= rX + rW)
    {
        pointSectors |= Monocle::PointSectors::Right;
    }
    if (point.Y < rY)
    {
        pointSectors |= Monocle::PointSectors::Top;
    }
    else if (point.Y >= rY + rH)
    {
        pointSectors |= Monocle::PointSectors::Bottom;
    }
    return pointSectors;
}

} // namespace Monocle
