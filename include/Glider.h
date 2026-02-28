#pragma once

#include <system/shared_ptr.h>

#include "CollisionData.h"
#include "Collision.h"
#include "Actor.h"

namespace Celeste
{
class BirdTutorialGui;
class EntityData;
class Holdable;
class Level;
class SoundSource;
class Spring;
} // namespace Celeste
namespace Microsoft
{
namespace Xna
{
namespace Framework
{
class Color;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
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

// Token: 0x020001AC RID: 428
class Glider : public Actor
{
    typedef Glider ThisType;
    typedef Actor BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static System::SharedPtr<Monocle::ParticleType> P_Glide;
    static System::SharedPtr<Monocle::ParticleType> P_GlideUp;
    static System::SharedPtr<Monocle::ParticleType> P_Platform;
    static System::SharedPtr<Monocle::ParticleType> P_Glow;
    static System::SharedPtr<Monocle::ParticleType> P_Expand;
    Microsoft::Xna::Framework::Vector2 Speed;
    System::SharedPtr<Holdable> Hold;
    
    Glider(Microsoft::Xna::Framework::Vector2 position, bool bubble, bool tutorial);
    Glider(System::SharedPtr<EntityData> e, Microsoft::Xna::Framework::Vector2 offset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void Render() override;
    bool HitSpring(System::SharedPtr<Spring> spring);
    
protected:

    void OnSquish(CollisionData data) override;
    
    virtual ~Glider();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const float HighFrictionTime;
    System::SharedPtr<Level> level;
    Collision onCollideH;
    Collision onCollideV;
    Microsoft::Xna::Framework::Vector2 prevLiftSpeed;
    Microsoft::Xna::Framework::Vector2 startPos;
    float noGravityTimer;
    float highFrictionTimer;
    bool bubble;
    bool tutorial;
    bool destroyed;
    System::SharedPtr<Monocle::Sprite> sprite;
    System::SharedPtr<Monocle::Wiggler> wiggler;
    System::SharedPtr<Monocle::SineWave> platformSine;
    System::SharedPtr<SoundSource> fallingSfx;
    System::SharedPtr<BirdTutorialGui> tutorialGui;
    
    void PlayOpen();
    void WindMode(Microsoft::Xna::Framework::Vector2 wind);
    Microsoft::Xna::Framework::Vector2 PlatformAdd(int32_t num);
    Microsoft::Xna::Framework::Color PlatformColor(int32_t num);
    void OnCollideH(CollisionData data);
    void OnCollideV(CollisionData data);
    void OnPickup();
    void OnRelease(Microsoft::Xna::Framework::Vector2 force);
    System::SharedPtr<System::Collections::IEnumerator> DestroyAnimationRoutine();
    
};

} // namespace Celeste


