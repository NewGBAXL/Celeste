#pragma once

#include <system/string.h>

#include "CutsceneEntity.h"

namespace Celeste
{
class BadelineOldsite;
class Level;
class Player;
} // namespace Celeste
namespace Monocle
{
class SineWave;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x0200027F RID: 639
class CS02_BadelineIntro : public CutsceneEntity
{
    typedef CS02_BadelineIntro ThisType;
    typedef CutsceneEntity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static const System::String Flag;
    
    CS02_BadelineIntro(System::SharedPtr<BadelineOldsite> badeline);
    
    void OnBegin(System::SharedPtr<Celeste::Level> level) override;
    void Update() override;
    void OnEnd(System::SharedPtr<Celeste::Level> level) override;
    
protected:

    virtual ~CS02_BadelineIntro();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Player> player;
    System::SharedPtr<BadelineOldsite> badeline;
    Microsoft::Xna::Framework::Vector2 badelineEndPosition;
    float anxietyFade;
    float anxietyFadeTarget;
    System::SharedPtr<Monocle::SineWave> anxietySine;
    float anxietyJitter;
    
    System::SharedPtr<System::Collections::IEnumerator> Cutscene(System::SharedPtr<Celeste::Level> level);
    System::SharedPtr<System::Collections::IEnumerator> TurnAround();
    System::SharedPtr<System::Collections::IEnumerator> RevealBadeline();
    System::SharedPtr<System::Collections::IEnumerator> StartLaughing();
    System::SharedPtr<System::Collections::IEnumerator> StopLaughing();
    
};

} // namespace Celeste


