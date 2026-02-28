#pragma once

#include <system/string.h>

#include "Trigger.h"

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

// Token: 0x020002DC RID: 732
class AltMusicTrigger : public Trigger
{
    typedef AltMusicTrigger ThisType;
    typedef Trigger BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::String Track;
    bool ResetOnLeave;
    
    AltMusicTrigger(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void OnEnter(System::SharedPtr<Player> player) override;
    void OnLeave(System::SharedPtr<Player> player) override;
    
protected:

    virtual ~AltMusicTrigger();
    
};

} // namespace Celeste


