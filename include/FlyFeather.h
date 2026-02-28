#pragma once

#include <system/shared_ptr.h>

#include "Monocle/Entity.h"

namespace Celeste
{
class BloomPoint;
class EntityData;
class Level;
class Player;
class VertexLight;
} // namespace Celeste
namespace Monocle
{
class Entity;
class Image;
class ParticleType;
class Scene;
class SineWave;
class Sprite;
class Wiggler;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x020001AA RID: 426
class FlyFeather : public Monocle::Entity
{
    typedef FlyFeather ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static System::SharedPtr<Monocle::ParticleType> P_Collect;
    static System::SharedPtr<Monocle::ParticleType> P_Boost;
    static System::SharedPtr<Monocle::ParticleType> P_Flying;
    static System::SharedPtr<Monocle::ParticleType> P_Respawn;
    
    void _anonymous_method_0(System::SharedPtr<FlyFeather> self, float v);
    
    FlyFeather(Microsoft::Xna::Framework::Vector2 position, bool shielded, bool singleUse);
    FlyFeather(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void Render() override;
    
protected:

    virtual ~FlyFeather();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const float RespawnTime;
    System::SharedPtr<Monocle::Sprite> sprite;
    System::SharedPtr<Monocle::Image> outline;
    System::SharedPtr<Monocle::Wiggler> wiggler;
    System::SharedPtr<BloomPoint> bloom;
    System::SharedPtr<VertexLight> light;
    System::SharedPtr<Level> level;
    System::SharedPtr<Monocle::SineWave> sine;
    bool shielded;
    bool singleUse;
    System::SharedPtr<Monocle::Wiggler> shieldRadiusWiggle;
    System::SharedPtr<Monocle::Wiggler> moveWiggle;
    Microsoft::Xna::Framework::Vector2 moveWiggleDir;
    float respawnTimer;
    
    void Respawn();
    void UpdateY();
    void OnPlayer(System::SharedPtr<Player> player);
    System::SharedPtr<System::Collections::IEnumerator> CollectRoutine(System::SharedPtr<Player> player, Microsoft::Xna::Framework::Vector2 playerSpeed);
    
};

} // namespace Celeste


