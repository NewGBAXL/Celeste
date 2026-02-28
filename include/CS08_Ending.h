#pragma once

#include <system/string.h>

#include "Monocle/Component.h"
#include "CutsceneEntity.h"

namespace Celeste
{
class BadelineDummy;
class Level;
class NPC08_Granny;
class NPC08_Theo;
class Player;
} // namespace Celeste
namespace Monocle
{
class Coroutine;
class Entity;
class Image;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000168 RID: 360
class CS08_Ending : public CutsceneEntity
{
    typedef CS08_Ending ThisType;
    typedef CutsceneEntity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    class TimeDisplay : public Monocle::Component
    {
        typedef TimeDisplay ThisType;
        typedef Monocle::Component BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        Microsoft::Xna::Framework::Vector2 get_RenderPosition();
        
        Microsoft::Xna::Framework::Vector2 Position;
        System::String Time;
        
        TimeDisplay(System::String time);
        
        void Render() override;
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    CS08_Ending();
    
    void OnBegin(System::SharedPtr<Celeste::Level> level) override;
    void OnEnd(System::SharedPtr<Celeste::Level> level) override;
    void Update() override;
    void Render() override;
    
protected:

    virtual ~CS08_Ending();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Player> player;
    System::SharedPtr<NPC08_Granny> granny;
    System::SharedPtr<NPC08_Theo> theo;
    System::SharedPtr<BadelineDummy> badeline;
    System::SharedPtr<Monocle::Entity> oshiro;
    System::SharedPtr<Monocle::Image> vignette;
    System::SharedPtr<Monocle::Image> vignettebg;
    System::String endingDialog;
    float fade;
    bool showVersion;
    float versionAlpha;
    System::SharedPtr<Monocle::Coroutine> cutscene;
    System::String version;
    
    System::SharedPtr<System::Collections::IEnumerator> Cutscene(System::SharedPtr<Celeste::Level> level);
    System::SharedPtr<System::Collections::IEnumerator> EndingRoutine();
    System::SharedPtr<System::Collections::IEnumerator> MaddyTurns();
    System::SharedPtr<System::Collections::IEnumerator> BadelineEmerges();
    System::SharedPtr<System::Collections::IEnumerator> OshiroEnters();
    System::SharedPtr<System::Collections::IEnumerator> OshiroSettles();
    
};

} // namespace Celeste


