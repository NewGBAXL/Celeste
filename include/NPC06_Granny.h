#pragma once

#include <system/shared_ptr.h>

#include "NPC.h"

namespace Celeste
{
class EntityData;
class Hahaha;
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
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x020001A4 RID: 420
class NPC06_Granny : public NPC
{
    typedef NPC06_Granny ThisType;
    typedef NPC BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::SharedPtr<Celeste::Hahaha> Hahaha;
    
    NPC06_Granny(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 position);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    
protected:

    virtual ~NPC06_Granny();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    int32_t cutsceneIndex;
    
    void OnTalk(System::SharedPtr<Player> player);
    
};

} // namespace Celeste


