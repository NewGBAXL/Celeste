#pragma once

#include <system/shared_ptr.h>

#include "Monocle/Entity.h"

namespace Celeste
{
class BloomPoint;
class EntityData;
class Holdable;
class Level;
class Player;
class Seeker;
class SoundSource;
class Switch;
} // namespace Celeste
namespace Monocle
{
class Entity;
class MTexture;
class ParticleType;
class Sprite;
class Wiggler;
} // namespace Monocle

namespace Celeste {

// Token: 0x0200034B RID: 843
class TouchSwitch : public Monocle::Entity
{
    typedef TouchSwitch ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static System::SharedPtr<Monocle::ParticleType> P_Fire;
    static System::SharedPtr<Monocle::ParticleType> P_FireWhite;
    System::SharedPtr<Celeste::Switch> Switch;
    
    void _anonymous_method_0(System::SharedPtr<TouchSwitch> self);
    void _anonymous_method_1(System::SharedPtr<TouchSwitch> self);
    void _anonymous_method_2(System::SharedPtr<TouchSwitch> self);
    void _anonymous_method_3(System::SharedPtr<TouchSwitch> self, float v);
    
    TouchSwitch(Microsoft::Xna::Framework::Vector2 position);
    TouchSwitch(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void TurnOn();
    void Update() override;
    void Render() override;
    
protected:

    virtual ~TouchSwitch();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Level> get_level();
    
    System::SharedPtr<SoundSource> touchSfx;
    System::SharedPtr<Monocle::MTexture> border;
    System::SharedPtr<Monocle::Sprite> icon;
    Microsoft::Xna::Framework::Color inactiveColor;
    Microsoft::Xna::Framework::Color activeColor;
    Microsoft::Xna::Framework::Color finishColor;
    float ease;
    System::SharedPtr<Monocle::Wiggler> wiggler;
    Microsoft::Xna::Framework::Vector2 pulse;
    float timer;
    System::SharedPtr<BloomPoint> bloom;
    
    void OnPlayer(System::SharedPtr<Player> player);
    void OnHoldable(System::SharedPtr<Holdable> h);
    void OnSeeker(System::SharedPtr<Seeker> seeker);
    
};

} // namespace Celeste


