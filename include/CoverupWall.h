#pragma once

#include <system/shared_ptr.h>

#include "Monocle/Entity.h"

namespace Celeste
{
class EffectCutout;
class EntityData;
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
class Scene;
class TileGrid;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000265 RID: 613
class CoverupWall : public Monocle::Entity
{
    typedef CoverupWall ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    CoverupWall(Microsoft::Xna::Framework::Vector2 position, char16_t tile, float width, float height);
    CoverupWall(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    
protected:

    virtual ~CoverupWall();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    char16_t fillTile;
    System::SharedPtr<Monocle::TileGrid> tiles;
    System::SharedPtr<EffectCutout> cutout;
    
};

} // namespace Celeste


