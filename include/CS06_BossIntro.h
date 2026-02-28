#pragma once

#include <system/string.h>

#include "CutsceneEntity.h"

namespace Celeste
{
class BadelineAutoAnimator;
class FinalBoss;
class Level;
class Player;
} // namespace Celeste
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000194 RID: 404
class CS06_BossIntro : public CutsceneEntity
{
    typedef CS06_BossIntro ThisType;
    typedef CutsceneEntity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static const System::String Flag;
    
    CS06_BossIntro(float playerTargetX, System::SharedPtr<Player> player, System::SharedPtr<FinalBoss> boss);
    
    void OnBegin(System::SharedPtr<Celeste::Level> level) override;
    void OnEnd(System::SharedPtr<Celeste::Level> level) override;
    
protected:

    virtual ~CS06_BossIntro();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Player> player;
    System::SharedPtr<FinalBoss> boss;
    Microsoft::Xna::Framework::Vector2 bossEndPosition;
    System::SharedPtr<BadelineAutoAnimator> animator;
    float playerTargetX;
    
    System::SharedPtr<System::Collections::IEnumerator> Cutscene(System::SharedPtr<Celeste::Level> level);
    System::SharedPtr<System::Collections::IEnumerator> BadelineFloat();
    System::SharedPtr<System::Collections::IEnumerator> PlayerStepForward();
    
};

} // namespace Celeste


