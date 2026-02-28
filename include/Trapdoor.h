#pragma once

#include <system/shared_ptr.h>

#include "Monocle/Entity.h"

namespace Celeste
{
class EntityData;
class LightOcclude;
class Player;
class PlayerCollider;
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

// Token: 0x020002CE RID: 718
class Trapdoor : public Monocle::Entity
{
    typedef Trapdoor ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    Trapdoor(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
protected:

    virtual ~Trapdoor();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Monocle::Sprite> sprite;
    System::SharedPtr<PlayerCollider> playerCollider;
    System::SharedPtr<LightOcclude> occluder;
    
    void Open(System::SharedPtr<Player> player);
    System::SharedPtr<System::Collections::IEnumerator> OpenFromBottom();
    
};

} // namespace Celeste


