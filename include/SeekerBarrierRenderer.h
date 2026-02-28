#pragma once

#include "Monocle/Entity.h"

namespace Celeste
{
class SeekerBarrier;
} // namespace Celeste
namespace Monocle
{
class Entity;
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
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x020001FA RID: 506
class SeekerBarrierRenderer : public Monocle::Entity
{
    typedef SeekerBarrierRenderer ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class Edge : public System::Object
    {
        typedef Edge ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        System::SharedPtr<SeekerBarrier> Parent;
        bool Visible;
        Microsoft::Xna::Framework::Vector2 A;
        Microsoft::Xna::Framework::Vector2 B;
        Microsoft::Xna::Framework::Vector2 Min;
        Microsoft::Xna::Framework::Vector2 Max;
        Microsoft::Xna::Framework::Vector2 Normal;
        Microsoft::Xna::Framework::Vector2 Perpendicular;
        System::ArrayPtr<float> Wave;
        float Length;
        
        Edge(System::SharedPtr<SeekerBarrier> parent, Microsoft::Xna::Framework::Vector2 a, Microsoft::Xna::Framework::Vector2 b);
        
        void UpdateWave(float time);
        bool InView(Microsoft::Xna::Framework::Rectangle& view);
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    private:
    
        float GetWaveAt(float offset, float along, float length);
        
    };
    
    
public:

    SeekerBarrierRenderer();
    
    void Track(System::SharedPtr<SeekerBarrier> block);
    void Untrack(System::SharedPtr<SeekerBarrier> block);
    void Update() override;
    void UpdateEdges();
    void Render() override;
    
protected:

    virtual ~SeekerBarrierRenderer();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<SeekerBarrier>>> list;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<SeekerBarrierRenderer::Edge>>> edges;
    System::SharedPtr<Monocle::VirtualMap<bool>> tiles;
    Microsoft::Xna::Framework::Rectangle levelTileBounds;
    bool dirty;
    
    void RebuildEdges();
    bool Inside(int32_t tx, int32_t ty);
    void OnRenderBloom();
    
};

} // namespace Celeste


