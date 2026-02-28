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
class Atlas;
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

// Token: 0x02000165 RID: 357
class CS03_Memo : public CutsceneEntity
{
    typedef CS03_Memo ThisType;
    typedef CutsceneEntity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class MemoPage : public Monocle::Entity
    {
        typedef MemoPage ThisType;
        typedef Monocle::Entity BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        MemoPage();
        
        System::SharedPtr<System::Collections::IEnumerator> EaseIn();
        System::SharedPtr<System::Collections::IEnumerator> Wait();
        System::SharedPtr<System::Collections::IEnumerator> EaseOut();
        void BeforeRender();
        void Removed(System::SharedPtr<Monocle::Scene> scene) override;
        void SceneEnd(System::SharedPtr<Monocle::Scene> scene) override;
        void Update() override;
        void Render() override;
        
    protected:
    
        virtual ~MemoPage();
        
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    private:
    
        static const float TextScale;
        static const float PaperScale;
        System::SharedPtr<Monocle::Atlas> atlas;
        System::SharedPtr<Monocle::MTexture> paper;
        System::SharedPtr<Monocle::MTexture> title;
        System::SharedPtr<Monocle::VirtualRenderTarget> target;
        System::SharedPtr<FancyText::Text> text;
        float textDownscale;
        float alpha;
        float scale;
        float rotation;
        float timer;
        bool easingOut;
        
    };
    
    
public:

    CS03_Memo(System::SharedPtr<Player> player);
    
    void OnBegin(System::SharedPtr<Celeste::Level> level) override;
    void OnEnd(System::SharedPtr<Celeste::Level> level) override;
    
protected:

    virtual ~CS03_Memo();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const System::String ReadOnceFlag;
    System::SharedPtr<Player> player;
    System::SharedPtr<CS03_Memo::MemoPage> memo;
    
    System::SharedPtr<System::Collections::IEnumerator> Routine();
    
};

} // namespace Celeste


