#pragma once

#include <system/array.h>

#include "Backdrop.h"

namespace Monocle
{
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x020001F3 RID: 499
class RainFG : public Backdrop
{
    typedef RainFG ThisType;
    typedef Backdrop BaseType;
    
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
        Microsoft::Xna::Framework::Vector2 Speed;
        float Rotation;
        Microsoft::Xna::Framework::Vector2 Scale;
        
        void Init();
        
        Particle();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    float Alpha;
    
    RainFG();
    
    void Update(System::SharedPtr<Monocle::Scene> scene) override;
    void Render(System::SharedPtr<Monocle::Scene> scene) override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    float visibleFade;
    float linearFade;
    System::ArrayPtr<RainFG::Particle> particles;
    
    float mod(float x, float m);
    
};

} // namespace Celeste


