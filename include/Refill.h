#pragma once

#include "Monocle/Entity.h"

namespace Celeste
{
class BloomPoint;
class EntityData;
class Level;
class Player;
class VertexLight;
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

// Token: 0x02000350 RID: 848
class Refill : public Monocle::Entity
{
    typedef Refill ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static System::SharedPtr<Monocle::ParticleType> P_Shatter;
    static System::SharedPtr<Monocle::ParticleType> P_Regen;
    static System::SharedPtr<Monocle::ParticleType> P_Glow;
    static System::SharedPtr<Monocle::ParticleType> P_ShatterTwo;
    static System::SharedPtr<Monocle::ParticleType> P_RegenTwo;
    static System::SharedPtr<Monocle::ParticleType> P_GlowTwo;
    
    void _anonymous_method_0(System::SharedPtr<Refill> self, System::String anim);
    void _anonymous_method_1(System::SharedPtr<Refill> self, float v);
    
    Refill(Microsoft::Xna::Framework::Vector2 position, bool twoDashes, bool oneUse);
    Refill(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void Render() override;
    
protected:

    virtual ~Refill();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Monocle::Sprite> sprite;
    System::SharedPtr<Monocle::Sprite> flash;
    System::SharedPtr<Monocle::Image> outline;
    System::SharedPtr<Monocle::Wiggler> wiggler;
    System::SharedPtr<BloomPoint> bloom;
    System::SharedPtr<VertexLight> light;
    System::SharedPtr<Level> level;
    System::SharedPtr<Monocle::SineWave> sine;
    bool twoDashes;
    bool oneUse;
    System::SharedPtr<Monocle::ParticleType> p_shatter;
    System::SharedPtr<Monocle::ParticleType> p_regen;
    System::SharedPtr<Monocle::ParticleType> p_glow;
    float respawnTimer;
    
    void Respawn();
    void UpdateY();
    void OnPlayer(System::SharedPtr<Player> player);
    System::SharedPtr<System::Collections::IEnumerator> RefillRoutine(System::SharedPtr<Player> player);
    
};

} // namespace Celeste


