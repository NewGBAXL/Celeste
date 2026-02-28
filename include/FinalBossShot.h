#pragma once

#include <system/shared_ptr.h>

#include "Monocle/Entity.h"

namespace Celeste
{
class FinalBoss;
class Level;
class Player;
} // namespace Celeste
namespace Monocle
{
class Entity;
class ParticleType;
class Scene;
class SineWave;
class Sprite;
} // namespace Monocle

namespace Celeste {

// Token: 0x020001A0 RID: 416
class FinalBossShot : public Monocle::Entity
{
    typedef FinalBossShot ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    enum class ShotPatterns
    {
        Single,
        Double,
        Triple
    };
    
    
public:

    static System::SharedPtr<Monocle::ParticleType> P_Trail;
    
    FinalBossShot();
    
    System::SharedPtr<FinalBossShot> Init(System::SharedPtr<FinalBoss> boss, System::SharedPtr<Player> target, float angleOffset = 0.f);
    System::SharedPtr<FinalBossShot> Init(System::SharedPtr<FinalBoss> boss, Microsoft::Xna::Framework::Vector2 target);
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Removed(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void Render() override;
    void Destroy();
    
protected:

    virtual ~FinalBossShot();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const float MoveSpeed;
    static const float CantKillTime;
    static const float AppearTime;
    System::SharedPtr<FinalBoss> boss;
    System::SharedPtr<Level> level;
    Microsoft::Xna::Framework::Vector2 speed;
    float particleDir;
    Microsoft::Xna::Framework::Vector2 anchor;
    Microsoft::Xna::Framework::Vector2 perp;
    System::SharedPtr<Player> target;
    Microsoft::Xna::Framework::Vector2 targetPt;
    float angleOffset;
    bool dead;
    float cantKillTimer;
    float appearTimer;
    bool hasBeenInCamera;
    System::SharedPtr<Monocle::SineWave> sine;
    float sineMult;
    System::SharedPtr<Monocle::Sprite> sprite;
    
    void InitSpeed();
    void OnPlayer(System::SharedPtr<Player> player);
    
};

} // namespace Celeste


