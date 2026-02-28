#pragma once

#include <system/string.h>
#include <cstdint>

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

// Token: 0x020002DD RID: 733
class MusicTrigger : public Trigger
{
    typedef MusicTrigger ThisType;
    typedef Trigger BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::String Track;
    bool SetInSession;
    bool ResetOnLeave;
    int32_t Progress;
    
    MusicTrigger(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void OnEnter(System::SharedPtr<Player> player) override;
    void OnLeave(System::SharedPtr<Player> player) override;
    
protected:

    virtual ~MusicTrigger();
    
private:

    System::String oldTrack;
    
};

} // namespace Celeste


