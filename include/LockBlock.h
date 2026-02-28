#pragma once

#include "Solid.h"
#include "EntityID.h"

namespace Celeste
{
class EntityData;
class Follower;
class Player;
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
class ParticleType;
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

// Token: 0x02000330 RID: 816
class LockBlock : public Solid
{
    typedef LockBlock ThisType;
    typedef Solid BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static System::SharedPtr<Monocle::ParticleType> P_Appear;
    EntityID ID;
    bool UnlockingRegistered;
    
    LockBlock(Microsoft::Xna::Framework::Vector2 position, EntityID id, bool stepMusicProgress, System::String spriteName, System::String unlock_sfx);
    LockBlock(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset, EntityID id);
    
    void _anonymous_method_0(System::SharedPtr<LockBlock> self);
    void Appear();
    
protected:

    virtual ~LockBlock();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Monocle::Sprite> sprite;
    bool opening;
    bool stepMusicProgress;
    System::String unlockSfxName;
    
    void OnPlayer(System::SharedPtr<Player> player);
    void TryOpen(System::SharedPtr<Player> player, System::SharedPtr<Follower> fol);
    System::SharedPtr<System::Collections::IEnumerator> UnlockRoutine(System::SharedPtr<Follower> fol);
    
};

} // namespace Celeste


