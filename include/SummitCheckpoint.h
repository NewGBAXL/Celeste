#pragma once

#include "Monocle/Entity.h"

namespace Celeste
{
class EntityData;
} // namespace Celeste
namespace Monocle
{
class Entity;
class MTexture;
class Scene;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class List;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x020001CB RID: 459
class SummitCheckpoint : public Monocle::Entity
{
    typedef SummitCheckpoint ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    class ConfettiRenderer : public Monocle::Entity
    {
        typedef ConfettiRenderer ThisType;
        typedef Monocle::Entity BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    private:
    
        class Particle : public System::Object, public System::Details::BoxableObjectBase
        {
            typedef Particle ThisType;
            typedef System::Object BaseType;
            
            typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
            RTTI_INFO_DECL();
            
        public:
        
            Microsoft::Xna::Framework::Vector2 Position;
            Microsoft::Xna::Framework::Color Color;
            Microsoft::Xna::Framework::Vector2 Speed;
            float Timer;
            float Percent;
            float Duration;
            float Alpha;
            float Approach;
            
            Particle();
            
        protected:
        
            #ifdef ASPOSE_GET_SHARED_MEMBERS
            void GetSharedMembers(System::Object::shared_members_type& result) const override;
            #endif
            
            
        };
        
        
    public:
    
        ConfettiRenderer(Microsoft::Xna::Framework::Vector2 position);
        
        void Update() override;
        void Render() override;
        
    protected:
    
        virtual ~ConfettiRenderer();
        
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    private:
    
        static System::ArrayPtr<Microsoft::Xna::Framework::Color> confettiColors;
        System::ArrayPtr<SummitCheckpoint::ConfettiRenderer::Particle> particles;
        
        static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
        
    };
    
    
public:

    bool Activated;
    int32_t Number;
    
    SummitCheckpoint(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void Render() override;
    
protected:

    virtual ~SummitCheckpoint();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const System::String Flag;
    System::String numberString;
    Microsoft::Xna::Framework::Vector2 respawn;
    System::SharedPtr<Monocle::MTexture> baseEmpty;
    System::SharedPtr<Monocle::MTexture> baseToggle;
    System::SharedPtr<Monocle::MTexture> baseActive;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::MTexture>>> numbersEmpty;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::MTexture>>> numbersActive;
    
};

} // namespace Celeste


