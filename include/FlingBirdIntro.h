#pragma once

#include <system/array.h>

#include "Monocle/Entity.h"

namespace Celeste
{
class EntityData;
class InvisibleBarrier;
class Player;
class SoundEmitter;
} // namespace Celeste
namespace Monocle
{
class Coroutine;
class Entity;
class Scene;
class Sprite;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000182 RID: 386
class FlingBirdIntro : public Monocle::Entity
{
    typedef FlingBirdIntro ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    Microsoft::Xna::Framework::Vector2 BirdEndPosition;
    System::SharedPtr<Monocle::Sprite> Sprite;
    System::SharedPtr<SoundEmitter> CrashSfxEmitter;
    
    void _anonymous_method_0(System::SharedPtr<FlingBirdIntro> self, System::String anim);
    
    FlingBirdIntro(Microsoft::Xna::Framework::Vector2 position, System::ArrayPtr<Microsoft::Xna::Framework::Vector2> nodes, bool crashes);
    FlingBirdIntro(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 levelOffset);
    
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    void Removed(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    System::SharedPtr<System::Collections::IEnumerator> DoGrabbingRoutine(System::SharedPtr<Player> player);
    
protected:

    virtual ~FlingBirdIntro();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::ArrayPtr<Microsoft::Xna::Framework::Vector2> nodes;
    bool startedRoutine;
    Microsoft::Xna::Framework::Vector2 start;
    System::SharedPtr<InvisibleBarrier> fakeRightWall;
    bool crashes;
    System::SharedPtr<Monocle::Coroutine> flyToRoutine;
    bool emitParticles;
    bool inCutscene;
    
    System::SharedPtr<System::Collections::IEnumerator> FlyTo(Microsoft::Xna::Framework::Vector2 to);
    void OnPlayer(System::SharedPtr<Player> player);
    
};

} // namespace Celeste


