#pragma once

#include <system/array.h>
#include <cstdint>

#include "Monocle/Entity.h"

namespace Celeste
{
class Lightning;
class SoundSource;
} // namespace Celeste
namespace Monocle
{
class Coroutine;
class Entity;
class Scene;
template <typename> class VirtualMap;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class List;
} // namespace Generic
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x020001F8 RID: 504
class LightningRenderer : public Monocle::Entity
{
    typedef LightningRenderer ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class Bolt : public System::Object
    {
        typedef Bolt ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        Bolt(Microsoft::Xna::Framework::Color color, float scale, int32_t width, int32_t height);
        
        void Update(System::SharedPtr<Monocle::Scene> scene);
        void Render();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    private:
    
        System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>> nodes;
        System::SharedPtr<Monocle::Coroutine> routine;
        bool visible;
        float size;
        float gap;
        float alpha;
        uint32_t seed;
        float flash;
        Microsoft::Xna::Framework::Color color;
        float scale;
        int32_t width;
        int32_t height;
        
        System::SharedPtr<System::Collections::IEnumerator> Run();
        
    };
    
    class Edge : public System::Object
    {
        typedef Edge ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        System::SharedPtr<Lightning> Parent;
        bool Visible;
        Microsoft::Xna::Framework::Vector2 A;
        Microsoft::Xna::Framework::Vector2 B;
        Microsoft::Xna::Framework::Vector2 Min;
        Microsoft::Xna::Framework::Vector2 Max;
        
        Edge(System::SharedPtr<Lightning> parent, Microsoft::Xna::Framework::Vector2 a, Microsoft::Xna::Framework::Vector2 b);
        
        bool InView(Microsoft::Xna::Framework::Rectangle& view);
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    float Fade;
    bool UpdateSeeds;
    static const int32_t BoltBufferSize;
    bool DrawEdges;
    System::SharedPtr<SoundSource> AmbientSfx;
    
    LightningRenderer();
    
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    void StartAmbience();
    void StopAmbience();
    void Reset();
    void Track(System::SharedPtr<Lightning> block);
    void Untrack(System::SharedPtr<Lightning> block);
    void Update() override;
    void ToggleEdges(bool immediate = false);
    void Render() override;
    static float PseudoRandRange(uint32_t& seed, float min, float max);
    
protected:

    virtual ~LightningRenderer();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Lightning>>> list;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<LightningRenderer::Edge>>> edges;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<LightningRenderer::Bolt>>> bolts;
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> edgeVerts;
    System::SharedPtr<Monocle::VirtualMap<bool>> tiles;
    Microsoft::Xna::Framework::Rectangle levelTileBounds;
    uint32_t edgeSeed;
    uint32_t leapSeed;
    bool dirty;
    System::ArrayPtr<Microsoft::Xna::Framework::Color> electricityColors;
    System::ArrayPtr<Microsoft::Xna::Framework::Color> electricityColorsLerped;
    
    void RebuildEdges();
    bool Inside(int32_t tx, int32_t ty);
    void OnRenderBloom();
    void OnBeforeRender();
    static void DrawSimpleLightning(int32_t& index, System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor>& verts, uint32_t seed, Microsoft::Xna::Framework::Vector2 pos, Microsoft::Xna::Framework::Vector2 a, Microsoft::Xna::Framework::Vector2 b, Microsoft::Xna::Framework::Color color, float thickness = 1.f);
    static void DrawBezierLightning(int32_t& index, System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor>& verts, uint32_t seed, Microsoft::Xna::Framework::Vector2 pos, Microsoft::Xna::Framework::Vector2 a, Microsoft::Xna::Framework::Vector2 b, float anchor, int32_t steps, Microsoft::Xna::Framework::Color color);
    static void DrawFatLightning(uint32_t seed, Microsoft::Xna::Framework::Vector2 a, Microsoft::Xna::Framework::Vector2 b, float size, float gap, Microsoft::Xna::Framework::Color color);
    static uint32_t PseudoRand(uint32_t& seed);
    
};

} // namespace Celeste


