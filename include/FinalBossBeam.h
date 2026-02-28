#pragma once

#include <system/array.h>
#include <cstdint>

#include "Monocle/Entity.h"

namespace Celeste
{
class FinalBoss;
class Player;
} // namespace Celeste
namespace Microsoft
{
namespace Xna
{
namespace Framework
{
class Color;
class Vector2;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Entity;
class ParticleType;
class Scene;
class Sprite;
} // namespace Monocle

namespace Celeste {

// Token: 0x0200019E RID: 414
class FinalBossBeam : public Monocle::Entity
{
    typedef FinalBossBeam ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static System::SharedPtr<Monocle::ParticleType> P_Dissipate;
    static const float ChargeTime;
    static const float FollowTime;
    static const float ActiveTime;
    
    void _anonymous_method_0(System::SharedPtr<FinalBossBeam> self, System::String anim);
    
    FinalBossBeam();
    
    System::SharedPtr<FinalBossBeam> Init(System::SharedPtr<FinalBoss> boss, System::SharedPtr<Player> target);
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void Render() override;
    void Destroy();
    
protected:

    virtual ~FinalBossBeam();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const float AngleStartOffset;
    static const float RotationSpeed;
    static const float CollideCheckSep;
    static const float BeamLength;
    static const float BeamStartDist;
    static const int32_t BeamsDrawn;
    static const float SideDarknessAlpha;
    System::SharedPtr<FinalBoss> boss;
    System::SharedPtr<Player> player;
    System::SharedPtr<Monocle::Sprite> beamSprite;
    System::SharedPtr<Monocle::Sprite> beamStartSprite;
    float chargeTimer;
    float followTimer;
    float activeTimer;
    float angle;
    float beamAlpha;
    float sideFadeAlpha;
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> fade;
    
    void DissipateParticles();
    void PlayerCollideCheck();
    void Quad(int32_t& v, Microsoft::Xna::Framework::Vector2 offset, Microsoft::Xna::Framework::Vector2 a, Microsoft::Xna::Framework::Vector2 b, Microsoft::Xna::Framework::Vector2 c, Microsoft::Xna::Framework::Vector2 d, Microsoft::Xna::Framework::Color ab, Microsoft::Xna::Framework::Color cd);
    
};

} // namespace Celeste


