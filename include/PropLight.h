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
class Color;
class Vector2;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Entity;
} // namespace Monocle

namespace Celeste {

// Token: 0x020002CA RID: 714
class PropLight : public Monocle::Entity
{
    typedef PropLight ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    PropLight(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, float alpha);
    PropLight(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
protected:

    virtual ~PropLight();
    
};

} // namespace Celeste


