#pragma once

#include "Trigger.h"

namespace Celeste
{
class EntityData;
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

// Token: 0x020001E3 RID: 483
class CheckpointBlockerTrigger : public Trigger
{
    typedef CheckpointBlockerTrigger ThisType;
    typedef Trigger BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    CheckpointBlockerTrigger(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
protected:

    virtual ~CheckpointBlockerTrigger();
    
};

} // namespace Celeste


