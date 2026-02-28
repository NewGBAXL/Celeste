#pragma once

#include <system/object.h>
#include <cstdint>

#include "Monocle/Tween.h"
#include "Monocle/Ease.h"
#include "CutsceneEntity.h"

namespace Celeste
{
class BadelineDummy;
class BreathingRumbler;
class Gondola;
class Level;
class NPC;
class Parallax;
class Player;
class ReflectionTentacles;
class SoundSource;
class WindSnowFG;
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
class Tween;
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

// Token: 0x02000264 RID: 612
class CS04_Gondola : public CutsceneEntity
{
    typedef CS04_Gondola ThisType;
    typedef CutsceneEntity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    enum class GondolaStates
    {
        Stopped,
        MovingToCenter,
        InCenter,
        Shaking,
        MovingToEnd
    };
    
    
public:

    CS04_Gondola(System::SharedPtr<NPC> theo, System::SharedPtr<Gondola> gondola, System::SharedPtr<Player> player);
    
    void OnBegin(System::SharedPtr<Celeste::Level> level) override;
    void OnEnd(System::SharedPtr<Celeste::Level> level) override;
    static void _anonymous_method_0(System::SharedPtr<Monocle::Tween> t);
    void Update() override;
    
protected:

    virtual ~CS04_Gondola();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<NPC> theo;
    System::SharedPtr<Gondola> gondola;
    System::SharedPtr<Player> player;
    System::SharedPtr<BadelineDummy> evil;
    System::SharedPtr<Parallax> loopingCloud;
    System::SharedPtr<Parallax> bottomCloud;
    System::SharedPtr<WindSnowFG> windSnowFg;
    float LoopCloudsAt;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<ReflectionTentacles>>> tentacles;
    System::SharedPtr<SoundSource> moveLoopSfx;
    System::SharedPtr<SoundSource> haltLoopSfx;
    float gondolaPercent;
    bool AutoSnapCharacters;
    float theoXOffset;
    float playerXOffset;
    float gondolaSpeed;
    float shakeTimer;
    static const float gondolaMaxSpeed;
    float anxiety;
    float anxietyStutter;
    float anxietyRumble;
    System::SharedPtr<BreathingRumbler> rumbler;
    CS04_Gondola::GondolaStates gondolaState;
    
    System::SharedPtr<System::Collections::IEnumerator> Cutscene();
    System::SharedPtr<System::Collections::IEnumerator> EnterTheo();
    System::SharedPtr<System::Collections::IEnumerator> CheckOnTheo();
    System::SharedPtr<System::Collections::IEnumerator> GetUpTheo();
    System::SharedPtr<System::Collections::IEnumerator> LookAtLever();
    System::SharedPtr<System::Collections::IEnumerator> PullLever();
    System::SharedPtr<System::Collections::IEnumerator> WaitABit();
    System::SharedPtr<System::Collections::IEnumerator> WaitForCenter();
    System::SharedPtr<System::Collections::IEnumerator> SelfieThenStallsOut();
    System::SharedPtr<System::Collections::IEnumerator> MovePlayerLeft();
    System::SharedPtr<System::Collections::IEnumerator> SnapLeverOff();
    System::SharedPtr<System::Collections::IEnumerator> DarknessAppears();
    System::SharedPtr<System::Collections::IEnumerator> DarknessConsumes();
    System::SharedPtr<System::Collections::IEnumerator> CantBreath();
    System::SharedPtr<System::Collections::IEnumerator> StartBreathing();
    System::SharedPtr<System::Collections::IEnumerator> Ascend();
    System::SharedPtr<System::Collections::IEnumerator> TheoTakesOutPhone();
    System::SharedPtr<System::Collections::IEnumerator> FaceTheo();
    System::SharedPtr<System::Collections::IEnumerator> ShowPhoto();
    void MoveGondolaTowards(float percent);
    System::SharedPtr<System::Collections::IEnumerator> PanCamera(Microsoft::Xna::Framework::Vector2 to, float duration, Monocle::Ease::Easer ease = nullptr);
    System::SharedPtr<System::Collections::IEnumerator> MovePlayerOnGondola(float x);
    System::SharedPtr<System::Collections::IEnumerator> MoveTheoOnGondola(float x, bool changeFacing = true);
    void BurstTentacles(int32_t layer, float dist, float from = 200.f);
    
};

} // namespace Celeste


