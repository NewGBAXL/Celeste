#pragma once

#include <system/shared_ptr.h>

#include "Monocle/Entity.h"
#include "CutsceneEntity.h"

namespace Celeste
{
class Level;
class Player;
class SoundSource;
class TempleMirrorPortal;
} // namespace Celeste
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000191 RID: 401
class CS04_MirrorPortal : public CutsceneEntity
{
    typedef CS04_MirrorPortal ThisType;
    typedef CutsceneEntity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class Fader : public Monocle::Entity
    {
        typedef Fader ThisType;
        typedef Monocle::Entity BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        float Target;
        bool Ended;
        
        Fader();
        
        void Update() override;
        void Render() override;
        
    protected:
    
        virtual ~Fader();
        
    private:
    
        float fade;
        
    };
    
    
public:

    CS04_MirrorPortal(System::SharedPtr<Player> player, System::SharedPtr<TempleMirrorPortal> portal);
    
    void OnBegin(System::SharedPtr<Celeste::Level> level) override;
    void OnEnd(System::SharedPtr<Celeste::Level> level) override;
    
protected:

    virtual ~CS04_MirrorPortal();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Player> player;
    System::SharedPtr<TempleMirrorPortal> portal;
    System::SharedPtr<CS04_MirrorPortal::Fader> fader;
    System::SharedPtr<SoundSource> sfx;
    
    System::SharedPtr<System::Collections::IEnumerator> Cutscene(System::SharedPtr<Celeste::Level> level);
    System::SharedPtr<System::Collections::IEnumerator> CenterCamera();
    System::SharedPtr<System::Collections::IEnumerator> MusicFadeOutBSide();
    
};

} // namespace Celeste


