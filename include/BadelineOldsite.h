#pragma once

#include <system/string.h>
#include <cstdint>

#include "Monocle/Tween.h"
#include "Monocle/Entity.h"

namespace Celeste
{
class EntityData;
class Level;
class LightOcclude;
class Player;
class PlayerHair;
class PlayerSprite;
class SoundSource;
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
class ParticleType;
class Scene;
class Tween;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename, typename> class Dictionary;
template <typename> class List;
} // namespace Generic
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x0200028C RID: 652
class BadelineOldsite : public Monocle::Entity
{
    typedef BadelineOldsite ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static System::SharedPtr<Monocle::ParticleType> P_Vanish;
    static Microsoft::Xna::Framework::Color HairColor;
    System::SharedPtr<PlayerSprite> Sprite;
    System::SharedPtr<PlayerHair> Hair;
    bool Hovering;
    
    BadelineOldsite(Microsoft::Xna::Framework::Vector2 position, int32_t index);
    BadelineOldsite(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset, int32_t index);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    System::SharedPtr<System::Collections::IEnumerator> StartChasingRoutine(System::SharedPtr<Level> level);
    void Update() override;
    void _anonymous_method_0(System::SharedPtr<BadelineOldsite> self, System::SharedPtr<Monocle::Tween> t);
    
protected:

    virtual ~BadelineOldsite();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<LightOcclude> occlude;
    bool ignorePlayerAnim;
    int32_t index;
    System::SharedPtr<Player> player;
    bool following;
    float followBehindTime;
    float followBehindIndexDelay;
    float hoveringTimer;
    System::SharedPtr<System::Collections::Generic::Dictionary<System::String, System::SharedPtr<SoundSource>>> loopingSounds;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<SoundSource>>> inactiveLoopingSounds;
    
    System::SharedPtr<System::Collections::IEnumerator> TweenToPlayer(Microsoft::Xna::Framework::Vector2 to);
    System::SharedPtr<System::Collections::IEnumerator> StopChasing();
    void Trail();
    void OnPlayer(System::SharedPtr<Player> player);
    void Die();
    void PopIntoExistance(float duration);
    bool OnGround(int32_t dist = 1);
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
};

} // namespace Celeste


