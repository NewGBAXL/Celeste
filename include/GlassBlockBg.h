#pragma once

#include <system/array.h>
#include <cstdint>

#include "Monocle/Entity.h"

namespace Monocle
{
class Entity;
class MTexture;
class Scene;
class VirtualRenderTarget;
} // namespace Monocle

namespace Celeste {

// Token: 0x020001F7 RID: 503
class GlassBlockBg : public Monocle::Entity
{
    typedef GlassBlockBg ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class Star : public System::Object, public System::Details::BoxableObjectBase
    {
        typedef Star ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        Microsoft::Xna::Framework::Vector2 Position;
        System::SharedPtr<Monocle::MTexture> Texture;
        Microsoft::Xna::Framework::Color Color;
        Microsoft::Xna::Framework::Vector2 Scroll;
        
        Star();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    class Ray : public System::Object, public System::Details::BoxableObjectBase
    {
        typedef Ray ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        Microsoft::Xna::Framework::Vector2 Position;
        float Width;
        float Length;
        Microsoft::Xna::Framework::Color Color;
        
        Ray();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    GlassBlockBg();
    
    void Render() override;
    void Removed(System::SharedPtr<Monocle::Scene> scene) override;
    void SceneEnd(System::SharedPtr<Monocle::Scene> scene) override;
    void Dispose();
    
protected:

    virtual ~GlassBlockBg();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static System::ArrayPtr<Microsoft::Xna::Framework::Color> starColors;
    static const int32_t StarCount;
    static const int32_t RayCount;
    System::ArrayPtr<GlassBlockBg::Star> stars;
    System::ArrayPtr<GlassBlockBg::Ray> rays;
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> verts;
    Microsoft::Xna::Framework::Vector2 rayNormal;
    Microsoft::Xna::Framework::Color bgColor;
    System::SharedPtr<Monocle::VirtualRenderTarget> beamsTarget;
    System::SharedPtr<Monocle::VirtualRenderTarget> starsTarget;
    bool hasBlocks;
    
    void BeforeRender();
    void OnDisplacementRender();
    void DrawRay(Microsoft::Xna::Framework::Vector2 position, int32_t& vertex, GlassBlockBg::Ray& ray);
    void Quad(int32_t& vertex, Microsoft::Xna::Framework::Vector2 v0, Microsoft::Xna::Framework::Vector2 v1, Microsoft::Xna::Framework::Vector2 v2, Microsoft::Xna::Framework::Vector2 v3, Microsoft::Xna::Framework::Color c0, Microsoft::Xna::Framework::Color c1, Microsoft::Xna::Framework::Color c2, Microsoft::Xna::Framework::Color c3);
    float Mod(float x, float m);
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
};

} // namespace Celeste


