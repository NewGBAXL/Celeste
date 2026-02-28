#pragma once

#include <system/array.h>
#include <cstdint>

#include "Monocle/Entity.h"

namespace Celeste
{
class BloomPoint;
class EntityData;
class Player;
class SoundSource;
class VertexLight;
} // namespace Celeste
namespace FMOD
{
namespace Studio
{
class EventInstance;
} // namespace Studio
} // namespace FMOD
namespace Monocle
{
class Entity;
class Image;
class ParticleType;
class Scene;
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

// Token: 0x0200018A RID: 394
class BadelineBoost : public Monocle::Entity
{
    typedef BadelineBoost ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static System::SharedPtr<Monocle::ParticleType> P_Ambience;
    static System::SharedPtr<Monocle::ParticleType> P_Move;
    System::SharedPtr<FMOD::Studio::EventInstance> Ch9FinalBoostSfx;
    
    void _anonymous_method_0(System::SharedPtr<BadelineBoost> self, float f);
    
    BadelineBoost(System::ArrayPtr<Microsoft::Xna::Framework::Vector2> nodes, bool lockCamera, bool canSkip = false, bool finalCh9Boost = false, bool finalCh9GoldenBoost = false, bool finalCh9Dialog = false);
    BadelineBoost(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    void Wiggle();
    void Update() override;
    
protected:

    virtual ~BadelineBoost();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const float MoveSpeed;
    System::SharedPtr<Monocle::Sprite> sprite;
    System::SharedPtr<Monocle::Image> stretch;
    System::SharedPtr<Monocle::Wiggler> wiggler;
    System::SharedPtr<VertexLight> light;
    System::SharedPtr<BloomPoint> bloom;
    bool canSkip;
    bool finalCh9Boost;
    bool finalCh9GoldenBoost;
    bool finalCh9Dialog;
    System::ArrayPtr<Microsoft::Xna::Framework::Vector2> nodes;
    int32_t nodeIndex;
    bool travelling;
    System::SharedPtr<Player> holding;
    System::SharedPtr<SoundSource> relocateSfx;
    
    void OnPlayer(System::SharedPtr<Player> player);
    System::SharedPtr<System::Collections::IEnumerator> BoostRoutine(System::SharedPtr<Player> player);
    void Skip();
    void Finish();
    
};

} // namespace Celeste


