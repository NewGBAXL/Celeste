#pragma once

#include "Player.h"
#include "Monocle/Entity.h"

namespace Celeste
{
class EntityData;
class PlayerHair;
class PlayerSprite;
enum class PlayerSpriteMode;
} // namespace Celeste
namespace Monocle
{
class Entity;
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

// Token: 0x020001AF RID: 431
class PlayerPlayback : public Monocle::Entity
{
    typedef PlayerPlayback ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    Microsoft::Xna::Framework::Vector2 get_DashDirection();
    float get_Time();
    int32_t get_FrameIndex();
    int32_t get_FrameCount();
    
    Microsoft::Xna::Framework::Vector2 LastPosition;
    System::SharedPtr<System::Collections::Generic::List<Player::ChaserState>> Timeline;
    System::SharedPtr<PlayerSprite> Sprite;
    System::SharedPtr<PlayerHair> Hair;
    float TrimStart;
    float TrimEnd;
    float Duration;
    
    PlayerPlayback(System::SharedPtr<EntityData> e, Microsoft::Xna::Framework::Vector2 offset);
    PlayerPlayback(Microsoft::Xna::Framework::Vector2 start, PlayerSpriteMode sprite, System::SharedPtr<System::Collections::Generic::List<Player::ChaserState>> timeline);
    
    void SetFrame(int32_t index);
    void Update() override;
    
protected:

    virtual ~PlayerPlayback();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    Microsoft::Xna::Framework::Vector2 pr_DashDirection;
    
    void set_DashDirection(Microsoft::Xna::Framework::Vector2 value);
    
    Microsoft::Xna::Framework::Vector2 start;
    float time;
    int32_t index;
    float loopDelay;
    float startDelay;
    float rangeMinX;
    float rangeMaxX;
    bool ShowTrail;
    
    void Restart();
    
};

} // namespace Celeste


