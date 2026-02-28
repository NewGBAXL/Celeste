#include "Monocle/Grid.h"

#include <system/scope_guard.h>
#include <system/math.h>
#include <system/exceptions.h>

#include "Monocle/VirtualMap.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Draw.h"
#include "Monocle/ColliderList.h"
#include "Monocle/Camera.h"
#include "Monocle/Calc.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(2769479135u, ::Monocle::Grid, ThisTypeBaseTypesInfo);

float Grid::get_CellWidth()
{
    return pr_CellWidth;
}

void Grid::set_CellWidth(float value)
{
    pr_CellWidth = value;
}

float Grid::get_CellHeight()
{
    return pr_CellHeight;
}

void Grid::set_CellHeight(float value)
{
    pr_CellHeight = value;
}

int32_t Grid::get_CellsX()
{
    return this->Data->Columns;
}

int32_t Grid::get_CellsY()
{
    return this->Data->Rows;
}

float Grid::get_Width()
{
    return this->get_CellWidth() * (float)this->get_CellsX();
}

void Grid::set_Width(float value)
{
    throw System::NotImplementedException();
}

float Grid::get_Height()
{
    return this->get_CellHeight() * (float)this->get_CellsY();
}

void Grid::set_Height(float value)
{
    throw System::NotImplementedException();
}

bool Grid::get_IsEmpty()
{
    for (int32_t i = 0; i < this->get_CellsX(); i++)
    {
        for (int32_t j = 0; j < this->get_CellsY(); j++)
        {
            if (this->Data->idx_get(i, j))
            {
                return false;
            }
        }
    }
    return true;
}

float Grid::get_Left()
{
    return this->Position.X;
}

void Grid::set_Left(float value)
{
    this->Position.X = value;
}

float Grid::get_Top()
{
    return this->Position.Y;
}

void Grid::set_Top(float value)
{
    this->Position.Y = value;
}

float Grid::get_Right()
{
    return this->Position.X + this->get_Width();
}

void Grid::set_Right(float value)
{
    this->Position.X = value - this->get_Width();
}

float Grid::get_Bottom()
{
    return this->Position.Y + this->get_Height();
}

void Grid::set_Bottom(float value)
{
    this->Position.Y = value - this->get_Height();
}

Grid::Grid(int32_t cellsX, int32_t cellsY, float cellWidth, float cellHeight) : pr_CellWidth(0), pr_CellHeight(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Data = System::MakeObject<VirtualMap<bool>>(cellsX, cellsY, false);
    this->set_CellWidth(cellWidth);
    this->set_CellHeight(cellHeight);
}

Grid::Grid(float cellWidth, float cellHeight, System::String bitstring) : pr_CellWidth(0), pr_CellHeight(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->set_CellWidth(cellWidth);
    this->set_CellHeight(cellHeight);
    int32_t num = 0;
    int32_t num2 = 0;
    int32_t num3 = 1;
    for (int32_t i = 0; i < bitstring.get_Length(); i++)
    {
        if (bitstring[i] == u'\n')
        {
            num3++;
            num = System::Math::Max(num2, num);
            num2 = 0;
        }
        else
        {
            num2++;
        }
    }
    this->Data = System::MakeObject<VirtualMap<bool>>(num, num3, false);
    this->LoadBitstring(bitstring);
}

Grid::Grid(float cellWidth, float cellHeight, System::ArrayPtr<std::vector<bool>> data) : pr_CellWidth(0)
    , pr_CellHeight(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->set_CellWidth(cellWidth);
    this->set_CellHeight(cellHeight);
    this->Data = System::MakeObject<VirtualMap<bool>>(data, false);
}

Grid::Grid(float cellWidth, float cellHeight, System::SharedPtr<VirtualMap<bool>> data) : pr_CellWidth(0)
    , pr_CellHeight(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->set_CellWidth(cellWidth);
    this->set_CellHeight(cellHeight);
    this->Data = data;
}

void Grid::Extend(int32_t left, int32_t right, int32_t up, int32_t down)
{
    this->Position -= Microsoft::Xna::Framework::Vector2((float)left * this->get_CellWidth(), (float)up * this->get_CellHeight());
    int32_t num = this->Data->Columns + left + right;
    int32_t num2 = this->Data->Rows + up + down;
    if (num <= 0 || num2 <= 0)
    {
        this->Data = System::MakeObject<VirtualMap<bool>>(0, 0, false);
        return;
    }
    System::SharedPtr<VirtualMap<bool>> virtualMap = System::MakeObject<VirtualMap<bool>>(num, num2, false);
    for (int32_t i = 0; i < this->Data->Columns; i++)
    {
        for (int32_t j = 0; j < this->Data->Rows; j++)
        {
            int32_t num3 = i + left;
            int32_t num4 = j + up;
            if (num3 >= 0 && num3 < num && num4 >= 0 && num4 < num2)
            {
                virtualMap->idx_set(num3, num4, this->Data->idx_get(i, j));
            }
        }
    }
    for (int32_t k = 0; k < left; k++)
    {
        for (int32_t l = 0; l < num2; l++)
        {
            virtualMap->idx_set(k, l, this->Data->idx_get(0, Calc::Clamp(l - up, 0, this->Data->Rows - 1)));
        }
    }
    for (int32_t m = num - right; m < num; m++)
    {
        for (int32_t n = 0; n < num2; n++)
        {
            virtualMap->idx_set(m, n, this->Data->idx_get(this->Data->Columns - 1, Calc::Clamp(n - up, 0, this->Data->Rows - 1)));
        }
    }
    for (int32_t num5 = 0; num5 < up; num5++)
    {
        for (int32_t num6 = 0; num6 < num; num6++)
        {
            virtualMap->idx_set(num6, num5, this->Data->idx_get(Calc::Clamp(num6 - left, 0, this->Data->Columns - 1), 0));
        }
    }
    for (int32_t num7 = num2 - down; num7 < num2; num7++)
    {
        for (int32_t num8 = 0; num8 < num; num8++)
        {
            virtualMap->idx_set(num8, num7, this->Data->idx_get(Calc::Clamp(num8 - left, 0, this->Data->Columns - 1), this->Data->Rows - 1));
        }
    }
    this->Data = virtualMap;
}

void Grid::LoadBitstring(System::String bitstring)
{
    int32_t i = 0;
    int32_t num = 0;
    for (int32_t j = 0; j < bitstring.get_Length(); j++)
    {
        if (bitstring[j] == u'\n')
        {
            while (i < this->get_CellsX())
            {
                this->Data->idx_set(i, num, false);
                i++;
            }
            i = 0;
            num++;
            if (num >= this->get_CellsY())
            {
                return;
            }
        }
        else if (i < this->get_CellsX())
        {
            if (bitstring[j] == u'0')
            {
                this->Data->idx_set(i, num, false);
                i++;
            }
            else
            {
                this->Data->idx_set(i, num, true);
                i++;
            }
        }
    }
}

System::String Grid::GetBitstring()
{
    System::String text = u"";
    for (int32_t i = 0; i < this->get_CellsY(); i++)
    {
        if (i != 0)
        {
            text += u"\n";
        }
        for (int32_t j = 0; j < this->get_CellsX(); j++)
        {
            if (this->Data->idx_get(j, i))
            {
                text += u"1";
            }
            else
            {
                text += u"0";
            }
        }
    }
    return text;
}

void Grid::Clear(bool to /* = false*/)
{
    for (int32_t i = 0; i < this->get_CellsX(); i++)
    {
        for (int32_t j = 0; j < this->get_CellsY(); j++)
        {
            this->Data->idx_set(i, j, to);
        }
    }
}

void Grid::SetRect(int32_t x, int32_t y, int32_t width, int32_t height, bool to /* = true*/)
{
    if (x < 0)
    {
        width += x;
        x = 0;
    }
    if (y < 0)
    {
        height += y;
        y = 0;
    }
    if (x + width > this->get_CellsX())
    {
        width = this->get_CellsX() - x;
    }
    if (y + height > this->get_CellsY())
    {
        height = this->get_CellsY() - y;
    }
    for (int32_t i = 0; i < width; i++)
    {
        for (int32_t j = 0; j < height; j++)
        {
            this->Data->idx_set(x + i, y + j, to);
        }
    }
}

bool Grid::CheckRect(int32_t x, int32_t y, int32_t width, int32_t height)
{
    if (x < 0)
    {
        width += x;
        x = 0;
    }
    if (y < 0)
    {
        height += y;
        y = 0;
    }
    if (x + width > this->get_CellsX())
    {
        width = this->get_CellsX() - x;
    }
    if (y + height > this->get_CellsY())
    {
        height = this->get_CellsY() - y;
    }
    for (int32_t i = 0; i < width; i++)
    {
        for (int32_t j = 0; j < height; j++)
        {
            if (this->Data->idx_get(x + i, y + j))
            {
                return true;
            }
        }
    }
    return false;
}

bool Grid::CheckColumn(int32_t x)
{
    for (int32_t i = 0; i < this->get_CellsY(); i++)
    {
        if (!this->Data->idx_get(x, i))
        {
            return false;
        }
    }
    return true;
}

bool Grid::CheckRow(int32_t y)
{
    for (int32_t i = 0; i < this->get_CellsX(); i++)
    {
        if (!this->Data->idx_get(i, y))
        {
            return false;
        }
    }
    return true;
}

bool Grid::idx_get(int32_t x, int32_t y)
{
    return x >= 0 && y >= 0 && x < this->get_CellsX() && y < this->get_CellsY() && this->Data->idx_get(x, y);
}

void Grid::idx_set(int32_t x, int32_t y, bool value)
{
    this->Data->idx_set(x, y, value);
}

System::SharedPtr<Collider> Grid::Clone()
{
    return System::MakeObject<Grid>(this->get_CellWidth(), this->get_CellHeight(), this->Data->Clone());
}

void Grid::Render(System::SharedPtr<Camera> camera, Microsoft::Xna::Framework::Color color)
{
    if (camera == nullptr)
    {
        for (int32_t i = 0; i < this->get_CellsX(); i++)
        {
            for (int32_t j = 0; j < this->get_CellsY(); j++)
            {
                if (this->Data->idx_get(i, j))
                {
                    Draw::HollowRect(Monocle::Collider::get_AbsoluteLeft() + (float)i * this->get_CellWidth(), Monocle::Collider::get_AbsoluteTop() + (float)j * this->get_CellHeight(), this->get_CellWidth(), this->get_CellHeight(), color);
                }
            }
        }
        return;
    }
    int32_t num = (int32_t)System::Math::Max(0.f, (camera->get_Left() - Monocle::Collider::get_AbsoluteLeft()) / this->get_CellWidth());
    int32_t num2 = (int32_t)System::Math::Min((double)(this->get_CellsX() - 1), System::Math::Ceiling((double)((camera->get_Right() - Monocle::Collider::get_AbsoluteLeft()) / this->get_CellWidth())));
    int32_t num3 = (int32_t)System::Math::Max(0.f, (camera->get_Top() - Monocle::Collider::get_AbsoluteTop()) / this->get_CellHeight());
    int32_t num4 = (int32_t)System::Math::Min((double)(this->get_CellsY() - 1), System::Math::Ceiling((double)((camera->get_Bottom() - Monocle::Collider::get_AbsoluteTop()) / this->get_CellHeight())));
    for (int32_t k = num; k <= num2; k++)
    {
        for (int32_t l = num3; l <= num4; l++)
        {
            if (this->Data->idx_get(k, l))
            {
                Draw::HollowRect(Monocle::Collider::get_AbsoluteLeft() + (float)k * this->get_CellWidth(), Monocle::Collider::get_AbsoluteTop() + (float)l * this->get_CellHeight(), this->get_CellWidth(), this->get_CellHeight(), color);
            }
        }
    }
}

bool Grid::Collide(Microsoft::Xna::Framework::Vector2 point)
{
    return point.X >= Monocle::Collider::get_AbsoluteLeft() && point.Y >= Monocle::Collider::get_AbsoluteTop() && point.X < Monocle::Collider::get_AbsoluteRight() && point.Y < Monocle::Collider::get_AbsoluteBottom() && this->Data->idx_get((int32_t)((point.X - Monocle::Collider::get_AbsoluteLeft()) / this->get_CellWidth()), (int32_t)((point.Y - Monocle::Collider::get_AbsoluteTop()) / this->get_CellHeight()));
}

bool Grid::Collide(Microsoft::Xna::Framework::Rectangle rect)
{
    if (rect.Intersects(Monocle::Collider::get_Bounds()))
    {
        int32_t num = (int32_t)(((float)rect.get_Left() - Monocle::Collider::get_AbsoluteLeft()) / this->get_CellWidth());
        int32_t num2 = (int32_t)(((float)rect.get_Top() - Monocle::Collider::get_AbsoluteTop()) / this->get_CellHeight());
        int32_t width = (int32_t)(((float)rect.get_Right() - Monocle::Collider::get_AbsoluteLeft() - 1.f) / this->get_CellWidth()) - num + 1;
        int32_t height = (int32_t)(((float)rect.get_Bottom() - Monocle::Collider::get_AbsoluteTop() - 1.f) / this->get_CellHeight()) - num2 + 1;
        return this->CheckRect(num, num2, width, height);
    }
    return false;
}

bool Grid::Collide(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to)
{
    from -= Monocle::Collider::get_AbsolutePosition();
    to -= Monocle::Collider::get_AbsolutePosition();
    from /= Microsoft::Xna::Framework::Vector2(this->get_CellWidth(), this->get_CellHeight());
    to /= Microsoft::Xna::Framework::Vector2(this->get_CellWidth(), this->get_CellHeight());
    bool flag = System::Math::Abs(to.Y - from.Y) > System::Math::Abs(to.X - from.X);
    if (flag)
    {
        float x = from.X;
        from.X = from.Y;
        from.Y = x;
        x = to.X;
        to.X = to.Y;
        to.Y = x;
    }
    if (from.X > to.X)
    {
        Microsoft::Xna::Framework::Vector2 vector = from;
        from = to;
        to = vector;
    }
    float num = 0.f;
    float num2 = System::Math::Abs(to.Y - from.Y) / (to.X - from.X);
    int32_t num3 = (from.Y < to.Y) ? 1 : -1;
    int32_t num4 = (int32_t)from.Y;
    int32_t num5 = (int32_t)to.X;
    for (int32_t i = (int32_t)from.X; i <= num5; i++)
    {
        if (flag)
        {
            if (this->idx_get(num4, i))
            {
                return true;
            }
        }
        else if (this->idx_get(i, num4))
        {
            return true;
        }
        num += num2;
        if (num >= 0.5f)
        {
            num4 += num3;
            num -= 1.f;
        }
    }
    return false;
}

bool Grid::Collide(System::SharedPtr<Hitbox> hitbox)
{
    return this->Collide(hitbox->get_Bounds());
}

bool Grid::Collide(System::SharedPtr<Grid> grid)
{
    throw System::NotImplementedException();
}

bool Grid::Collide(System::SharedPtr<Circle> circle)
{
    return false;
}

bool Grid::Collide(System::SharedPtr<ColliderList> list)
{
    return list->Collide(System::MakeSharedPtr(this));
}

bool Grid::IsBitstringEmpty(System::String bitstring)
{
    for (int32_t i = 0; i < bitstring.get_Length(); i++)
    {
        if (bitstring[i] == u'1')
        {
            return false;
        }
    }
    return true;
}

Grid::~Grid()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Grid::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Collider::GetSharedMembers(result);
    
    result.Add("Monocle::Grid::Data", this->Data);
}
#endif

} // namespace Monocle
