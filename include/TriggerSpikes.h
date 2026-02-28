#pragma once

#include "Monocle/Entity.h"

namespace Celeste
{
class EntityData;
class JumpThru;
class Player;
class PlayerCollider;
class Solid;
} // namespace Celeste
namespace Monocle
{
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

// Token: 0x0200032C RID: 812
class TriggerSpikes : public Monocle::Entity
{
    typedef TriggerSpikes ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    enum class Directions
    {
        Up,
        Down,
        Left,
        Right
    };
    
    
private:

    class SpikeInfo : public System::Object, public System::Details::BoxableObjectBase
    {
        typedef SpikeInfo ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        System::SharedPtr<TriggerSpikes> Parent;
        int32_t Index;
        Microsoft::Xna::Framework::Vector2 WorldPosition;
        bool Triggered;
        float RetractTimer;
        float DelayTimer;
        float Lerp;
        float ParticleTimerOffset;
        int32_t TextureIndex;
        float TextureRotation;
        int32_t DustOutDistance;
        int32_t TentacleColor;
        float TentacleFrame;
        
        void Update();
        bool PlayerCheck();
        bool OnPlayer(System::SharedPtr<Player> player, Microsoft::Xna::Framework::Vector2 outwards);
        
        SpikeInfo();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    TriggerSpikes(Microsoft::Xna::Framework::Vector2 position, int32_t size, TriggerSpikes::Directions direction);
    TriggerSpikes(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset, TriggerSpikes::Directions dir);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void Render() override;
    
protected:

    virtual ~TriggerSpikes();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const float RetractTime;
    static const float DelayTime;
    TriggerSpikes::Directions direction;
    Microsoft::Xna::Framework::Vector2 outwards;
    Microsoft::Xna::Framework::Vector2 offset;
    System::SharedPtr<PlayerCollider> pc;
    Microsoft::Xna::Framework::Vector2 shakeOffset;
    System::ArrayPtr<TriggerSpikes::SpikeInfo> spikes;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::MTexture>>> dustTextures;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::MTexture>>> tentacleTextures;
    System::ArrayPtr<Microsoft::Xna::Framework::Color> tentacleColors;
    int32_t size;
    
    void OnShake(Microsoft::Xna::Framework::Vector2 amount);
    bool UpSafeBlockCheck(System::SharedPtr<Player> player);
    bool SideSafeBlockCheck(System::SharedPtr<Player> player);
    void OnCollide(System::SharedPtr<Player> player);
    void GetPlayerCollideIndex(System::SharedPtr<Player> player, int32_t& minIndex, int32_t& maxIndex);
    bool PlayerCheck(int32_t spikeIndex);
    static int32_t GetSize(System::SharedPtr<EntityData> data, TriggerSpikes::Directions dir);
    void RenderSpikes();
    bool IsRiding(System::SharedPtr<Solid> solid);
    bool IsRiding(System::SharedPtr<JumpThru> jumpThru);
    
};

} // namespace Celeste


