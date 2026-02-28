#pragma once

#include <system/array.h>
#include <cstdint>

#include "Backdrop.h"

namespace Celeste
{
class Level;
} // namespace Celeste
namespace Monocle
{
class MTexture;
class Scene;
class VirtualRenderTarget;
} // namespace Monocle

namespace Celeste {

// Token: 0x020001F1 RID: 497
class BlackholeBG : public Backdrop
{
    typedef BlackholeBG ThisType;
    typedef Backdrop BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    enum class Strengths
    {
        Mild,
        Medium,
        High,
        Wild
    };
    
    
private:

    class StreamParticle : public System::Object, public System::Details::BoxableObjectBase
    {
        typedef StreamParticle ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        int32_t Color;
        System::SharedPtr<Monocle::MTexture> Texture;
        float Percent;
        float Speed;
        Microsoft::Xna::Framework::Vector2 Normal;
        
        StreamParticle();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    class Particle : public System::Object, public System::Details::BoxableObjectBase
    {
        typedef Particle ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        int32_t Color;
        Microsoft::Xna::Framework::Vector2 Normal;
        float Percent;
        
        Particle();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    class SpiralDebris : public System::Object, public System::Details::BoxableObjectBase
    {
        typedef SpiralDebris ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        int32_t Color;
        float Percent;
        float Offset;
        
        SpiralDebris();
        
    };
    
    
public:

    int32_t get_StreamCount();
    int32_t get_ParticleCount();
    int32_t get_SpiralCount();
    
    float Alpha;
    float Scale;
    float Direction;
    float StrengthMultiplier;
    Microsoft::Xna::Framework::Vector2 CenterOffset;
    Microsoft::Xna::Framework::Vector2 OffsetOffset;
    
    BlackholeBG();
    
    void SnapStrength(System::SharedPtr<Level> level, BlackholeBG::Strengths strength);
    void NextStrength(System::SharedPtr<Level> level, BlackholeBG::Strengths strength);
    void Update(System::SharedPtr<Monocle::Scene> scene) override;
    void BeforeRender(System::SharedPtr<Monocle::Scene> scene) override;
    void Ended(System::SharedPtr<Monocle::Scene> scene) override;
    void Render(System::SharedPtr<Monocle::Scene> scene) override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const System::String STRENGTH_FLAG;
    static const int32_t BG_STEPS;
    static const int32_t STREAM_MIN_COUNT;
    static const int32_t STREAM_MAX_COUNT;
    static const int32_t PARTICLE_MIN_COUNT;
    static const int32_t PARTICLE_MAX_COUNT;
    static const int32_t SPIRAL_MIN_COUNT;
    static const int32_t SPIRAL_MAX_COUNT;
    static const int32_t SPIRAL_SEGMENTS;
    System::ArrayPtr<Microsoft::Xna::Framework::Color> colorsMild;
    System::ArrayPtr<Microsoft::Xna::Framework::Color> colorsWild;
    System::ArrayPtr<Microsoft::Xna::Framework::Color> colorsLerp;
    System::ArrayPtr<std::vector<Microsoft::Xna::Framework::Color>> colorsLerpBlack;
    System::ArrayPtr<std::vector<Microsoft::Xna::Framework::Color>> colorsLerpTransparent;
    static const int32_t colorSteps;
    BlackholeBG::Strengths strength;
    Microsoft::Xna::Framework::Color bgColorInner;
    Microsoft::Xna::Framework::Color bgColorOuterMild;
    Microsoft::Xna::Framework::Color bgColorOuterWild;
    System::SharedPtr<Monocle::MTexture> bgTexture;
    System::ArrayPtr<BlackholeBG::StreamParticle> streams;
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColorTexture> streamVerts;
    System::ArrayPtr<BlackholeBG::Particle> particles;
    System::ArrayPtr<BlackholeBG::SpiralDebris> spirals;
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColorTexture> spiralVerts;
    System::SharedPtr<Monocle::VirtualRenderTarget> buffer;
    Microsoft::Xna::Framework::Vector2 center;
    Microsoft::Xna::Framework::Vector2 offset;
    Microsoft::Xna::Framework::Vector2 shake;
    float spinTime;
    bool checkedFlag;
    
    void AssignVertColors(System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColorTexture> verts, int32_t v, Microsoft::Xna::Framework::Color& a, Microsoft::Xna::Framework::Color& b, Microsoft::Xna::Framework::Color& c, Microsoft::Xna::Framework::Color& d);
    void AssignVertPosition(System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColorTexture> verts, int32_t v, Microsoft::Xna::Framework::Vector2& a, Microsoft::Xna::Framework::Vector2& b, Microsoft::Xna::Framework::Vector2& c, Microsoft::Xna::Framework::Vector2& d);
    
};

} // namespace Celeste


