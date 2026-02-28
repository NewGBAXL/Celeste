#pragma once

#include <system/array.h>

#include "Monocle/Renderer.h"

namespace Celeste
{
class ScreenWipe;
} // namespace Celeste
namespace Monocle
{
class MTexture;
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000233 RID: 563
class HiresSnow : public Monocle::Renderer
{
    typedef HiresSnow ThisType;
    typedef Monocle::Renderer BaseType;
    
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
    
        float Scale;
        Microsoft::Xna::Framework::Vector2 Position;
        float Speed;
        float Sin;
        float Rotation;
        Microsoft::Xna::Framework::Color Color;
        
        void Reset(Microsoft::Xna::Framework::Vector2 direction);
        
        Particle();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    float Alpha;
    float ParticleAlpha;
    Microsoft::Xna::Framework::Vector2 Direction;
    System::SharedPtr<ScreenWipe> AttachAlphaTo;
    
    HiresSnow(float overlayAlpha = 0.45f);
    
    void Reset();
    void Update(System::SharedPtr<Monocle::Scene> scene) override;
    void Render(System::SharedPtr<Monocle::Scene> scene) override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::ArrayPtr<HiresSnow::Particle> particles;
    System::SharedPtr<Monocle::MTexture> overlay;
    System::SharedPtr<Monocle::MTexture> snow;
    float timer;
    float overlayAlpha;
    
};

} // namespace Celeste


