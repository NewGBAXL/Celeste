#pragma once

#include <system/array.h>
#include <cstdint>

#include "Monocle/Entity.h"

namespace Celeste
{
class EntityData;
class Player;
class SoundSource;
} // namespace Celeste
namespace Monocle
{
class Entity;
class ParticleType;
class Scene;
class Sprite;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class List;
} // namespace Generic
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x020001A8 RID: 424
class FlingBird : public Monocle::Entity
{
    typedef FlingBird ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    enum class States
    {
        Wait,
        Fling,
        Move,
        WaitForLightningClear,
        Leaving
    };
    
    
public:

    static System::SharedPtr<Monocle::ParticleType> P_Feather;
    static const float SkipDist;
    static Microsoft::Xna::Framework::Vector2 FlingSpeed;
    System::SharedPtr<System::Collections::Generic::List<System::ArrayPtr<Microsoft::Xna::Framework::Vector2>>> NodeSegments;
    System::SharedPtr<System::Collections::Generic::List<bool>> SegmentsWaiting;
    bool LightningRemoved;
    
    void _anonymous_method_0(System::SharedPtr<FlingBird> self, System::String spr);
    void _anonymous_method_1(System::SharedPtr<FlingBird> self, float t);
    
    FlingBird(System::ArrayPtr<Microsoft::Xna::Framework::Vector2> nodes, bool skippable);
    FlingBird(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 levelOffset);
    
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void Render() override;
    
protected:

    virtual ~FlingBird();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    Microsoft::Xna::Framework::Vector2 spriteOffset;
    System::SharedPtr<Monocle::Sprite> sprite;
    FlingBird::States state;
    Microsoft::Xna::Framework::Vector2 flingSpeed;
    Microsoft::Xna::Framework::Vector2 flingTargetSpeed;
    float flingAccel;
    Microsoft::Xna::Framework::Color trailColor;
    System::SharedPtr<EntityData> entityData;
    System::SharedPtr<SoundSource> moveSfx;
    int32_t segmentIndex;
    
    void Skip();
    void OnPlayer(System::SharedPtr<Player> player);
    System::SharedPtr<System::Collections::IEnumerator> DoFlingRoutine(System::SharedPtr<Player> player);
    System::SharedPtr<System::Collections::IEnumerator> MoveRoutine();
    System::SharedPtr<System::Collections::IEnumerator> LeaveRoutine();
    System::SharedPtr<System::Collections::IEnumerator> MoveOnCurve(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 anchor, Microsoft::Xna::Framework::Vector2 to);
    void DrawLine(Microsoft::Xna::Framework::Vector2 a, Microsoft::Xna::Framework::Vector2 anchor, Microsoft::Xna::Framework::Vector2 b);
    
};

} // namespace Celeste


