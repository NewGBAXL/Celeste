#pragma once

#include <system/shared_ptr.h>

#include "Session.h"
#include "Monocle/Entity.h"

namespace Celeste
{
class EntityData;
class Player;
class Session;
} // namespace Celeste
namespace Microsoft
{
namespace Xna
{
namespace Framework
{
class Vector2;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Entity;
class Scene;
class Sprite;
} // namespace Monocle

namespace Celeste {

// Token: 0x020001A7 RID: 423
class CoreModeToggle : public Monocle::Entity
{
    typedef CoreModeToggle ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    CoreModeToggle(Microsoft::Xna::Framework::Vector2 position, bool onlyFire, bool onlyIce, bool persistent);
    CoreModeToggle(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    
protected:

    virtual ~CoreModeToggle();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool get_Usable();
    
    static const float Cooldown;
    bool iceMode;
    float cooldownTimer;
    bool onlyFire;
    bool onlyIce;
    bool persistent;
    bool playSounds;
    System::SharedPtr<Monocle::Sprite> sprite;
    
    void OnChangeMode(Session::CoreModes mode);
    void SetSprite(bool animate);
    void OnPlayer(System::SharedPtr<Player> player);
    
};

} // namespace Celeste


