#pragma once

#include <system/string.h>
#include <cstdint>

#include "CutsceneEntity.h"

namespace Celeste
{
class BadelineDummy;
class Bonfire;
class BreathingMinigame;
class BreathingRumbler;
class Level;
class NPC;
class Plateau;
class Player;
class ReflectionTentacles;
class SoundSource;
} // namespace Celeste
namespace Monocle
{
class Scene;
class SineWave;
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

// Token: 0x02000172 RID: 370
class CS06_StarJumpEnd : public CutsceneEntity
{
    typedef CS06_StarJumpEnd ThisType;
    typedef CutsceneEntity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static const System::String Flag;
    
    CS06_StarJumpEnd(System::SharedPtr<NPC> theo, System::SharedPtr<Player> player, Microsoft::Xna::Framework::Vector2 playerStart, Microsoft::Xna::Framework::Vector2 cameraStart);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void OnBegin(System::SharedPtr<Celeste::Level> level) override;
    void OnEnd(System::SharedPtr<Celeste::Level> level) override;
    
protected:

    virtual ~CS06_StarJumpEnd();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool waiting;
    bool shaking;
    System::SharedPtr<NPC> theo;
    System::SharedPtr<Player> player;
    System::SharedPtr<Bonfire> bonfire;
    System::SharedPtr<BadelineDummy> badeline;
    System::SharedPtr<Plateau> plateau;
    System::SharedPtr<BreathingMinigame> breathing;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<ReflectionTentacles>>> tentacles;
    Microsoft::Xna::Framework::Vector2 playerStart;
    Microsoft::Xna::Framework::Vector2 cameraStart;
    float anxietyFade;
    System::SharedPtr<Monocle::SineWave> anxietySine;
    float anxietyJitter;
    bool hidingNorthingLights;
    bool charactersSpinning;
    float maddySine;
    float maddySineTarget;
    float maddySineAnchorY;
    System::SharedPtr<SoundSource> shakingLoopSfx;
    bool baddyCircling;
    System::SharedPtr<BreathingRumbler> rumbler;
    int32_t tentacleIndex;
    
    System::SharedPtr<System::Collections::IEnumerator> Cutscene(System::SharedPtr<Celeste::Level> level);
    void SetMusicLayer(int32_t index);
    System::SharedPtr<System::Collections::IEnumerator> TentaclesAppear();
    System::SharedPtr<System::Collections::IEnumerator> TentaclesGrab();
    System::SharedPtr<System::Collections::IEnumerator> StartCirclingPlayer();
    System::SharedPtr<System::Collections::IEnumerator> EndCirclingPlayer();
    System::SharedPtr<System::Collections::IEnumerator> BadelineCirclePlayer();
    System::SharedPtr<System::Collections::IEnumerator> FeatherMinigame();
    System::SharedPtr<System::Collections::IEnumerator> EndFeatherMinigame();
    System::SharedPtr<System::Collections::IEnumerator> BadelineFlyDown();
    System::SharedPtr<System::Collections::IEnumerator> NothernLightsDown();
    System::SharedPtr<System::Collections::IEnumerator> SpinCharacters();
    void SetBloom(float add);
    
};

} // namespace Celeste


