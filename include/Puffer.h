#pragma once

#include <system/shared_ptr.h>

#include "Monocle/SimpleCurve.h"
#include "CollisionData.h"
#include "Collision.h"
#include "Actor.h"

namespace Celeste
{
class EntityData;
class JumpThru;
class Player;
class Solid;
class Spring;
} // namespace Celeste
namespace Monocle
{
class Circle;
class SineWave;
class Sprite;
class Wiggler;
} // namespace Monocle

namespace Celeste {

// Token: 0x020001A9 RID: 425
class Puffer : public Actor
{
    typedef Puffer ThisType;
    typedef Actor BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    enum class States
    {
        Idle,
        Hit,
        Gone
    };
    
    
public:

    void _anonymous_method_0(System::SharedPtr<Puffer> self, float v);
    
    Puffer(Microsoft::Xna::Framework::Vector2 position, bool faceRight);
    Puffer(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    bool IsRiding(System::SharedPtr<JumpThru> jumpThru) override;
    bool IsRiding(System::SharedPtr<Solid> solid) override;
    void Render() override;
    void Update() override;
    bool HitSpring(System::SharedPtr<Spring> spring);
    
protected:

    void OnSquish(CollisionData data) override;
    
    virtual ~Puffer();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const float RespawnTime;
    static const float RespawnMoveTime;
    static const float BounceSpeed;
    static const float ExplodeRadius;
    static const float DetectRadius;
    static const float StunnedAccel;
    static const float AlertedRadius;
    static const float CantExplodeTime;
    System::SharedPtr<Monocle::Sprite> sprite;
    Puffer::States state;
    Microsoft::Xna::Framework::Vector2 startPosition;
    Microsoft::Xna::Framework::Vector2 anchorPosition;
    Microsoft::Xna::Framework::Vector2 lastSpeedPosition;
    Microsoft::Xna::Framework::Vector2 lastSinePosition;
    System::SharedPtr<Monocle::Circle> pushRadius;
    System::SharedPtr<Monocle::Circle> breakWallsRadius;
    System::SharedPtr<Monocle::Circle> detectRadius;
    System::SharedPtr<Monocle::SineWave> idleSine;
    Microsoft::Xna::Framework::Vector2 hitSpeed;
    float goneTimer;
    float cannotHitTimer;
    Collision onCollideV;
    Collision onCollideH;
    float alertTimer;
    System::SharedPtr<Monocle::Wiggler> bounceWiggler;
    System::SharedPtr<Monocle::Wiggler> inflateWiggler;
    Microsoft::Xna::Framework::Vector2 scale;
    Monocle::SimpleCurve returnCurve;
    float cantExplodeTimer;
    Microsoft::Xna::Framework::Vector2 lastPlayerPos;
    float playerAliveFade;
    Microsoft::Xna::Framework::Vector2 facing;
    float eyeSpin;
    
    void OnCollideH(CollisionData data);
    void OnCollideV(CollisionData data);
    void GotoIdle();
    void GotoHit(Microsoft::Xna::Framework::Vector2 from);
    void GotoHitSpeed(Microsoft::Xna::Framework::Vector2 speed);
    void GotoGone();
    void Explode();
    bool ProximityExplodeCheck();
    bool AlertedCheck();
    void Alert(bool restart, bool playSfx);
    void OnPlayer(System::SharedPtr<Player> player);
    
};

} // namespace Celeste


