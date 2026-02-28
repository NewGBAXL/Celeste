#pragma once

#include <system/string.h>

#include "CutsceneEntity.h"

namespace Celeste
{
class BadelineDummy;
class BirdNPC;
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

// Token: 0x0200016C RID: 364
class CS10_MoonIntro : public CutsceneEntity
{
    typedef CS10_MoonIntro ThisType;
    typedef CutsceneEntity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static const System::String Flag;
    
    CS10_MoonIntro(System::SharedPtr<Player> player);
    
    void OnBegin(System::SharedPtr<Celeste::Level> level) override;
    void OnEnd(System::SharedPtr<Celeste::Level> level) override;
    void Render() override;
    
protected:

    virtual ~CS10_MoonIntro();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Player> player;
    System::SharedPtr<BadelineDummy> badeline;
    System::SharedPtr<BirdNPC> bird;
    float fade;
    float targetX;
    
    System::SharedPtr<System::Collections::IEnumerator> Cutscene(System::SharedPtr<Celeste::Level> level);
    System::SharedPtr<System::Collections::IEnumerator> BadelineTurns();
    System::SharedPtr<System::Collections::IEnumerator> BadelineAppears();
    System::SharedPtr<System::Collections::IEnumerator> BadelineVanishes();
    System::SharedPtr<System::Collections::IEnumerator> FadeIn(float duration);
    
};

} // namespace Celeste


