#pragma once

#include "Solid.h"
#include "Monocle/Entity.h"

namespace Celeste
{
class EntityData;
class MirrorSurface;
class Player;
class TemplePortalTorch;
} // namespace Celeste
namespace Monocle
{
class Entity;
class MTexture;
class ParticleType;
class Scene;
class Sprite;
class VirtualRenderTarget;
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

// Token: 0x020002D8 RID: 728
class TempleMirrorPortal : public Monocle::Entity
{
    typedef TempleMirrorPortal ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class Debris : public System::Object, public System::Details::BoxableObjectBase
    {
        typedef Debris ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        Microsoft::Xna::Framework::Vector2 Direction;
        float Percent;
        float Duration;
        bool Enabled;
        
        Debris();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    class Bg : public Monocle::Entity
    {
        typedef Bg ThisType;
        typedef Monocle::Entity BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        void _anonymous_method_0(System::SharedPtr<TempleMirrorPortal::Bg> self);
        
        Bg(Microsoft::Xna::Framework::Vector2 position);
        
        void Render() override;
        
    protected:
    
        virtual ~Bg();
        
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    private:
    
        System::SharedPtr<MirrorSurface> surface;
        System::ArrayPtr<Microsoft::Xna::Framework::Vector2> offsets;
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::MTexture>>> textures;
        
    };
    
    class Curtain : public Solid
    {
        typedef Curtain ThisType;
        typedef Solid BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        System::SharedPtr<Monocle::Sprite> Sprite;
        
        Curtain(Microsoft::Xna::Framework::Vector2 position);
        
        void Update() override;
        void Drop();
        
    protected:
    
        virtual ~Curtain();
        
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    static System::SharedPtr<Monocle::ParticleType> P_CurtainDrop;
    float DistortionFade;
    
    TempleMirrorPortal(Microsoft::Xna::Framework::Vector2 position);
    TempleMirrorPortal(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void OnSwitchHit(int32_t side);
    void Activate();
    void Render() override;
    void Removed(System::SharedPtr<Monocle::Scene> scene) override;
    void SceneEnd(System::SharedPtr<Monocle::Scene> scene) override;
    
protected:

    virtual ~TempleMirrorPortal();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool canTrigger;
    int32_t switchCounter;
    System::SharedPtr<Monocle::VirtualRenderTarget> buffer;
    float bufferAlpha;
    float bufferTimer;
    System::ArrayPtr<TempleMirrorPortal::Debris> debris;
    Microsoft::Xna::Framework::Color debrisColorFrom;
    Microsoft::Xna::Framework::Color debrisColorTo;
    System::SharedPtr<Monocle::MTexture> debrisTexture;
    System::SharedPtr<TempleMirrorPortal::Curtain> curtain;
    System::SharedPtr<TemplePortalTorch> leftTorch;
    System::SharedPtr<TemplePortalTorch> rightTorch;
    
    System::SharedPtr<System::Collections::IEnumerator> OnSwitchRoutine(int32_t side);
    System::SharedPtr<System::Collections::IEnumerator> ActivateRoutine();
    void BeforeRender();
    void RenderDisplacement();
    void OnPlayer(System::SharedPtr<Player> player);
    void Dispose();
    
};

} // namespace Celeste


