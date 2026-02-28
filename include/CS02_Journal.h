#pragma once

#include <system/string.h>

#include "Monocle/Entity.h"
#include "FancyText.h"
#include "CutsceneEntity.h"

namespace Celeste
{
class FancyText;
class Level;
class Player;
} // namespace Celeste
namespace Monocle
{
class MTexture;
class Scene;
class VirtualRenderTarget;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x0200016F RID: 367
class CS02_Journal : public CutsceneEntity
{
    typedef CS02_Journal ThisType;
    typedef CutsceneEntity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class PoemPage : public Monocle::Entity
    {
        typedef PoemPage ThisType;
        typedef Monocle::Entity BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        PoemPage();
        
        System::SharedPtr<System::Collections::IEnumerator> EaseIn();
        System::SharedPtr<System::Collections::IEnumerator> EaseOut();
        void BeforeRender();
        void Removed(System::SharedPtr<Monocle::Scene> scene) override;
        void SceneEnd(System::SharedPtr<Monocle::Scene> scene) override;
        void Update() override;
        void Render() override;
        
    protected:
    
        virtual ~PoemPage();
        
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    private:
    
        static const float TextScale;
        System::SharedPtr<Monocle::MTexture> paper;
        System::SharedPtr<Monocle::VirtualRenderTarget> target;
        System::SharedPtr<FancyText::Text> text;
        float alpha;
        float scale;
        float rotation;
        float timer;
        bool easingOut;
        
    };
    
    
public:

    CS02_Journal(System::SharedPtr<Player> player);
    
    void OnBegin(System::SharedPtr<Celeste::Level> level) override;
    void OnEnd(System::SharedPtr<Celeste::Level> level) override;
    
protected:

    virtual ~CS02_Journal();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const System::String ReadOnceFlag;
    System::SharedPtr<Player> player;
    System::SharedPtr<CS02_Journal::PoemPage> poem;
    
    System::SharedPtr<System::Collections::IEnumerator> Routine();
    
};

} // namespace Celeste


