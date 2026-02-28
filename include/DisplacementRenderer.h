#pragma once

#include <system/object.h>
#include <system/nullable.h>
#include <cstdint>

#include "Monocle/Renderer.h"
#include "Monocle/Ease.h"

namespace Monocle
{
class Collider;
class Entity;
class MTexture;
class Scene;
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

// Token: 0x02000367 RID: 871
class DisplacementRenderer : public Monocle::Renderer
{
    typedef DisplacementRenderer ThisType;
    typedef Monocle::Renderer BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    class Burst : public System::Object
    {
        typedef Burst ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        System::SharedPtr<Monocle::MTexture> Texture;
        System::SharedPtr<Monocle::Entity> Follow;
        Microsoft::Xna::Framework::Vector2 Position;
        Microsoft::Xna::Framework::Vector2 Origin;
        float Duration;
        float Percent;
        float ScaleFrom;
        float ScaleTo;
        Monocle::Ease::Easer ScaleEaser;
        float AlphaFrom;
        float AlphaTo;
        Monocle::Ease::Easer AlphaEaser;
        System::Nullable<Microsoft::Xna::Framework::Rectangle> WorldClipRect;
        System::SharedPtr<Monocle::Collider> WorldClipCollider;
        int32_t WorldClipPadding;
        
        Burst(System::SharedPtr<Monocle::MTexture> texture, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 origin, float duration);
        
        void Update();
        void Render();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    bool Enabled;
    
    bool HasDisplacement(System::SharedPtr<Monocle::Scene> scene);
    System::SharedPtr<DisplacementRenderer::Burst> Add(System::SharedPtr<DisplacementRenderer::Burst> point);
    System::SharedPtr<DisplacementRenderer::Burst> Remove(System::SharedPtr<DisplacementRenderer::Burst> point);
    System::SharedPtr<DisplacementRenderer::Burst> AddBurst(Microsoft::Xna::Framework::Vector2 position, float duration, float radiusFrom, float radiusTo, float alpha = 1.f, Monocle::Ease::Easer alphaEaser = nullptr, Monocle::Ease::Easer radiusEaser = nullptr);
    void Update(System::SharedPtr<Monocle::Scene> scene) override;
    void Clear();
    void BeforeRender(System::SharedPtr<Monocle::Scene> scene) override;
    
    DisplacementRenderer();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    float timer;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<DisplacementRenderer::Burst>>> points;
    
};

} // namespace Celeste


