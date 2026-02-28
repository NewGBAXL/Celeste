#pragma once

#include <system/string.h>

#include "Actor.h"

namespace Celeste
{
class CollisionData;
class EntityData;
class LightOcclude;
class Player;
class Solid;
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
class Sprite;
} // namespace Monocle

namespace Celeste {

// Token: 0x020002C8 RID: 712
class Door : public Actor
{
    typedef Door ThisType;
    typedef Actor BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    Door(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    bool IsRiding(System::SharedPtr<Solid> solid) override;
    void Open(float x);
    void Update() override;
    
protected:

    void OnSquish(CollisionData data) override;
    
    virtual ~Door();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Monocle::Sprite> sprite;
    System::String openSfx;
    System::String closeSfx;
    System::SharedPtr<LightOcclude> occlude;
    bool disabled;
    
    void HitPlayer(System::SharedPtr<Player> player);
    
};

} // namespace Celeste


