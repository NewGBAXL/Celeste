#pragma once

#include "Monocle/Entity.h"

namespace Monocle
{
class Entity;
class Scene;
class Sprite;
class VirtualRenderTarget;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000302 RID: 770
class Poem : public Monocle::Entity
{
    typedef Poem ThisType;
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
    
        Microsoft::Xna::Framework::Vector2 Direction;
        float Percent;
        float Duration;
        
        void Reset(float percent);
        
        Particle();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    Microsoft::Xna::Framework::Color get_Color();
    
    float Alpha;
    float TextAlpha;
    Microsoft::Xna::Framework::Vector2 Offset;
    System::SharedPtr<Monocle::Sprite> Heart;
    float ParticleSpeed;
    float Shake;
    
    Poem(System::String text, int32_t heartIndex, float heartAlpha);
    
    void Dispose();
    void Update() override;
    void BeforeRender();
    void Render() override;
    void Removed(System::SharedPtr<Monocle::Scene> scene) override;
    void SceneEnd(System::SharedPtr<Monocle::Scene> scene) override;
    
protected:

    virtual ~Poem();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    Microsoft::Xna::Framework::Color pr_Color;
    
    void set_Color(Microsoft::Xna::Framework::Color value);
    
    static const float textScale;
    static System::ArrayPtr<Microsoft::Xna::Framework::Color> colors;
    float timer;
    System::String text;
    bool disposed;
    System::SharedPtr<Monocle::VirtualRenderTarget> poem;
    System::SharedPtr<Monocle::VirtualRenderTarget> smoke;
    System::SharedPtr<Monocle::VirtualRenderTarget> temp;
    System::ArrayPtr<Poem::Particle> particles;
    
    void DrawPoem(Microsoft::Xna::Framework::Vector2 offset, Microsoft::Xna::Framework::Color color);
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
};

} // namespace Celeste


