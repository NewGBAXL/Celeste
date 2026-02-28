#include "Monocle/Tileset.h"

#include <system/scope_guard.h>
#include <system/multi_array.h>

#include "Monocle/MTexture.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(881418427u, ::Monocle::Tileset, ThisTypeBaseTypesInfo);

System::SharedPtr<MTexture> Tileset::get_Texture()
{
    return pr_Texture;
}

void Tileset::set_Texture(System::SharedPtr<MTexture> value)
{
    pr_Texture = value;
}

int32_t Tileset::get_TileWidth()
{
    return pr_TileWidth;
}

void Tileset::set_TileWidth(int32_t value)
{
    pr_TileWidth = value;
}

int32_t Tileset::get_TileHeight()
{
    return pr_TileHeight;
}

void Tileset::set_TileHeight(int32_t value)
{
    pr_TileHeight = value;
}

Tileset::Tileset(System::SharedPtr<MTexture> texture, int32_t tileWidth, int32_t tileHeight) : pr_TileWidth(0)
    , pr_TileHeight(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->set_Texture(texture);
    this->set_TileWidth(tileWidth);
    this->set_TileHeight(this->get_TileHeight());
    this->tiles = System::MakeArray<std::vector<System::SharedPtr<MTexture>>>(this->get_Texture()->get_Width() / tileWidth);
    RESIZE_MARRAY(i1, this->tiles->data(), this->get_Texture()->get_Height() / tileHeight)
    RESIZE_MARRAY_END()
    
    for (int32_t i = 0; i < this->get_Texture()->get_Width() / tileWidth; i++)
    {
        for (int32_t j = 0; j < this->get_Texture()->get_Height() / tileHeight; j++)
        {
            this->tiles[i][j] = System::MakeObject<MTexture>(this->get_Texture(), i * tileWidth, j * tileHeight, tileWidth, tileHeight);
        }
    }
}

System::SharedPtr<MTexture> Tileset::idx_get(int32_t x, int32_t y)
{
    return this->tiles[x][y];
}

System::SharedPtr<MTexture> Tileset::idx_get(int32_t index)
{
    if (index < 0)
    {
        return nullptr;
    }
    return this->tiles[index % this->tiles->GetLength(0)][index / this->tiles->GetLength(0)];
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Tileset::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Monocle::Tileset::pr_Texture", this->pr_Texture);
    result.Add("Monocle::Tileset::tiles", this->tiles);
}
#endif

} // namespace Monocle
