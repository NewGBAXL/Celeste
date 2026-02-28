#pragma once

#include "Monocle/Component.h"

namespace Microsoft
{
namespace Xna
{
namespace Framework
{
class Rectangle;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Camera;
class Component;
class MTexture;
class Tileset;
template <typename> class VirtualMap;
} // namespace Monocle

namespace Monocle {

// Token: 0x020000FA RID: 250
class TileGrid : public Component
{
    typedef TileGrid ThisType;
    typedef Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    int32_t get_TileWidth();
    int32_t get_TileHeight();
    int32_t get_TilesX();
    int32_t get_TilesY();
    
    Microsoft::Xna::Framework::Vector2 Position;
    Microsoft::Xna::Framework::Color Color;
    int32_t VisualExtend;
    System::SharedPtr<VirtualMap<System::SharedPtr<MTexture>>> Tiles;
    System::SharedPtr<Camera> ClipCamera;
    float Alpha;
    
    TileGrid(int32_t tileWidth, int32_t tileHeight, int32_t tilesX, int32_t tilesY);
    
    void Populate(System::SharedPtr<Tileset> tileset, System::ArrayPtr<std::vector<int32_t>> tiles, int32_t offsetX = 0, int32_t offsetY = 0);
    void Overlay(System::SharedPtr<Tileset> tileset, System::ArrayPtr<std::vector<int32_t>> tiles, int32_t offsetX = 0, int32_t offsetY = 0);
    void Extend(int32_t left, int32_t right, int32_t up, int32_t down);
    void FillRect(int32_t x, int32_t y, int32_t columns, int32_t rows, System::SharedPtr<MTexture> tile);
    void Clear();
    Microsoft::Xna::Framework::Rectangle GetClippedRenderTiles();
    void Render() override;
    void RenderAt(Microsoft::Xna::Framework::Vector2 position);
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    int32_t pr_TileWidth;
    
    void set_TileWidth(int32_t value);
    
    int32_t pr_TileHeight;
    
    void set_TileHeight(int32_t value);
    
};

} // namespace Monocle


