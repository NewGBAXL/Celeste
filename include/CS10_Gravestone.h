#pragma once

#include <system/shared_ptr.h>

#include "CutsceneEntity.h"

namespace Celeste
{
class BadelineDummy;
class BirdNPC;
class Level;
class NPC10_Gravestone;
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

// Token: 0x02000162 RID: 354
class CS10_Gravestone : public CutsceneEntity
{
    typedef CS10_Gravestone ThisType;
    typedef CutsceneEntity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    CS10_Gravestone(System::SharedPtr<Player> player, System::SharedPtr<NPC10_Gravestone> gravestone, Microsoft::Xna::Framework::Vector2 boostTarget);
    
    void OnBegin(System::SharedPtr<Celeste::Level> level) override;
    void OnEnd(System::SharedPtr<Celeste::Level> level) override;
    
protected:

    virtual ~CS10_Gravestone();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Player> player;
    System::SharedPtr<NPC10_Gravestone> gravestone;
    System::SharedPtr<BadelineDummy> badeline;
    System::SharedPtr<BirdNPC> bird;
    Microsoft::Xna::Framework::Vector2 boostTarget;
    bool addedBooster;
    
    System::SharedPtr<System::Collections::IEnumerator> Cutscene();
    System::SharedPtr<System::Collections::IEnumerator> StepForward();
    System::SharedPtr<System::Collections::IEnumerator> BadelineAppears();
    System::SharedPtr<System::Collections::IEnumerator> SitDown();
    System::SharedPtr<System::Collections::IEnumerator> BirdStuff();
    System::SharedPtr<System::Collections::IEnumerator> BadelineRejoin();
    
};

} // namespace Celeste


