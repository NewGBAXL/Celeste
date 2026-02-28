#pragma once

#include <system/shared_ptr.h>

#include "Monocle/Entity.h"

namespace Celeste
{
class DustGraphic;
class EntityData;
class Holdable;
class Player;
class Solid;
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
class ParticleType;
} // namespace Monocle

namespace Celeste {

// Token: 0x020002C1 RID: 705
class DustStaticSpinner : public Monocle::Entity
{
    typedef DustStaticSpinner ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static System::SharedPtr<Monocle::ParticleType> P_Move;
    static const float ParticleInterval;
    System::SharedPtr<DustGraphic> Sprite;
    
    DustStaticSpinner(Microsoft::Xna::Framework::Vector2 position, bool attachToSolid, bool ignoreSolids = false);
    DustStaticSpinner(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void ForceInstantiate();
    void Update() override;
    
protected:

    virtual ~DustStaticSpinner();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    float offset;
    
    void OnShake(Microsoft::Xna::Framework::Vector2 pos);
    bool IsRiding(System::SharedPtr<Solid> solid);
    void OnPlayer(System::SharedPtr<Player> player);
    void OnHoldable(System::SharedPtr<Holdable> h);
    
};

} // namespace Celeste


