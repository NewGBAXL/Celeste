#pragma once

#include <system/shared_ptr.h>

#include "Monocle/Entity.h"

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
class Scene;
class TileGrid;
template <typename> class VirtualMap;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000359 RID: 857
class BackgroundTiles : public Monocle::Entity
{
    typedef BackgroundTiles ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::SharedPtr<Monocle::TileGrid> Tiles;
    
    BackgroundTiles(Microsoft::Xna::Framework::Vector2 position, System::SharedPtr<Monocle::VirtualMap<char16_t>> data);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    
protected:

    virtual ~BackgroundTiles();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Celeste


