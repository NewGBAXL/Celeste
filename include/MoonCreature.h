#pragma once

#include "Monocle/Entity.h"

namespace Celeste
{
class EntityData;
class Player;
} // namespace Celeste
namespace Monocle
{
class Entity;
class Scene;
class Sprite;
} // namespace Monocle

namespace Celeste {

// Token: 0x020001B5 RID: 437
class MoonCreature : public Monocle::Entity
{
    typedef MoonCreature ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class TrailNode : public System::Object, public System::Details::BoxableObjectBase
    {
        typedef TrailNode ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        Microsoft::Xna::Framework::Vector2 Position;
        Microsoft::Xna::Framework::Color Color;
        
        TrailNode();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    MoonCreature(Microsoft::Xna::Framework::Vector2 position);
    MoonCreature(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void Render() override;
    
protected:

    virtual ~MoonCreature();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::ArrayPtr<MoonCreature::TrailNode> trail;
    Microsoft::Xna::Framework::Vector2 start;
    Microsoft::Xna::Framework::Vector2 target;
    float targetTimer;
    Microsoft::Xna::Framework::Vector2 speed;
    Microsoft::Xna::Framework::Vector2 bump;
    System::SharedPtr<Player> following;
    Microsoft::Xna::Framework::Vector2 followingOffset;
    float followingTime;
    Microsoft::Xna::Framework::Color OrbColor;
    Microsoft::Xna::Framework::Color CenterColor;
    System::SharedPtr<Monocle::Sprite> Sprite;
    static const float Acceleration;
    static const float FollowAcceleration;
    static const float MaxSpeed;
    static const float MaxFollowSpeed;
    static const float MaxFollowDistance;
    int32_t spawn;
    Microsoft::Xna::Framework::Rectangle originLevelBounds;
    
    void OnPlayer(System::SharedPtr<Player> player);
    void GetFollowOffset();
    void GetRandomTarget();
    
};

} // namespace Celeste


