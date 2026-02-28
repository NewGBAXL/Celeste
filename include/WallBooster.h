#pragma once

#include <system/object.h>

#include "Session.h"
#include "Monocle/Sprite.h"
#include "Monocle/Entity.h"

namespace Celeste
{
class ClimbBlocker;
class EntityData;
enum class Facings;
class SoundSource;
class StaticMover;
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
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class List;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x020001AE RID: 430
class WallBooster : public Monocle::Entity
{
    typedef WallBooster ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    Facings Facing;
    bool IceMode;
    
    WallBooster(Microsoft::Xna::Framework::Vector2 position, float height, bool left, bool notCoreMode);
    WallBooster(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void _anonymous_method_0(System::SharedPtr<Monocle::Sprite> t);
    void Update() override;
    
protected:

    virtual ~WallBooster();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<StaticMover> staticMover;
    System::SharedPtr<ClimbBlocker> climbBlocker;
    System::SharedPtr<SoundSource> idleSfx;
    bool notCoreMode;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::Sprite>>> tiles;
    
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::Sprite>>> BuildSprite(bool left);
    void OnChangeMode(Session::CoreModes mode);
    void PositionIdleSfx();
    
};

} // namespace Celeste


