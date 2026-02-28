#pragma once

#include <system/object.h>
#include <system/nullable.h>

#include "Session.h"
#include "Monocle/Tween.h"
#include "Monocle/Entity.h"

namespace Celeste
{
class BloomPoint;
class EntityData;
class Player;
class Session;
class VertexLight;
} // namespace Celeste
namespace Monocle
{
class Entity;
class ParticleType;
class Scene;
class SineWave;
class Sprite;
class Tween;
class Wiggler;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000189 RID: 393
class Bumper : public Monocle::Entity
{
    typedef Bumper ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static System::SharedPtr<Monocle::ParticleType> P_Ambience;
    static System::SharedPtr<Monocle::ParticleType> P_Launch;
    static System::SharedPtr<Monocle::ParticleType> P_FireAmbience;
    static System::SharedPtr<Monocle::ParticleType> P_FireHit;
    
    void _anonymous_method_0(System::SharedPtr<Bumper> self, System::SharedPtr<Monocle::Tween> t);
    void _anonymous_method_1(System::SharedPtr<Bumper> self, float v);
    
    Bumper(Microsoft::Xna::Framework::Vector2 position, System::Nullable<Microsoft::Xna::Framework::Vector2> node);
    Bumper(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    
protected:

    virtual ~Bumper();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const float RespawnTime;
    static const float MoveCycleTime;
    static const float SineCycleFreq;
    System::SharedPtr<Monocle::Sprite> sprite;
    System::SharedPtr<Monocle::Sprite> spriteEvil;
    System::SharedPtr<VertexLight> light;
    System::SharedPtr<BloomPoint> bloom;
    System::Nullable<Microsoft::Xna::Framework::Vector2> node;
    bool goBack;
    Microsoft::Xna::Framework::Vector2 anchor;
    System::SharedPtr<Monocle::SineWave> sine;
    float respawnTimer;
    bool fireMode;
    System::SharedPtr<Monocle::Wiggler> hitWiggler;
    Microsoft::Xna::Framework::Vector2 hitDir;
    
    void OnChangeMode(Session::CoreModes coreMode);
    void UpdatePosition();
    void OnPlayer(System::SharedPtr<Player> player);
    
};

} // namespace Celeste


