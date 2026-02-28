#pragma once

#include "NPC.h"

namespace Celeste
{
class EntityData;
class Player;
class TalkComponent;
} // namespace Celeste
namespace Monocle
{
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000185 RID: 389
class NPC10_Gravestone : public NPC
{
    typedef NPC10_Gravestone ThisType;
    typedef NPC BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    NPC10_Gravestone(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    
protected:

    virtual ~NPC10_Gravestone();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const System::String Flag;
    System::SharedPtr<Player> player;
    Microsoft::Xna::Framework::Vector2 boostTarget;
    System::SharedPtr<TalkComponent> talk;
    
    void Interact(System::SharedPtr<Player> player);
    
};

} // namespace Celeste


