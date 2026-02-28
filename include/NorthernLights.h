#pragma once

#include <system/array.h>
#include <cstdint>

#include "Backdrop.h"

namespace Monocle
{
class Scene;
class VirtualRenderTarget;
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

// Token: 0x02000210 RID: 528
class NorthernLights : public Backdrop
{
    typedef NorthernLights ThisType;
    typedef Backdrop BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class Node;
    
private:

    class Strand : public System::Object
    {
        typedef Strand ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<NorthernLights::Node>>> Nodes;
        float Duration;
        float Percent;
        float Alpha;
        
        Strand();
        
        void Reset(float startPercent);
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    class Node : public System::Object
    {
        typedef Node ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        Microsoft::Xna::Framework::Vector2 Position;
        float TextureOffset;
        float Height;
        float TopAlpha;
        float BottomAlpha;
        float SineOffset;
        Microsoft::Xna::Framework::Color Color;
        
        Node();
        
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
    
        Microsoft::Xna::Framework::Vector2 Position;
        float Speed;
        Microsoft::Xna::Framework::Color Color;
        
        Particle();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    float OffsetY;
    float NorthernLightsAlpha;
    
    NorthernLights();
    
    void Update(System::SharedPtr<Monocle::Scene> scene) override;
    void BeforeRender(System::SharedPtr<Monocle::Scene> scene) override;
    void Ended(System::SharedPtr<Monocle::Scene> scene) override;
    void Render(System::SharedPtr<Monocle::Scene> scene) override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static System::ArrayPtr<Microsoft::Xna::Framework::Color> colors;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<NorthernLights::Strand>>> strands;
    System::ArrayPtr<NorthernLights::Particle> particles;
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColorTexture> verts;
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> gradient;
    System::SharedPtr<Monocle::VirtualRenderTarget> buffer;
    float timer;
    
    void Set(int32_t& vert, float px, float py, float tx, float ty, Microsoft::Xna::Framework::Color color);
    float mod(float x, float m);
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
};

} // namespace Celeste


