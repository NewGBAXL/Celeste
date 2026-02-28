#pragma once

#include <system/shared_ptr.h>

#include "Monocle/Entity.h"

namespace Celeste
{
class Player;
class TalkComponent;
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
} // namespace Monocle

namespace Celeste {

// Token: 0x020001C5 RID: 453
class OshiroLobbyBell : public Monocle::Entity
{
    typedef OshiroLobbyBell ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    OshiroLobbyBell(Microsoft::Xna::Framework::Vector2 position);
    
    void Update() override;
    
protected:

    virtual ~OshiroLobbyBell();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<TalkComponent> talker;
    
    void OnTalk(System::SharedPtr<Player> player);
    
};

} // namespace Celeste


