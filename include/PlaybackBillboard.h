#pragma once

#include "Monocle/Entity.h"

namespace Celeste
{
class EntityData;
} // namespace Celeste
namespace Microsoft
{
namespace Xna
{
namespace Framework
{
class Rectangle;
class Vector2;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Entity;
class MTexture;
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x0200017E RID: 382
class PlaybackBillboard : public Monocle::Entity
{
    typedef PlaybackBillboard ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class FG : public Monocle::Entity
    {
        typedef FG ThisType;
        typedef Monocle::Entity BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        System::SharedPtr<PlaybackBillboard> Parent;
        
        FG(System::SharedPtr<PlaybackBillboard> parent);
        
        void Render() override;
        
    protected:
    
        virtual ~FG();
        
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    static const int32_t BGDepth;
    static Microsoft::Xna::Framework::Color BackgroundColor;
    uint32_t Seed;
    
    PlaybackBillboard(System::SharedPtr<EntityData> e, Microsoft::Xna::Framework::Vector2 offset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void Render() override;
    static void DrawNoise(Microsoft::Xna::Framework::Rectangle bounds, uint32_t& seed, Microsoft::Xna::Framework::Color color);
    
protected:

    virtual ~PlaybackBillboard();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::ArrayPtr<std::vector<System::SharedPtr<Monocle::MTexture>>> tiles;
    
    void AutoTile(int32_t x, int32_t y);
    void Tile(int32_t x, int32_t y, System::SharedPtr<Monocle::MTexture> tile);
    bool Empty(int32_t x, int32_t y);
    void RenderBloom();
    static uint32_t PseudoRand(uint32_t& seed);
    static float PseudoRandRange(uint32_t& seed, float min, float max);
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
};

} // namespace Celeste


