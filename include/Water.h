#pragma once

#include "Monocle/Entity.h"

namespace Celeste
{
class EntityData;
class WaterInteraction;
} // namespace Celeste
namespace Monocle
{
class Camera;
class Entity;
class ParticleType;
class Scene;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class HashSet;
template <typename> class List;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000292 RID: 658
class Water : public Monocle::Entity
{
    typedef Water ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    class Ripple : public System::Object
    {
        typedef Ripple ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        float Position;
        float Speed;
        float Height;
        float Percent;
        float Duration;
        
        Ripple();
        
    };
    
    class Tension : public System::Object
    {
        typedef Tension ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        float Position;
        float Strength;
        
        Tension();
        
    };
    
    class Ray : public System::Object
    {
        typedef Ray ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        float Position;
        float Percent;
        float Duration;
        float Width;
        float Length;
        
        Ray(float maxWidth);
        
        void Reset(float percent);
        
    private:
    
        float MaxWidth;
        
    };
    
    class Surface : public System::Object
    {
        typedef Surface ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        static const int32_t Resolution;
        static const float RaysPerPixel;
        static const float BaseHeight;
        Microsoft::Xna::Framework::Vector2 Outwards;
        int32_t Width;
        int32_t BodyHeight;
        Microsoft::Xna::Framework::Vector2 Position;
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Water::Ripple>>> Ripples;
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Water::Ray>>> Rays;
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Water::Tension>>> Tensions;
        
        Surface(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 outwards, float width, float bodyHeight);
        
        float GetPointAlong(Microsoft::Xna::Framework::Vector2 position);
        System::SharedPtr<Water::Tension> SetTension(Microsoft::Xna::Framework::Vector2 position, float strength);
        void RemoveTension(System::SharedPtr<Water::Tension> tension);
        void DoRipple(Microsoft::Xna::Framework::Vector2 position, float multiplier);
        void Update();
        float GetSurfaceHeight(Microsoft::Xna::Framework::Vector2 position);
        float GetSurfaceHeight(float position);
        void Render(System::SharedPtr<Monocle::Camera> camera);
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    private:
    
        float timer;
        System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> mesh;
        int32_t fillStartIndex;
        int32_t rayStartIndex;
        int32_t surfaceStartIndex;
        
    };
    
    
public:

    static System::SharedPtr<Monocle::ParticleType> P_Splash;
    static Microsoft::Xna::Framework::Color FillColor;
    static Microsoft::Xna::Framework::Color SurfaceColor;
    static Microsoft::Xna::Framework::Color RayTopColor;
    static Microsoft::Xna::Framework::Vector2 RayAngle;
    System::SharedPtr<Water::Surface> TopSurface;
    System::SharedPtr<Water::Surface> BottomSurface;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Water::Surface>>> Surfaces;
    
    Water(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    Water(Microsoft::Xna::Framework::Vector2 position, bool topSurface, bool bottomSurface, float width, float height);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void RenderDisplacement();
    void Render() override;
    
protected:

    virtual ~Water();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    Microsoft::Xna::Framework::Rectangle fill;
    System::ArrayPtr<std::vector<bool>> grid;
    System::SharedPtr<Water::Tension> playerBottomTension;
    System::SharedPtr<System::Collections::Generic::HashSet<System::SharedPtr<WaterInteraction>>> contains;
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
};

} // namespace Celeste


