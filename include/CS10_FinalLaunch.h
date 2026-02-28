#pragma once

#include <system/shared_ptr.h>

#include "CutsceneEntity.h"
#include "AscendManager.h"

namespace Celeste
{
class BadelineBoost;
class BirdNPC;
class Level;
class Player;
} // namespace Celeste
namespace Monocle
{
class Coroutine;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000146 RID: 326
class CS10_FinalLaunch : public CutsceneEntity
{
    typedef CS10_FinalLaunch ThisType;
    typedef CutsceneEntity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    CS10_FinalLaunch(System::SharedPtr<Player> player, System::SharedPtr<BadelineBoost> boost, bool sayDialog = true);
    
    void OnBegin(System::SharedPtr<Celeste::Level> level) override;
    void OnEnd(System::SharedPtr<Celeste::Level> level) override;
    void Update() override;
    void Render() override;
    
protected:

    virtual ~CS10_FinalLaunch();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Player> player;
    System::SharedPtr<BadelineBoost> boost;
    System::SharedPtr<BirdNPC> bird;
    float fadeToWhite;
    Microsoft::Xna::Framework::Vector2 birdScreenPosition;
    System::SharedPtr<AscendManager::Streaks> streaks;
    Microsoft::Xna::Framework::Vector2 cameraWaveOffset;
    Microsoft::Xna::Framework::Vector2 cameraOffset;
    float timer;
    System::SharedPtr<Monocle::Coroutine> wave;
    bool hasGolden;
    bool sayDialog;
    
    System::SharedPtr<System::Collections::IEnumerator> Cutscene();
    System::SharedPtr<System::Collections::IEnumerator> WaveCamera();
    System::SharedPtr<System::Collections::IEnumerator> BirdRoutine(float delay);
    
};

} // namespace Celeste


