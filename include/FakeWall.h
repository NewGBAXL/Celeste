#pragma once

#include <system/shared_ptr.h>

#include "Monocle/Entity.h"
#include "EntityID.h"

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

// Token: 0x0200033F RID: 831
class FakeWall : public Monocle::Entity
{
    typedef FakeWall ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    enum class Modes
    {
        Wall,
        Block
    };
    
    
public:

    FakeWall(EntityID eid, Microsoft::Xna::Framework::Vector2 position, char16_t tile, float width, float height, FakeWall::Modes mode);
    FakeWall(EntityID eid, System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset, FakeWall::Modes mode);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void Render() override;
    
protected:

    virtual ~FakeWall();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    FakeWall::Modes mode;
    char16_t fillTile;
    System::SharedPtr<Monocle::TileGrid> tiles;
    bool fade;
    System::SharedPtr<EffectCutout> cutout;
    float transitionStartAlpha;
    bool transitionFade;
    EntityID eid;
    bool playRevealWhenTransitionedInto;
    
    void OnTransitionOutBegin();
    void OnTransitionOut(float percent);
    void OnTransitionInBegin();
    void OnTransitionIn(float percent);
    
};

} // namespace Celeste


