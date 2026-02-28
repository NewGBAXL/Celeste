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

// Token: 0x020001C1 RID: 449
class CoreMessage : public Monocle::Entity
{
    typedef CoreMessage ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    CoreMessage(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Update() override;
    void Render() override;
    
protected:

    virtual ~CoreMessage();
    
private:

    System::String text;
    float alpha;
    
};

} // namespace Celeste


