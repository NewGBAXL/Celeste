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

// Token: 0x0200034D RID: 845
class MusicFadeTrigger : public Trigger
{
    typedef MusicFadeTrigger ThisType;
    typedef Trigger BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    bool LeftToRight;
    float FadeA;
    float FadeB;
    System::String Parameter;
    
    MusicFadeTrigger(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void OnStay(System::SharedPtr<Player> player) override;
    
protected:

    virtual ~MusicFadeTrigger();
    
};

} // namespace Celeste


