#pragma once

#include <cstdint>

#include "Monocle/Entity.h"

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

// Token: 0x02000343 RID: 835
class IntroCarBarrier : public Monocle::Entity
{
    typedef IntroCarBarrier ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    IntroCarBarrier(Microsoft::Xna::Framework::Vector2 position, int32_t depth, Microsoft::Xna::Framework::Color color);
    
protected:

    virtual ~IntroCarBarrier();
    
};

} // namespace Celeste


