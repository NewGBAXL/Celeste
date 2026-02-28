#pragma once

#include <system/array.h>
#include <cstdint>

#include "Backdrop.h"

namespace Monocle
{
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x0200036A RID: 874
class Snow : public Backdrop
{
    typedef Snow ThisType;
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
        int32_t Color;
        float Speed;
        float Sin;
        
        void Init(int32_t maxColors, float speedMin, float speedMax);
        
        Particle();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    static System::ArrayPtr<Microsoft::Xna::Framework::Color> ForegroundColors;
    static System::ArrayPtr<Microsoft::Xna::Framework::Color> BackgroundColors;
    float Alpha;
    
    Snow(bool foreground);
    
    void Update(System::SharedPtr<Monocle::Scene> scene) override;
    void Render(System::SharedPtr<Monocle::Scene> scene) override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    float visibleFade;
    float linearFade;
    System::ArrayPtr<Microsoft::Xna::Framework::Color> colors;
    System::ArrayPtr<Microsoft::Xna::Framework::Color> blendedColors;
    System::ArrayPtr<Snow::Particle> particles;
    
    float mod(float x, float m);
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
};

} // namespace Celeste


