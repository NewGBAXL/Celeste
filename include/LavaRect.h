#pragma once

#include <system/array.h>
#include <cstdint>

#include "Monocle/Component.h"

namespace Monocle
{
class Component;
class MTexture;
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

// Token: 0x02000158 RID: 344
class LavaRect : public Monocle::Component
{
    typedef LavaRect ThisType;
    typedef Monocle::Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    enum class OnlyModes
    {
        None,
        OnlyTop,
        OnlyBottom
    };
    
    
private:

    class Bubble : public System::Object, public System::Details::BoxableObjectBase
    {
        typedef Bubble ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        Microsoft::Xna::Framework::Vector2 Position;
        float Speed;
        float Alpha;
        
        Bubble();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    class SurfaceBubble : public System::Object, public System::Details::BoxableObjectBase
    {
        typedef SurfaceBubble ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        float X;
        float Frame;
        uint8_t Animation;
        
        SurfaceBubble();
        
    };
    
    
public:

    int32_t get_SurfaceStep();
    float get_Width();
    float get_Height();
    
    Microsoft::Xna::Framework::Vector2 Position;
    float Fade;
    float Spikey;
    LavaRect::OnlyModes OnlyMode;
    float SmallWaveAmplitude;
    float BigWaveAmplitude;
    float CurveAmplitude;
    float UpdateMultiplier;
    Microsoft::Xna::Framework::Color SurfaceColor;
    Microsoft::Xna::Framework::Color EdgeColor;
    Microsoft::Xna::Framework::Color CenterColor;
    
    LavaRect(float width, float height, int32_t step);
    
    void Resize(float width, float height, int32_t step);
    void Update() override;
    void Render() override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    int32_t pr_SurfaceStep;
    
    void set_SurfaceStep(int32_t value);
    
    float pr_Width;
    
    void set_Width(float value);
    
    float pr_Height;
    
    void set_Height(float value);
    
    float timer;
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> verts;
    bool dirty;
    int32_t vertCount;
    System::ArrayPtr<LavaRect::Bubble> bubbles;
    System::ArrayPtr<LavaRect::SurfaceBubble> surfaceBubbles;
    int32_t surfaceBubbleIndex;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::MTexture>>>>> surfaceBubbleAnimations;
    
    float Sin(float value);
    float Wave(int32_t step, float length);
    void Quad(int32_t& vert, Microsoft::Xna::Framework::Vector2 va, Microsoft::Xna::Framework::Vector2 vb, Microsoft::Xna::Framework::Vector2 vc, Microsoft::Xna::Framework::Vector2 vd, Microsoft::Xna::Framework::Color color);
    void Quad(int32_t& vert, Microsoft::Xna::Framework::Vector2 va, Microsoft::Xna::Framework::Color ca, Microsoft::Xna::Framework::Vector2 vb, Microsoft::Xna::Framework::Color cb, Microsoft::Xna::Framework::Vector2 vc, Microsoft::Xna::Framework::Color cc, Microsoft::Xna::Framework::Vector2 vd, Microsoft::Xna::Framework::Color cd);
    void Edge(int32_t& vert, Microsoft::Xna::Framework::Vector2 a, Microsoft::Xna::Framework::Vector2 b, float fade, float insetFade);
    
};

} // namespace Celeste


