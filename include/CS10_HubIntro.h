#pragma once

#include <system/string.h>

#include "Monocle/Entity.h"
#include "CutsceneEntity.h"

namespace Celeste
{
class Booster;
class Level;
class LockBlock;
class Player;
} // namespace Celeste
namespace FMOD
{
namespace Studio
{
class EventInstance;
} // namespace Studio
} // namespace FMOD
namespace Monocle
{
class Scene;
class Sprite;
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

// Token: 0x0200016A RID: 362
class CS10_HubIntro : public CutsceneEntity
{
    typedef CS10_HubIntro ThisType;
    typedef CutsceneEntity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class Bird : public Monocle::Entity
    {
        typedef Bird ThisType;
        typedef Monocle::Entity BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        System::SharedPtr<FMOD::Studio::EventInstance> sfx;
        
        void _anonymous_method_0(System::SharedPtr<CS10_HubIntro::Bird> self, System::String spr);
        
        Bird(Microsoft::Xna::Framework::Vector2 position);
        
        System::SharedPtr<System::Collections::IEnumerator> IdleRoutine();
        System::SharedPtr<System::Collections::IEnumerator> FlyAwayRoutine();
        
    protected:
    
        virtual ~Bird();
        
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    private:
    
        System::SharedPtr<Monocle::Sprite> sprite;
        
    };
    
    
public:

    static const System::String Flag;
    static const float BirdOffset;
    
    CS10_HubIntro(System::SharedPtr<Monocle::Scene> scene, System::SharedPtr<Player> player);
    
    void OnBegin(System::SharedPtr<Celeste::Level> level) override;
    void OnEnd(System::SharedPtr<Celeste::Level> level) override;
    
protected:

    virtual ~CS10_HubIntro();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Player> player;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<LockBlock>>> locks;
    System::SharedPtr<Booster> booster;
    System::SharedPtr<CS10_HubIntro::Bird> bird;
    Microsoft::Xna::Framework::Vector2 spawn;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<FMOD::Studio::EventInstance>>> sfxs;
    
    System::SharedPtr<System::Collections::IEnumerator> Cutscene(System::SharedPtr<Celeste::Level> level);
    
};

} // namespace Celeste


