#pragma once

#include <system/array.h>
#include <cstdint>

#include "Backdrop.h"

namespace Monocle
{
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000212 RID: 530
class CoreStarsFG : public Backdrop
{
    typedef CoreStarsFG ThisType;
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
        float Percent;
        float Duration;
        Microsoft::Xna::Framework::Vector2 Direction;
        float Speed;
        float Spin;
        int32_t Color;
        
        Particle();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    CoreStarsFG();
    
    void Update(System::SharedPtr<Monocle::Scene> scene) override;
    void Render(System::SharedPtr<Monocle::Scene> level) override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static System::ArrayPtr<Microsoft::Xna::Framework::Color> colors;
    System::ArrayPtr<CoreStarsFG::Particle> particles;
    float fade;
    
    void Reset(int32_t i, float p);
    float mod(float x, float m);
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
};

} // namespace Celeste


