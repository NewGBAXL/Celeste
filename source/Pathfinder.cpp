#include "Pathfinder.h"

#include <system/primitive_types.h>
#include <system/multi_array.h>
#include <system/console.h>
#include <system/collections/list.h>

#include "Solid.h"
#include "Monocle/Tracker.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Entity.h"
#include "Monocle/Draw.h"
#include "Monocle/Collider.h"
#include "Monocle/Calc.h"
#include "Level.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2453747746u, ::Celeste::Pathfinder::Tile, ThisTypeBaseTypesInfo);

Pathfinder::Tile::Tile() : Solid(false), Cost(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Pathfinder::Tile::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::Pathfinder::Tile::Parent", this->Parent);
}
#endif

RTTI_INFO_IMPL_HASH(1288958573u, ::Celeste::Pathfinder::PointMapComparer, ThisTypeBaseTypesInfo);

Pathfinder::PointMapComparer::PointMapComparer(System::ArrayPtr<std::vector<Pathfinder::Tile>> map)
{
    this->map = map;
}

int32_t Pathfinder::PointMapComparer::Compare(const Microsoft::Xna::Framework::Point& a, const Microsoft::Xna::Framework::Point& b) const
{
    return this->map[b.X][b.Y].Cost - this->map[a.X][a.Y].Cost;
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Pathfinder::PointMapComparer::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::Pathfinder::PointMapComparer::map", this->map);
}
#endif


RTTI_INFO_IMPL_HASH(4255715860u, ::Celeste::Pathfinder, ThisTypeBaseTypesInfo);

System::ArrayPtr<Microsoft::Xna::Framework::Point> Pathfinder::directions;
const int32_t Pathfinder::MapSize = 200;

Pathfinder::__StaticConstructor__ Pathfinder::s_constructor__;

Pathfinder::Pathfinder(System::SharedPtr<Level> level) : DebugRenderEnabled(false)
    , active(System::MakeObject<System::Collections::Generic::List<Microsoft::Xna::Framework::Point>>())
{
    this->level = level;
    this->map = System::MakeArray<std::vector<Celeste::Pathfinder::Tile>>(200);
    RESIZE_MARRAY(i1, this->map->data(), 200)
    RESIZE_MARRAY_END()
    
    this->comparer = System::MakeObject<Pathfinder::PointMapComparer>(this->map);
}

bool Pathfinder::Find(System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>>& path, Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to, bool fewerTurns /* = true*/, bool logging /* = false*/)
{
    this->lastPath.reset();
    int32_t num = this->level->get_Bounds().get_Left() / 8;
    int32_t num2 = this->level->get_Bounds().get_Top() / 8;
    int32_t num3 = this->level->get_Bounds().Width / 8;
    int32_t num4 = this->level->get_Bounds().Height / 8;
    Microsoft::Xna::Framework::Point levelSolidOffset = this->level->get_LevelSolidOffset();
    for (int32_t i = 0; i < num3; i++)
    {
        for (int32_t j = 0; j < num4; j++)
        {
            this->map[i][j].Solid = (this->level->SolidsData->idx_get(i + levelSolidOffset.X, j + levelSolidOffset.Y) != u'0');
            this->map[i][j].Cost = std::numeric_limits<int32_t>::max();
            this->map[i][j].Parent.reset();
        }
    }
    
    {
        auto entity_enumerator = (this->level->get_Tracker()->GetEntities<System::SharedPtr<Solid> >())->GetEnumerator();
        while (entity_enumerator->MoveNext())
        {
            auto&& entity = entity_enumerator->get_Current();
            
            if (entity->Collidable && System::ObjectExt::Is<Hitbox>(entity->get_Collider()))
            {
                int32_t k = (int32_t)System::Math::Floor((double)(entity->get_Left() / 8.f));
                int32_t num5 = (int32_t)System::Math::Ceiling((double)(entity->get_Right() / 8.f));
                while (k < num5)
                {
                    int32_t l = (int32_t)System::Math::Floor((double)(entity->get_Top() / 8.f));
                    int32_t num6 = (int32_t)System::Math::Ceiling((double)(entity->get_Bottom() / 8.f));
                    while (l < num6)
                    {
                        int32_t num7 = k - num;
                        int32_t num8 = l - num2;
                        if (num7 >= 0 && num8 >= 0 && num7 < num3 && num8 < num4)
                        {
                            this->map[num7][num8].Solid = true;
                        }
                        l++;
                    }
                    k++;
                }
            }
        }
    }
    Microsoft::Xna::Framework::Point point = this->debugLastStart = Microsoft::Xna::Framework::Point((int32_t)System::Math::Floor((double)(from.X / 8.f)) - num, (int32_t)System::Math::Floor((double)(from.Y / 8.f)) - num2);
    Microsoft::Xna::Framework::Point point2 = this->debugLastEnd = Microsoft::Xna::Framework::Point((int32_t)System::Math::Floor((double)(to.X / 8.f)) - num, (int32_t)System::Math::Floor((double)(to.Y / 8.f)) - num2);
    if (point.X < 0 || point.Y < 0 || point.X >= num3 || point.Y >= num4 || point2.X < 0 || point2.Y < 0 || point2.X >= num3 || point2.Y >= num4)
    {
        if (logging)
        {
            Calc::Log(System::MakeArray<System::SharedPtr<System::Object>>({System::ExplicitCast<System::Object>(u"PF: FAILED - Start or End outside the level bounds")}));
        }
        return false;
    }
    if (this->map[point.X][point.Y].Solid)
    {
        if (logging)
        {
            Calc::Log(System::MakeArray<System::SharedPtr<System::Object>>({System::ExplicitCast<System::Object>(u"PF: FAILED - Start inside a solid")}));
        }
        return false;
    }
    if (this->map[point2.X][point2.Y].Solid)
    {
        if (logging)
        {
            Calc::Log(System::MakeArray<System::SharedPtr<System::Object>>({System::ExplicitCast<System::Object>(u"PF: FAILED - End inside a solid")}));
        }
        return false;
    }
    this->active->Clear();
    this->active->Add(point);
    this->map[point.X][point.Y].Cost = 0;
    bool flag = false;
    while (this->active->get_Count() > 0 && !flag)
    {
        Microsoft::Xna::Framework::Point point3 = this->active->idx_get(this->active->get_Count() - 1);
        this->active->RemoveAt(this->active->get_Count() - 1);
        for (int32_t m = 0; m < 4; m++)
        {
            Microsoft::Xna::Framework::Point point4(Pathfinder::directions[m].X, Pathfinder::directions[m].Y);
            Microsoft::Xna::Framework::Point point5(point3.X + point4.X, point3.Y + point4.Y);
            int32_t num9 = 1;
            if (point5.X >= 0 && point5.Y >= 0 && point5.X < num3 && point5.Y < num4 && !this->map[point5.X][point5.Y].Solid)
            {
                for (int32_t n = 0; n < 4; n++)
                {
                    Microsoft::Xna::Framework::Point point6(point5.X + Pathfinder::directions[n].X, point5.Y + Pathfinder::directions[n].Y);
                    if (point6.X >= 0 && point6.Y >= 0 && point6.X < num3 && point6.Y < num4 && this->map[point6.X][point6.Y].Solid)
                    {
                        num9 = 7;
                        break;
                    }
                }
                if (fewerTurns && this->map[point3.X][point3.Y].Parent != nullptr && point5.X != this->map[point3.X][point3.Y].Parent.get_Value().X && point5.Y != this->map[point3.X][point3.Y].Parent.get_Value().Y)
                {
                    num9 += 4;
                }
                int32_t cost = this->map[point3.X][point3.Y].Cost;
                if (point4.Y != 0)
                {
                    num9 += (int32_t)((float)cost * 0.5f);
                }
                int32_t num10 = cost + num9;
                if (this->map[point5.X][point5.Y].Cost > num10)
                {
                    this->map[point5.X][point5.Y].Cost = num10;
                    this->map[point5.X][point5.Y].Parent = System::Nullable<Microsoft::Xna::Framework::Point>(point3);
                    int32_t num11 = this->active->BinarySearch(point5, this->comparer);
                    if (num11 < 0)
                    {
                        num11 = ~num11;
                    }
                    this->active->Insert(num11, point5);
                    if (point5 == point2)
                    {
                        flag = true;
                        break;
                    }
                }
            }
        }
    }
    if (!flag)
    {
        if (logging)
        {
            Calc::Log(System::MakeArray<System::SharedPtr<System::Object>>({System::ExplicitCast<System::Object>(u"PF: FAILED - ran out of active nodes, can't find ending")}));
        }
        return false;
    }
    path->Clear();
    Microsoft::Xna::Framework::Point point7 = point2;
    int32_t num12 = 0;
    while (point7 != point && num12++ < 1000)
    {
        path->Add(Microsoft::Xna::Framework::Vector2((float)point7.X + 0.5f, (float)point7.Y + 0.5f) * 8.f + this->level->get_LevelOffset());
        point7 = this->map[point7.X][point7.Y].Parent.get_Value();
    }
    if (num12 >= 1000)
    {
        System::Console::WriteLine(u"WARNING: Pathfinder 'succeeded' but then was unable to work out its path?");
        return false;
    }
    int32_t num13 = 1;
    while (num13 < path->get_Count() - 1 && path->get_Count() > 2)
    {
        if ((path->idx_get(num13).X == path->idx_get(num13 - 1).X && path->idx_get(num13).X == path->idx_get(num13 + 1).X) || (path->idx_get(num13).Y == path->idx_get(num13 - 1).Y && path->idx_get(num13).Y == path->idx_get(num13 + 1).Y))
        {
            path->RemoveAt(num13);
            num13--;
        }
        num13++;
    }
    path->Reverse();
    this->lastPath = path;
    if (logging)
    {
        Calc::Log(System::MakeArray<System::SharedPtr<System::Object>>({System::ExplicitCast<System::Object>(u"PF: SUCCESS")}));
    }
    return true;
}

void Pathfinder::Render()
{
    for (int32_t i = 0; i < 200; i++)
    {
        for (int32_t j = 0; j < 200; j++)
        {
            if (this->map[i][j].Solid)
            {
                Draw::Rect((float)(this->level->get_Bounds().get_Left() + i * 8), (float)(this->level->get_Bounds().get_Top() + j * 8), 8.f, 8.f, Microsoft::Xna::Framework::Color::get_Red() * 0.25f);
            }
        }
    }
    if (this->lastPath != nullptr)
    {
        Microsoft::Xna::Framework::Vector2 vector = this->lastPath->idx_get(0);
        for (int32_t k = 1; k < this->lastPath->get_Count(); k++)
        {
            Microsoft::Xna::Framework::Vector2 vector2 = this->lastPath->idx_get(k);
            Draw::Line(vector, vector2, Microsoft::Xna::Framework::Color::get_Red());
            Draw::Rect(vector.X - 2.f, vector.Y - 2.f, 4.f, 4.f, Microsoft::Xna::Framework::Color::get_Red());
            vector = vector2;
        }
        Draw::Rect(vector.X - 2.f, vector.Y - 2.f, 4.f, 4.f, Microsoft::Xna::Framework::Color::get_Red());
    }
    Draw::Rect((float)(this->level->get_Bounds().get_Left() + this->debugLastStart.X * 8 + 2), (float)(this->level->get_Bounds().get_Top() + this->debugLastStart.Y * 8 + 2), 4.f, 4.f, Microsoft::Xna::Framework::Color::get_Green());
    Draw::Rect((float)(this->level->get_Bounds().get_Left() + this->debugLastEnd.X * 8 + 2), (float)(this->level->get_Bounds().get_Top() + this->debugLastEnd.Y * 8 + 2), 4.f, 4.f, Microsoft::Xna::Framework::Color::get_Green());
}

Pathfinder::__StaticConstructor__::__StaticConstructor__()
{
    directions = System::MakeArray<Microsoft::Xna::Framework::Point>({Microsoft::Xna::Framework::Point(1, 0), Microsoft::Xna::Framework::Point(0, 1), Microsoft::Xna::Framework::Point(-1, 0), Microsoft::Xna::Framework::Point(0, -1)});
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Pathfinder::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::Pathfinder::level", this->level);
    result.Add("Celeste::Pathfinder::map", this->map);
    result.Add("Celeste::Pathfinder::active", this->active);
    result.Add("Celeste::Pathfinder::comparer", this->comparer);
    result.Add("Celeste::Pathfinder::lastPath", this->lastPath);
    result.Add("Celeste::Pathfinder::debugLastStart", this->debugLastStart);
    result.Add("Celeste::Pathfinder::debugLastEnd", this->debugLastEnd);
}
#endif

} // namespace Celeste
