#pragma once

#include <system/array.h>
#include <cstdint>

#include "Backdrop.h"

namespace Monocle
{
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000211 RID: 529
class Petals : public Backdrop
{
    typedef Petals ThisType;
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
        float Speed;
        float Spin;
        float MaxRotate;
        int32_t Color;
        float RotationCounter;
        
        Particle();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    Petals();
    
    void Update(System::SharedPtr<Monocle::Scene> scene) override;
    void Render(System::SharedPtr<Monocle::Scene> level) override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static System::ArrayPtr<Microsoft::Xna::Framework::Color> colors;
    System::ArrayPtr<Petals::Particle> particles;
    float fade;
    
    void Reset(int32_t i);
    float Mod(float x, float m);
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
};

} // namespace Celeste


