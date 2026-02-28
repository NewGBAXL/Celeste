#pragma once

#include <system/array.h>
#include <cstdint>

#include "Session.h"
#include "Monocle/Entity.h"

namespace Celeste
{
class EntityData;
class Player;
class Session;
class SoundSource;
} // namespace Celeste
namespace Monocle
{
class Entity;
class ParticleType;
class Scene;
class Sprite;
class Wiggler;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000176 RID: 374
class FireBall : public Monocle::Entity
{
    typedef FireBall ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static System::SharedPtr<Monocle::ParticleType> P_FireTrail;
    static System::SharedPtr<Monocle::ParticleType> P_IceTrail;
    static System::SharedPtr<Monocle::ParticleType> P_IceBreak;
    
    FireBall(System::ArrayPtr<Microsoft::Xna::Framework::Vector2> nodes, int32_t amount, int32_t index, float offset, float speedMult, bool notCoreMode);
    FireBall(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void PositionTrackSfx();
    void Render() override;
    
protected:

    virtual ~FireBall();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const float FireSpeed;
    static const float IceSpeed;
    static const float IceSpeedMult;
    System::ArrayPtr<Microsoft::Xna::Framework::Vector2> nodes;
    int32_t amount;
    int32_t index;
    float offset;
    System::ArrayPtr<float> lengths;
    float speed;
    float speedMult;
    float percent;
    bool iceMode;
    bool broken;
    float mult;
    bool notCoreMode;
    System::SharedPtr<SoundSource> trackSfx;
    System::SharedPtr<Monocle::Sprite> sprite;
    System::SharedPtr<Monocle::Wiggler> hitWiggler;
    Microsoft::Xna::Framework::Vector2 hitDir;
    
    void OnPlayer(System::SharedPtr<Player> player);
    void KillPlayer(System::SharedPtr<Player> player);
    void OnBounce(System::SharedPtr<Player> player);
    void OnChangeMode(Session::CoreModes mode);
    Microsoft::Xna::Framework::Vector2 GetPercentPosition(float percent);
    
};

} // namespace Celeste


