#pragma once

#include <system/string.h>

#include "CutsceneEntity.h"

namespace Celeste
{
class BadelineDummy;
class Level;
class NPC;
class Player;
} // namespace Celeste
namespace Monocle
{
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

// Token: 0x02000284 RID: 644
class CS03_OshiroRooftop : public CutsceneEntity
{
    typedef CS03_OshiroRooftop ThisType;
    typedef CutsceneEntity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static const System::String Flag;
    
    CS03_OshiroRooftop(System::SharedPtr<NPC> oshiro);
    
    void OnBegin(System::SharedPtr<Celeste::Level> level) override;
    void OnEnd(System::SharedPtr<Celeste::Level> level) override;
    void Update() override;
    
protected:

    virtual ~CS03_OshiroRooftop();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const float playerEndPosition;
    System::SharedPtr<Player> player;
    System::SharedPtr<NPC> oshiro;
    System::SharedPtr<BadelineDummy> evil;
    Microsoft::Xna::Framework::Vector2 bossSpawnPosition;
    float anxiety;
    float anxietyFlicker;
    System::SharedPtr<Monocle::Sprite> bossSprite;
    float bossSpriteOffset;
    bool oshiroRumble;
    
    System::SharedPtr<System::Collections::IEnumerator> Cutscene(System::SharedPtr<Celeste::Level> level);
    System::SharedPtr<System::Collections::IEnumerator> MaddyWalkAway();
    System::SharedPtr<System::Collections::IEnumerator> MaddyTurnAround();
    System::SharedPtr<System::Collections::IEnumerator> EnterOshiro();
    System::SharedPtr<System::Collections::IEnumerator> OshiroGetsAngry();
    System::SharedPtr<System::Collections::IEnumerator> OshiroTransform();
    System::SharedPtr<System::Collections::IEnumerator> AnxietyAndCameraOut();
    void SetChaseMusic();
    
};

} // namespace Celeste


