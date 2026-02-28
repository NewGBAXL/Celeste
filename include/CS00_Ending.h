#pragma once

#include <system/shared_ptr.h>

#include "Monocle/Entity.h"
#include "CutsceneEntity.h"

namespace Celeste
{
class BirdNPC;
class Bridge;
class Level;
class Player;
class PrologueEndingText;
} // namespace Celeste
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x0200027C RID: 636
class CS00_Ending : public CutsceneEntity
{
    typedef CS00_Ending ThisType;
    typedef CutsceneEntity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class EndingCutsceneDelay : public Monocle::Entity
    {
        typedef EndingCutsceneDelay ThisType;
        typedef Monocle::Entity BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        EndingCutsceneDelay();
        
    protected:
    
        virtual ~EndingCutsceneDelay();
        
    private:
    
        System::SharedPtr<System::Collections::IEnumerator> Routine();
        
    };
    
    
public:

    CS00_Ending(System::SharedPtr<Player> player, System::SharedPtr<BirdNPC> bird, System::SharedPtr<Bridge> bridge);
    
    void OnBegin(System::SharedPtr<Celeste::Level> level) override;
    void OnEnd(System::SharedPtr<Celeste::Level> level) override;
    
protected:

    virtual ~CS00_Ending();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Player> player;
    System::SharedPtr<BirdNPC> bird;
    System::SharedPtr<Bridge> bridge;
    bool keyOffed;
    System::SharedPtr<PrologueEndingText> endingText;
    
    System::SharedPtr<System::Collections::IEnumerator> Cutscene(System::SharedPtr<Celeste::Level> level);
    System::SharedPtr<System::Collections::IEnumerator> WaitFor(float time);
    
};

} // namespace Celeste


