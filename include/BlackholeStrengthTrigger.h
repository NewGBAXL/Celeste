#pragma once

#include "Trigger.h"
#include "BlackholeBG.h"

namespace Celeste
{
class EntityData;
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

namespace Celeste {

// Token: 0x020001D0 RID: 464
class BlackholeStrengthTrigger : public Trigger
{
    typedef BlackholeStrengthTrigger ThisType;
    typedef Trigger BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    BlackholeStrengthTrigger(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void OnEnter(System::SharedPtr<Player> player) override;
    
protected:

    virtual ~BlackholeStrengthTrigger();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    BlackholeBG::Strengths strength;
    
};

} // namespace Celeste


