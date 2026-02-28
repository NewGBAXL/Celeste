#pragma once

#include "Monocle/Entity.h"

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
namespace Monocle
{
class Entity;
} // namespace Monocle

namespace Celeste {

// Token: 0x020001E7 RID: 487
class LookoutBlocker : public Monocle::Entity
{
    typedef LookoutBlocker ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    LookoutBlocker(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
protected:

    virtual ~LookoutBlocker();
    
};

} // namespace Celeste


