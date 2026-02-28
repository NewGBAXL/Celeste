#pragma once

#include <system/object.h>

#include "Platform.h"
#include "Monocle/Entity.h"

namespace Celeste
{
class EntityData;
class Holdable;
class Player;
class Puffer;
class Seeker;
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
class Sprite;
class Wiggler;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000354 RID: 852
class Spring : public Monocle::Entity
{
    typedef Spring ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    enum class Orientations
    {
        Floor,
        WallLeft,
        WallRight
    };
    
    
public:

    Spring::Orientations Orientation;
    Microsoft::Xna::Framework::Color DisabledColor;
    bool VisibleWhenDisabled;
    
    void _anonymous_method_0(System::SharedPtr<Spring> self, System::SharedPtr<Platform> p);
    void _anonymous_method_1(System::SharedPtr<Spring> self, float v);
    
    Spring(Microsoft::Xna::Framework::Vector2 position, Spring::Orientations orientation, bool playerCanUse);
    Spring(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset, Spring::Orientations orientation);
    
    void Render() override;
    
protected:

    virtual ~Spring();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Monocle::Sprite> sprite;
    System::SharedPtr<Monocle::Wiggler> wiggler;
    System::SharedPtr<StaticMover> staticMover;
    bool playerCanUse;
    
    void OnEnable();
    void OnDisable();
    void OnCollide(System::SharedPtr<Player> player);
    void BounceAnimate();
    void OnHoldable(System::SharedPtr<Holdable> h);
    void OnPuffer(System::SharedPtr<Puffer> p);
    void OnSeeker(System::SharedPtr<Seeker> seeker);
    
};

} // namespace Celeste


