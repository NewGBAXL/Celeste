#pragma once

#include "Player.h"
#include "Monocle/Entity.h"
#include "Monocle/Component.h"

namespace Monocle
{
class Camera;
class Component;
class MTexture;
class Scene;
class Wiggler;
} // namespace Monocle

namespace Celeste {

// Token: 0x020002BC RID: 700
class TalkComponent : public Monocle::Component
{
    typedef TalkComponent ThisType;
    typedef Monocle::Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    class HoverDisplay : public System::Object
    {
        typedef HoverDisplay ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        System::SharedPtr<Monocle::MTexture> Texture;
        Microsoft::Xna::Framework::Vector2 InputPosition;
        System::String SfxIn;
        System::String SfxOut;
        
        HoverDisplay();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    class TalkComponentUI : public Monocle::Entity
    {
        typedef TalkComponentUI ThisType;
        typedef Monocle::Entity BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        bool get_Highlighted();
        void set_Highlighted(bool value);
        bool get_Display();
        
        System::SharedPtr<TalkComponent> Handler;
        
        TalkComponentUI(System::SharedPtr<TalkComponent> handler);
        
        void Awake(System::SharedPtr<Monocle::Scene> scene) override;
        void Update() override;
        void Render() override;
        
    protected:
    
        virtual ~TalkComponentUI();
        
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    private:
    
        bool highlighted;
        float slide;
        float timer;
        System::SharedPtr<Monocle::Wiggler> wiggler;
        float alpha;
        Microsoft::Xna::Framework::Color lineColor;
        
    };
    
    
public:

    static System::SharedPtr<TalkComponent> PlayerOver;
    bool Enabled;
    Microsoft::Xna::Framework::Rectangle Bounds;
    Microsoft::Xna::Framework::Vector2 DrawAt;
    System::Action<System::SharedPtr<Player>> OnTalk;
    bool PlayerMustBeFacing;
    System::SharedPtr<TalkComponent::TalkComponentUI> UI;
    System::SharedPtr<TalkComponent::HoverDisplay> HoverUI;
    
    TalkComponent(Microsoft::Xna::Framework::Rectangle bounds, Microsoft::Xna::Framework::Vector2 drawAt, System::Action<System::SharedPtr<Player>> onTalk, System::SharedPtr<TalkComponent::HoverDisplay> hoverDisplay = nullptr);
    
    void Update() override;
    void Removed(System::SharedPtr<Monocle::Entity> entity) override;
    void EntityRemoved(System::SharedPtr<Monocle::Scene> scene) override;
    void SceneEnd(System::SharedPtr<Monocle::Scene> scene) override;
    void DebugRender(System::SharedPtr<Monocle::Camera> camera) override;
    
protected:

    virtual ~TalkComponent();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    float cooldown;
    float hoverTimer;
    float disableDelay;
    
    void Dispose();
    
};

} // namespace Celeste


