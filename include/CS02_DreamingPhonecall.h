#pragma once

#include <system/shared_ptr.h>

#include "CutsceneEntity.h"

namespace Celeste
{
class BadelineDummy;
class Level;
class Payphone;
class Player;
class SoundSource;
} // namespace Celeste
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000281 RID: 641
class CS02_DreamingPhonecall : public CutsceneEntity
{
    typedef CS02_DreamingPhonecall ThisType;
    typedef CutsceneEntity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    CS02_DreamingPhonecall(System::SharedPtr<Player> player);
    
    void OnBegin(System::SharedPtr<Celeste::Level> level) override;
    void _anonymous_method_0(System::SharedPtr<CS02_DreamingPhonecall> self);
    void OnEnd(System::SharedPtr<Celeste::Level> level) override;
    
protected:

    virtual ~CS02_DreamingPhonecall();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<BadelineDummy> evil;
    System::SharedPtr<Player> player;
    System::SharedPtr<Payphone> payphone;
    System::SharedPtr<SoundSource> ringtone;
    
    System::SharedPtr<System::Collections::IEnumerator> Cutscene(System::SharedPtr<Celeste::Level> level);
    System::SharedPtr<System::Collections::IEnumerator> ShowShadowMadeline();
    System::SharedPtr<System::Collections::IEnumerator> WireFalls();
    
};

} // namespace Celeste


