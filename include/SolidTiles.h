#pragma once

#include "Solid.h"

namespace Celeste
{
class AnimatedTiles;
class Player;
} // namespace Celeste
namespace Microsoft
{
namespace Xna
{
namespace Framework
{
class Vector2;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Entity;
class Grid;
class Scene;
class TileGrid;
template <typename> class VirtualMap;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000380 RID: 896
class SolidTiles : public Solid
{
    typedef SolidTiles ThisType;
    typedef Solid BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::SharedPtr<Monocle::TileGrid> Tiles;
    System::SharedPtr<Celeste::AnimatedTiles> AnimatedTiles;
    System::SharedPtr<Monocle::Grid> Grid;
    
    SolidTiles(Microsoft::Xna::Framework::Vector2 position, System::SharedPtr<Monocle::VirtualMap<char16_t>> data);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    int32_t GetWallSoundIndex(System::SharedPtr<Player> player, int32_t side) override;
    int32_t GetStepSoundIndex(System::SharedPtr<Monocle::Entity> entity) override;
    int32_t GetLandSoundIndex(System::SharedPtr<Monocle::Entity> entity) override;
    
protected:

    virtual ~SolidTiles();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Monocle::VirtualMap<char16_t>> tileTypes;
    
    int32_t CoreTileSurfaceIndex();
    int32_t SurfaceSoundIndexAt(Microsoft::Xna::Framework::Vector2 readPosition);
    
};

} // namespace Celeste


