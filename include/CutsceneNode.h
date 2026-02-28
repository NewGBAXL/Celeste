#pragma once

#include <system/string.h>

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

// Token: 0x02000181 RID: 385
class CutsceneNode : public Monocle::Entity
{
    typedef CutsceneNode ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::String Name;
    
    CutsceneNode(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    static System::SharedPtr<CutsceneNode> Find(System::String name);
    
protected:

    virtual ~CutsceneNode();
    
};

} // namespace Celeste


