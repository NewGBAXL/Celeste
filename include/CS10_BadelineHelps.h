#pragma once

#include <system/string.h>

#include "CutsceneEntity.h"

namespace Celeste
{
class BadelineDummy;
class Level;
class Player;
} // namespace Celeste
namespace FMOD
{
namespace Studio
{
class EventInstance;
} // namespace Studio
} // namespace FMOD
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x0200016B RID: 363
class CS10_BadelineHelps : public CutsceneEntity
{
    typedef CS10_BadelineHelps ThisType;
    typedef CutsceneEntity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static const System::String Flag;
    
    CS10_BadelineHelps(System::SharedPtr<Player> player);
    
    void OnBegin(System::SharedPtr<Celeste::Level> level) override;
    void OnEnd(System::SharedPtr<Celeste::Level> level) override;
    
protected:

    virtual ~CS10_BadelineHelps();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Player> player;
    System::SharedPtr<BadelineDummy> badeline;
    System::SharedPtr<FMOD::Studio::EventInstance> entrySfx;
    
    System::SharedPtr<System::Collections::IEnumerator> Cutscene(System::SharedPtr<Celeste::Level> level);
    System::SharedPtr<System::Collections::IEnumerator> BadelineAppears();
    System::SharedPtr<System::Collections::IEnumerator> MadelineFacesAway();
    System::SharedPtr<System::Collections::IEnumerator> MadelineFacesBadeline();
    System::SharedPtr<System::Collections::IEnumerator> MadelineStepsForwards();
    System::SharedPtr<System::Collections::IEnumerator> BadelineVanishes();
    void StartMusic();
    
};

} // namespace Celeste


