#pragma once

#include <system/array.h>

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

// Token: 0x0200028E RID: 654
class CliffFlags : public Monocle::Entity
{
    typedef CliffFlags ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    CliffFlags(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to);
    CliffFlags(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
protected:

    virtual ~CliffFlags();
    
private:

    static System::ArrayPtr<Microsoft::Xna::Framework::Color> colors;
    static Microsoft::Xna::Framework::Color lineColor;
    static Microsoft::Xna::Framework::Color pinColor;
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
};

} // namespace Celeste


