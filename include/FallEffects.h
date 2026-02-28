#pragma once

#include <system/array.h>
#include <cstdint>

#include "Monocle/Entity.h"

namespace Monocle
{
class Entity;
} // namespace Monocle

namespace Celeste {

// Token: 0x020001B4 RID: 436
class FallEffects : public Monocle::Entity
{
    typedef FallEffects ThisType;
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
        float Speed;
        int32_t Color;
        
        Particle();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    static float SpeedMultiplier;
    
    FallEffects();
    
    static void Show(bool visible);
    void Update() override;
    void Render() override;
    
protected:

    virtual ~FallEffects();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static System::ArrayPtr<Microsoft::Xna::Framework::Color> colors;
    static System::ArrayPtr<Microsoft::Xna::Framework::Color> faded;
    System::ArrayPtr<FallEffects::Particle> particles;
    float fade;
    bool enabled;
    
    float mod(float x, float m);
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
};

} // namespace Celeste


