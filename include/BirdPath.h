#pragma once

#include <system/array.h>

#include "Monocle/Entity.h"
#include "EntityID.h"

namespace Celeste
{
class EntityData;
} // namespace Celeste
namespace Monocle
{
class Camera;
class Entity;
class Scene;
class Sprite;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000180 RID: 384
class BirdPath : public Monocle::Entity
{
    typedef BirdPath ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    BirdPath(EntityID id, System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    BirdPath(EntityID id, Microsoft::Xna::Framework::Vector2 position, System::ArrayPtr<Microsoft::Xna::Framework::Vector2> nodes, bool onlyOnce, bool onlyIfLeft, float speedMult);
    
    void WaitForTrigger();
    void Trigger();
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void Render() override;
    void DebugRender(System::SharedPtr<Monocle::Camera> camera) override;
    
protected:

    virtual ~BirdPath();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    Microsoft::Xna::Framework::Vector2 start;
    System::SharedPtr<Monocle::Sprite> sprite;
    System::ArrayPtr<Microsoft::Xna::Framework::Vector2> nodes;
    Microsoft::Xna::Framework::Color trailColor;
    Microsoft::Xna::Framework::Vector2 target;
    Microsoft::Xna::Framework::Vector2 speed;
    float maxspeed;
    Microsoft::Xna::Framework::Vector2 lastTrail;
    float speedMult;
    EntityID ID;
    bool onlyOnce;
    bool onlyIfLeft;
    
    System::SharedPtr<System::Collections::IEnumerator> Routine();
    
};

} // namespace Celeste


