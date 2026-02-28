#include "Monocle/TileGrid.h"

#include <system/scope_guard.h>

#include "Monocle/VirtualMap.h"
#include "Monocle/Tileset.h"
#include "Monocle/MTexture.h"
#include "Monocle/Entity.h"
#include "Monocle/Camera.h"
#include "Monocle/Calc.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(1438233709u, ::Monocle::TileGrid, ThisTypeBaseTypesInfo);

int32_t TileGrid::get_TileWidth()
{
    return pr_TileWidth;
}

void TileGrid::set_TileWidth(int32_t value)
{
    pr_TileWidth = value;
}

int32_t TileGrid::get_TileHeight()
{
    return pr_TileHeight;
}

void TileGrid::set_TileHeight(int32_t value)
{
    pr_TileHeight = value;
}

int32_t TileGrid::get_TilesX()
{
    return this->Tiles->Columns;
}

int32_t TileGrid::get_TilesY()
{
    return this->Tiles->Rows;
}

TileGrid::TileGrid(int32_t tileWidth, int32_t tileHeight, int32_t tilesX, int32_t tilesY) : Component(false, true)
    , pr_TileWidth(0), pr_TileHeight(0), Color(Microsoft::Xna::Framework::Color::get_White()), VisualExtend(0)
    , Alpha(1.f)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->set_TileWidth(tileWidth);
    this->set_TileHeight(tileHeight);
    this->Tiles = System::MakeObject<VirtualMap<System::SharedPtr<MTexture>>>(tilesX, tilesY, nullptr);
}

void TileGrid::Populate(System::SharedPtr<Tileset> tileset, System::ArrayPtr<std::vector<int32_t>> tiles, int32_t offsetX /* = 0*/, int32_t offsetY /* = 0*/)
{
    int32_t num = 0;
    while (num < tiles->GetLength(0) && num + offsetX < this->get_TilesX())
    {
        int32_t num2 = 0;
        while (num2 < tiles->GetLength(1) && num2 + offsetY < this->get_TilesY())
        {
            this->Tiles->idx_set(num + offsetX, num2 + offsetY, tileset->idx_get(tiles[num][num2]));
            num2++;
        }
        num++;
    }
}

void TileGrid::Overlay(System::SharedPtr<Tileset> tileset, System::ArrayPtr<std::vector<int32_t>> tiles, int32_t offsetX /* = 0*/, int32_t offsetY /* = 0*/)
{
    int32_t num = 0;
    while (num < tiles->GetLength(0) && num + offsetX < this->get_TilesX())
    {
        int32_t num2 = 0;
        while (num2 < tiles->GetLength(1) && num2 + offsetY < this->get_TilesY())
        {
            if (tiles[num][num2] >= 0)
            {
                this->Tiles->idx_set(num + offsetX, num2 + offsetY, tileset->idx_get(tiles[num][num2]));
            }
            num2++;
        }
        num++;
    }
}

void TileGrid::Extend(int32_t left, int32_t right, int32_t up, int32_t down)
{
    this->Position -= Microsoft::Xna::Framework::Vector2((float)(left * this->get_TileWidth()), (float)(up * this->get_TileHeight()));
    int32_t num = this->get_TilesX() + left + right;
    int32_t num2 = this->get_TilesY() + up + down;
    if (num <= 0 || num2 <= 0)
    {
        this->Tiles = System::MakeObject<VirtualMap<System::SharedPtr<MTexture>>>(0, 0, nullptr);
        return;
    }
    System::SharedPtr<VirtualMap<System::SharedPtr<MTexture>>> virtualMap = System::MakeObject<VirtualMap<System::SharedPtr<MTexture>>>(num, num2, nullptr);
    for (int32_t i = 0; i < this->get_TilesX(); i++)
    {
        for (int32_t j = 0; j < this->get_TilesY(); j++)
        {
            int32_t num3 = i + left;
            int32_t num4 = j + up;
            if (num3 >= 0 && num3 < num && num4 >= 0 && num4 < num2)
            {
                virtualMap->idx_set(num3, num4, this->Tiles->idx_get(i, j));
            }
        }
    }
    for (int32_t k = 0; k < left; k++)
    {
        for (int32_t l = 0; l < num2; l++)
        {
            virtualMap->idx_set(k, l, this->Tiles->idx_get(0, Calc::Clamp(l - up, 0, this->get_TilesY() - 1)));
        }
    }
    for (int32_t m = num - right; m < num; m++)
    {
        for (int32_t n = 0; n < num2; n++)
        {
            virtualMap->idx_set(m, n, this->Tiles->idx_get(this->get_TilesX() - 1, Calc::Clamp(n - up, 0, this->get_TilesY() - 1)));
        }
    }
    for (int32_t num5 = 0; num5 < up; num5++)
    {
        for (int32_t num6 = 0; num6 < num; num6++)
        {
            virtualMap->idx_set(num6, num5, this->Tiles->idx_get(Calc::Clamp(num6 - left, 0, this->get_TilesX() - 1), 0));
        }
    }
    for (int32_t num7 = num2 - down; num7 < num2; num7++)
    {
        for (int32_t num8 = 0; num8 < num; num8++)
        {
            virtualMap->idx_set(num8, num7, this->Tiles->idx_get(Calc::Clamp(num8 - left, 0, this->get_TilesX() - 1), this->get_TilesY() - 1));
        }
    }
    this->Tiles = virtualMap;
}

void TileGrid::FillRect(int32_t x, int32_t y, int32_t columns, int32_t rows, System::SharedPtr<MTexture> tile)
{
    int32_t num = System::Math::Max(0, x);
    int32_t num2 = System::Math::Max(0, y);
    int32_t num3 = System::Math::Min(this->get_TilesX(), x + columns);
    int32_t num4 = System::Math::Min(this->get_TilesY(), y + rows);
    for (int32_t i = num; i < num3; i++)
    {
        for (int32_t j = num2; j < num4; j++)
        {
            this->Tiles->idx_set(i, j, tile);
        }
    }
}

void TileGrid::Clear()
{
    for (int32_t i = 0; i < this->get_TilesX(); i++)
    {
        for (int32_t j = 0; j < this->get_TilesY(); j++)
        {
            this->Tiles->idx_set(i, j, nullptr);
        }
    }
}

Microsoft::Xna::Framework::Rectangle TileGrid::GetClippedRenderTiles()
{
    Microsoft::Xna::Framework::Vector2 vector = Monocle::Component::get_Entity()->Position + this->Position;
    int32_t num;
    int32_t num2;
    int32_t num3;
    int32_t num4;
    if (this->ClipCamera == nullptr)
    {
        num = -this->VisualExtend;
        num2 = -this->VisualExtend;
        num3 = this->get_TilesX() + this->VisualExtend;
        num4 = this->get_TilesY() + this->VisualExtend;
    }
    else
    {
        System::SharedPtr<Camera> clipCamera = this->ClipCamera;
        num = (int32_t)System::Math::Max(0.0, System::Math::Floor((double)((clipCamera->get_Left() - vector.X) / (float)this->get_TileWidth())) - (double)this->VisualExtend);
        num2 = (int32_t)System::Math::Max(0.0, System::Math::Floor((double)((clipCamera->get_Top() - vector.Y) / (float)this->get_TileHeight())) - (double)this->VisualExtend);
        num3 = (int32_t)System::Math::Min((double)this->get_TilesX(), System::Math::Ceiling((double)((clipCamera->get_Right() - vector.X) / (float)this->get_TileWidth())) + (double)this->VisualExtend);
        num4 = (int32_t)System::Math::Min((double)this->get_TilesY(), System::Math::Ceiling((double)((clipCamera->get_Bottom() - vector.Y) / (float)this->get_TileHeight())) + (double)this->VisualExtend);
    }
    num = System::Math::Max(num, 0);
    num2 = System::Math::Max(num2, 0);
    num3 = System::Math::Min(num3, this->get_TilesX());
    num4 = System::Math::Min(num4, this->get_TilesY());
    return Microsoft::Xna::Framework::Rectangle(num, num2, num3 - num, num4 - num2);
}

void TileGrid::Render()
{
    this->RenderAt(Monocle::Component::get_Entity()->Position + this->Position);
}

void TileGrid::RenderAt(Microsoft::Xna::Framework::Vector2 position)
{
    if (this->Alpha <= 0.f)
    {
        return;
    }
    Microsoft::Xna::Framework::Rectangle clippedRenderTiles = this->GetClippedRenderTiles();
    Microsoft::Xna::Framework::Color color = this->Color * this->Alpha;
    for (int32_t i = clippedRenderTiles.get_Left(); i < clippedRenderTiles.get_Right(); i++)
    {
        for (int32_t j = clippedRenderTiles.get_Top(); j < clippedRenderTiles.get_Bottom(); j++)
        {
            System::SharedPtr<MTexture> mtexture = this->Tiles->idx_get(i, j);
            if (mtexture != nullptr)
            {
                mtexture->Draw(position + Microsoft::Xna::Framework::Vector2((float)(i * this->get_TileWidth()), (float)(j * this->get_TileHeight())), Microsoft::Xna::Framework::Vector2::get_Zero(), color);
            }
        }
    }
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void TileGrid::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Component::GetSharedMembers(result);
    
    result.Add("Monocle::TileGrid::Position", this->Position);
    result.Add("Monocle::TileGrid::Color", this->Color);
    result.Add("Monocle::TileGrid::Tiles", this->Tiles);
    result.Add("Monocle::TileGrid::ClipCamera", this->ClipCamera);
}
#endif

} // namespace Monocle
