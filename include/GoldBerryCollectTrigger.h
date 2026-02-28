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

// Token: 0x020001E5 RID: 485
class GoldBerryCollectTrigger : public Trigger
{
    typedef GoldBerryCollectTrigger ThisType;
    typedef Trigger BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    GoldBerryCollectTrigger(System::SharedPtr<EntityData> e, Microsoft::Xna::Framework::Vector2 offset);
    
protected:

    virtual ~GoldBerryCollectTrigger();
    
};

} // namespace Celeste


