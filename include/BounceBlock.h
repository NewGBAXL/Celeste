#pragma once

#include <system/shared_ptr.h>

#include "Solid.h"
#include "Session.h"
#include "Monocle/Entity.h"

namespace Celeste
{
class EntityData;
class Player;
class Session;
} // namespace Celeste
namespace Monocle
{
class Image;
class MTexture;
class ParticleType;
class Scene;
class Sprite;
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

// Token: 0x02000141 RID: 321
class BounceBlock : public Solid
{
    typedef BounceBlock ThisType;
    typedef Solid BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    enum class States
    {
        Waiting,
        WindingUp,
        Bouncing,
        BounceEnd,
        Broken
    };
    
    
private:

    class RespawnDebris : public Monocle::Entity
    {
        typedef RespawnDebris ThisType;
        typedef Monocle::Entity BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        System::SharedPtr<BounceBlock::RespawnDebris> Init(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to, bool ice, float duration);
        void Update() override;
        void Render() override;
        
        RespawnDebris();
        
    protected:
    
        virtual ~RespawnDebris();
        
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    private:
    
        System::SharedPtr<Monocle::Image> sprite;
        Microsoft::Xna::Framework::Vector2 from;
        Microsoft::Xna::Framework::Vector2 to;
        float percent;
        float duration;
        
    };
    
    class BreakDebris : public Monocle::Entity
    {
        typedef BreakDebris ThisType;
        typedef Monocle::Entity BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        System::SharedPtr<BounceBlock::BreakDebris> Init(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 direction, bool ice);
        void Update() override;
        void Render() override;
        
        BreakDebris();
        
    protected:
    
        virtual ~BreakDebris();
        
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    private:
    
        System::SharedPtr<Monocle::Image> sprite;
        Microsoft::Xna::Framework::Vector2 speed;
        float percent;
        float duration;
        
    };
    
    
public:

    static System::SharedPtr<Monocle::ParticleType> P_Reform;
    static System::SharedPtr<Monocle::ParticleType> P_FireBreak;
    static System::SharedPtr<Monocle::ParticleType> P_IceBreak;
    
    BounceBlock(Microsoft::Xna::Framework::Vector2 position, float width, float height);
    BounceBlock(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Render() override;
    void _anonymous_method_0(System::SharedPtr<BounceBlock> self);
    void Update() override;
    
protected:

    virtual ~BounceBlock();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const float WindUpDelay;
    static const float WindUpDist;
    static const float IceWindUpDist;
    static const float BounceDist;
    static const float LiftSpeedXMult;
    static const float RespawnTime;
    static const float WallPushTime;
    static const float BounceEndTime;
    Microsoft::Xna::Framework::Vector2 bounceDir;
    BounceBlock::States state;
    Microsoft::Xna::Framework::Vector2 startPos;
    float moveSpeed;
    float windUpStartTimer;
    float windUpProgress;
    bool iceMode;
    bool iceModeNext;
    float respawnTimer;
    float bounceEndTimer;
    Microsoft::Xna::Framework::Vector2 bounceLift;
    float reappearFlash;
    bool reformed;
    Microsoft::Xna::Framework::Vector2 debrisDirection;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::Image>>> hotImages;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::Image>>> coldImages;
    System::SharedPtr<Monocle::Sprite> hotCenterSprite;
    System::SharedPtr<Monocle::Sprite> coldCenterSprite;
    
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::Image>>> BuildSprite(System::SharedPtr<Monocle::MTexture> source);
    void ToggleSprite();
    void OnChangeMode(Session::CoreModes coreMode);
    void CheckModeChange();
    void ReformParticles();
    System::SharedPtr<Player> WindUpPlayerCheck();
    void ShakeOffPlayer(Microsoft::Xna::Framework::Vector2 liftSpeed);
    void Break();
    
};

} // namespace Celeste


