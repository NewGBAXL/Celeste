#pragma once

#include <system/array.h>
#include <cstdint>

#include "Monocle/Renderer.h"

namespace Celeste
{
class Level;
class VertexLight;
} // namespace Celeste
namespace Microsoft
{
namespace Xna
{
namespace Framework
{
namespace Graphics
{
class BlendState;
class VertexDeclaration;
} // namespace Graphics
class Matrix;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x0200023F RID: 575
class LightingRenderer : public Monocle::Renderer
{
    typedef LightingRenderer ThisType;
    typedef Monocle::Renderer BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class VertexPositionColorMaskTexture : public Microsoft::Xna::Framework::Graphics::IVertexType, public System::Details::BoxableObjectBase
    {
        typedef VertexPositionColorMaskTexture ThisType;
        typedef Microsoft::Xna::Framework::Graphics::IVertexType BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        Microsoft::Xna::Framework::Vector3 Position;
        Microsoft::Xna::Framework::Color Color;
        Microsoft::Xna::Framework::Color Mask;
        Microsoft::Xna::Framework::Vector2 Texcoord;
        static System::SharedPtr<Microsoft::Xna::Framework::Graphics::VertexDeclaration> VertexDeclaration;
        
        VertexPositionColorMaskTexture();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    private:
    
        System::SharedPtr<Microsoft::Xna::Framework::Graphics::VertexDeclaration> get_VertexDeclaration() override;
        
        static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
        
    };
    
    
public:

    static System::SharedPtr<Microsoft::Xna::Framework::Graphics::BlendState> GradientBlendState;
    static System::SharedPtr<Microsoft::Xna::Framework::Graphics::BlendState> OccludeBlendState;
    static const int32_t TextureSize;
    static const int32_t TextureSplit;
    static const int32_t Channels;
    static const int32_t Padding;
    static const int32_t CircleSegments;
    Microsoft::Xna::Framework::Color BaseColor;
    float Alpha;
    
    LightingRenderer();
    
    System::SharedPtr<VertexLight> SetSpotlight(System::SharedPtr<VertexLight> light);
    void UnsetSpotlight();
    void Update(System::SharedPtr<Monocle::Scene> scene) override;
    void BeforeRender(System::SharedPtr<Monocle::Scene> scene) override;
    void Render(System::SharedPtr<Monocle::Scene> scene) override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const int32_t Cells;
    static const int32_t MaxLights;
    static const int32_t Radius;
    static const int32_t LightRadius;
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> verts;
    System::ArrayPtr<LightingRenderer::VertexPositionColorMaskTexture> resultVerts;
    System::ArrayPtr<int32_t> indices;
    int32_t vertexCount;
    int32_t indexCount;
    System::ArrayPtr<System::SharedPtr<VertexLight>> lights;
    System::SharedPtr<VertexLight> spotlight;
    bool inSpotlight;
    float nonSpotlightAlphaMultiplier;
    System::ArrayPtr<Microsoft::Xna::Framework::Vector3> angles;
    
    void ClearDirtyLights(Microsoft::Xna::Framework::Matrix matrix);
    void DrawLightGradients(Microsoft::Xna::Framework::Matrix matrix);
    void DrawLightOccluders(Microsoft::Xna::Framework::Matrix matrix, System::SharedPtr<Level> level);
    Microsoft::Xna::Framework::Color GetMask(int32_t index, float maskOn, float maskOff);
    Microsoft::Xna::Framework::Vector3 GetCenter(int32_t index);
    void StartDrawingPrimitives();
    void SetClear(int32_t index);
    void SetGradient(int32_t index, float startFade, float endFade);
    void SetOccluder(Microsoft::Xna::Framework::Vector3 center, Microsoft::Xna::Framework::Color mask, Microsoft::Xna::Framework::Vector2 light, Microsoft::Xna::Framework::Vector2 edgeA, Microsoft::Xna::Framework::Vector2 edgeB);
    void SetCutout(Microsoft::Xna::Framework::Vector3 center, Microsoft::Xna::Framework::Color mask, Microsoft::Xna::Framework::Vector2 light, float x, float y, float width, float height);
    void DrawLight(int32_t index, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, float radius);
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
};

} // namespace Celeste


