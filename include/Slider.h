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
} // namespace Monocle

namespace Celeste {

// Token: 0x02000223 RID: 547
class Slider : public Monocle::Entity
{
    typedef Slider ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    enum class Surfaces
    {
        Floor,
        Ceiling,
        LeftWall,
        RightWall
    };
    
    
public:

    Slider(Microsoft::Xna::Framework::Vector2 position, bool clockwise, Slider::Surfaces surface);
    Slider(System::SharedPtr<EntityData> e, Microsoft::Xna::Framework::Vector2 offset);
    
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void Render() override;
    
protected:

    virtual ~Slider();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const float MaxSpeed;
    static const float Accel;
    Microsoft::Xna::Framework::Vector2 dir;
    Microsoft::Xna::Framework::Vector2 surface;
    bool foundSurfaceAfterCorner;
    bool gotOutOfWall;
    float speed;
    bool moving;
    
    void OnPlayer(System::SharedPtr<Player> Player);
    bool OnSurfaceCheck();
    bool InWallCheck();
    
};

} // namespace Celeste


