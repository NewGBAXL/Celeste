#pragma once

#include "Monocle/Entity.h"

namespace Celeste
{
class Level;
} // namespace Celeste
namespace Monocle
{
class Entity;
class Scene;
class VirtualRenderTarget;
} // namespace Monocle
namespace System
{
class Random;
} // namespace System

namespace Celeste {

// Token: 0x020001C8 RID: 456
class StarJumpController : public Monocle::Entity
{
    typedef StarJumpController ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class Ray : public System::Object, public System::Details::BoxableObjectBase
    {
        typedef Ray ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        float X;
        float Y;
        float Percent;
        float Duration;
        float Width;
        float Length;
        
        void Reset();
        
        Ray();
        
    };
    
    
public:

    System::SharedPtr<Monocle::VirtualRenderTarget> BlockFill;
    
    StarJumpController();
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void Removed(System::SharedPtr<Monocle::Scene> scene) override;
    void SceneEnd(System::SharedPtr<Monocle::Scene> scene) override;
    
protected:

    virtual ~StarJumpController();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Level> level;
    System::SharedPtr<System::Random> random;
    float minY;
    float maxY;
    float minX;
    float maxX;
    float cameraOffsetMarker;
    float cameraOffsetTimer;
    static const int32_t RayCount;
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> vertices;
    int32_t vertexCount;
    Microsoft::Xna::Framework::Color rayColor;
    System::ArrayPtr<StarJumpController::Ray> rays;
    
    void InitBlockFill();
    void UpdateBlockFill();
    void BeforeRender();
    void Dispose();
    float mod(float x, float m);
    
};

} // namespace Celeste


