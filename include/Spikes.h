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
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000353 RID: 851
class Spikes : public Monocle::Entity
{
    typedef Spikes ThisType;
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
    
    
public:

    static const System::String TentacleType;
    Spikes::Directions Direction;
    Microsoft::Xna::Framework::Color EnabledColor;
    Microsoft::Xna::Framework::Color DisabledColor;
    bool VisibleWhenDisabled;
    
    Spikes(Microsoft::Xna::Framework::Vector2 position, int32_t size, Spikes::Directions direction, System::String type);
    Spikes(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset, Spikes::Directions dir);
    
    void SetSpikeColor(Microsoft::Xna::Framework::Color color);
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Render() override;
    void SetOrigins(Microsoft::Xna::Framework::Vector2 origin);
    
protected:

    virtual ~Spikes();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<PlayerCollider> pc;
    Microsoft::Xna::Framework::Vector2 imageOffset;
    int32_t size;
    System::String overrideType;
    System::String spikeType;
    
    void AddTentacle(float i);
    void OnEnable();
    void OnDisable();
    void OnShake(Microsoft::Xna::Framework::Vector2 amount);
    void OnCollide(System::SharedPtr<Player> player);
    static int32_t GetSize(System::SharedPtr<EntityData> data, Spikes::Directions dir);
    bool IsRiding(System::SharedPtr<Solid> solid);
    bool IsRiding(System::SharedPtr<JumpThru> jumpThru);
    
};

} // namespace Celeste


