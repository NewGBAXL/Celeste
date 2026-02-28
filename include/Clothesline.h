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

// Token: 0x0200028F RID: 655
class Clothesline : public Monocle::Entity
{
    typedef Clothesline ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    Clothesline(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to);
    Clothesline(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
protected:

    virtual ~Clothesline();
    
private:

    static System::ArrayPtr<Microsoft::Xna::Framework::Color> colors;
    static Microsoft::Xna::Framework::Color lineColor;
    static Microsoft::Xna::Framework::Color pinColor;
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
};

} // namespace Celeste


