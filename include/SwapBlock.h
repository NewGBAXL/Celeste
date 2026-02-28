#pragma once

#include "Solid.h"
#include "Monocle/Entity.h"
#include "DisplacementRenderer.h"

namespace Celeste
{
class EntityData;
} // namespace Celeste
namespace FMOD
{
namespace Studio
{
class EventInstance;
} // namespace Studio
} // namespace FMOD
namespace Microsoft
{
namespace Xna
{
namespace Framework
{
class Color;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class MTexture;
class ParticleType;
class Scene;
class Sprite;
} // namespace Monocle

namespace Celeste {

// Token: 0x020002D9 RID: 729
class SwapBlock : public Solid
{
    typedef SwapBlock ThisType;
    typedef Solid BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    enum class Themes
    {
        Normal,
        Moon
    };
    
    
private:

    class PathRenderer : public Monocle::Entity
    {
        typedef PathRenderer ThisType;
        typedef Monocle::Entity BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        PathRenderer(System::SharedPtr<SwapBlock> block);
        
        void Update() override;
        void Render() override;
        
    protected:
    
        virtual ~PathRenderer();
        
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    private:
    
        System::SharedPtr<SwapBlock> block;
        System::SharedPtr<Monocle::MTexture> pathTexture;
        System::SharedPtr<Monocle::MTexture> clipTexture;
        float timer;
        
    };
    
    
public:

    static System::SharedPtr<Monocle::ParticleType> P_Move;
    Microsoft::Xna::Framework::Vector2 Direction;
    bool Swapping;
    SwapBlock::Themes Theme;
    
    SwapBlock(Microsoft::Xna::Framework::Vector2 position, float width, float height, Microsoft::Xna::Framework::Vector2 node, SwapBlock::Themes theme);
    SwapBlock(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    void Removed(System::SharedPtr<Monocle::Scene> scene) override;
    void SceneEnd(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void Render() override;
    
protected:

    virtual ~SwapBlock();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const float ReturnTime;
    Microsoft::Xna::Framework::Vector2 start;
    Microsoft::Xna::Framework::Vector2 end;
    float lerp;
    int32_t target;
    Microsoft::Xna::Framework::Rectangle moveRect;
    float speed;
    float maxForwardSpeed;
    float maxBackwardSpeed;
    float returnTimer;
    float redAlpha;
    System::ArrayPtr<std::vector<System::SharedPtr<Monocle::MTexture>>> nineSliceGreen;
    System::ArrayPtr<std::vector<System::SharedPtr<Monocle::MTexture>>> nineSliceRed;
    System::ArrayPtr<std::vector<System::SharedPtr<Monocle::MTexture>>> nineSliceTarget;
    System::SharedPtr<Monocle::Sprite> middleGreen;
    System::SharedPtr<Monocle::Sprite> middleRed;
    System::SharedPtr<SwapBlock::PathRenderer> path;
    System::SharedPtr<FMOD::Studio::EventInstance> moveSfx;
    System::SharedPtr<FMOD::Studio::EventInstance> returnSfx;
    System::SharedPtr<DisplacementRenderer::Burst> burst;
    float particlesRemainder;
    
    void OnDash(Microsoft::Xna::Framework::Vector2 direction);
    void MoveParticles(Microsoft::Xna::Framework::Vector2 normal);
    void DrawBlockStyle(Microsoft::Xna::Framework::Vector2 pos, float width, float height, System::ArrayPtr<std::vector<System::SharedPtr<Monocle::MTexture>>> ninSlice, System::SharedPtr<Monocle::Sprite> middle, Microsoft::Xna::Framework::Color color);
    
};

} // namespace Celeste


