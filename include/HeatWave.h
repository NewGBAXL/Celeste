#pragma once

#include <system/array.h>
#include <cstdint>

#include "Backdrop.h"

namespace Celeste
{
class Level;
class Parallax;
} // namespace Celeste
namespace Monocle
{
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x0200020F RID: 527
class HeatWave : public Backdrop
{
    typedef HeatWave ThisType;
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

    HeatWave();
    
    void Update(System::SharedPtr<Monocle::Scene> scene) override;
    void RenderDisplacement(System::SharedPtr<Level> level);
    void Render(System::SharedPtr<Monocle::Scene> scene) override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static System::ArrayPtr<Microsoft::Xna::Framework::Color> hotColors;
    static System::ArrayPtr<Microsoft::Xna::Framework::Color> coldColors;
    System::ArrayPtr<Microsoft::Xna::Framework::Color> currentColors;
    float colorLerp;
    System::ArrayPtr<HeatWave::Particle> particles;
    float fade;
    float heat;
    System::SharedPtr<Parallax> mist1;
    System::SharedPtr<Parallax> mist2;
    bool show;
    bool wasShow;
    
    void Reset(int32_t i, float p);
    float Mod(float x, float m);
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
};

} // namespace Celeste


