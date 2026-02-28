#pragma once

#include "Monocle/Entity.h"

namespace Celeste
{
class PlayerHair;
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
} // namespace Graphics
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Entity;
class Image;
class Scene;
class VirtualRenderTarget;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000219 RID: 537
class TrailManager : public Monocle::Entity
{
    typedef TrailManager ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    class Snapshot : public Monocle::Entity
    {
        typedef Snapshot ThisType;
        typedef Monocle::Entity BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        System::SharedPtr<TrailManager> Manager;
        System::SharedPtr<Monocle::Image> Sprite;
        Microsoft::Xna::Framework::Vector2 SpriteScale;
        System::SharedPtr<PlayerHair> Hair;
        int32_t Index;
        Microsoft::Xna::Framework::Color Color;
        float Percent;
        float Duration;
        bool Drawn;
        bool UseRawDeltaTime;
        
        Snapshot();
        
        void Init(System::SharedPtr<TrailManager> manager, int32_t index, Microsoft::Xna::Framework::Vector2 position, System::SharedPtr<Monocle::Image> sprite, System::SharedPtr<PlayerHair> hair, Microsoft::Xna::Framework::Vector2 scale, Microsoft::Xna::Framework::Color color, float duration, int32_t depth, bool frozenUpdate, bool useRawDeltaTime);
        void Update() override;
        void Render() override;
        void Removed(System::SharedPtr<Monocle::Scene> scene) override;
        
    protected:
    
        virtual ~Snapshot();
        
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    TrailManager();
    
    void Removed(System::SharedPtr<Monocle::Scene> scene) override;
    void SceneEnd(System::SharedPtr<Monocle::Scene> scene) override;
    static void Add(System::SharedPtr<Monocle::Entity> entity, Microsoft::Xna::Framework::Color color, float duration = 1.f, bool frozenUpdate = false, bool useRawDeltaTime = false);
    static void Add(System::SharedPtr<Monocle::Entity> entity, Microsoft::Xna::Framework::Vector2 scale, Microsoft::Xna::Framework::Color color, float duration = 1.f);
    static void Add(Microsoft::Xna::Framework::Vector2 position, System::SharedPtr<Monocle::Image> image, Microsoft::Xna::Framework::Color color, int32_t depth, float duration = 1.f);
    static System::SharedPtr<TrailManager::Snapshot> Add(Microsoft::Xna::Framework::Vector2 position, System::SharedPtr<Monocle::Image> sprite, System::SharedPtr<PlayerHair> hair, Microsoft::Xna::Framework::Vector2 scale, Microsoft::Xna::Framework::Color color, int32_t depth, float duration = 1.f, bool frozenUpdate = false, bool useRawDeltaTime = false);
    static void Clear();
    
protected:

    virtual ~TrailManager();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static System::SharedPtr<Microsoft::Xna::Framework::Graphics::BlendState> MaxBlendState;
    static const int32_t size;
    static const int32_t columns;
    static const int32_t rows;
    System::ArrayPtr<System::SharedPtr<TrailManager::Snapshot>> snapshots;
    System::SharedPtr<Monocle::VirtualRenderTarget> buffer;
    bool dirty;
    
    void Dispose();
    void BeforeRender();
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
};

} // namespace Celeste


