#pragma once

#include "Solid.h"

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

// Token: 0x0200032E RID: 814
class InvisibleBarrier : public Solid
{
    typedef InvisibleBarrier ThisType;
    typedef Solid BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    InvisibleBarrier(Microsoft::Xna::Framework::Vector2 position, float width, float height);
    InvisibleBarrier(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Update() override;
    
protected:

    virtual ~InvisibleBarrier();
    
};

} // namespace Celeste


