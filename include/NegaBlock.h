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

// Token: 0x02000331 RID: 817
class NegaBlock : public Solid
{
    typedef NegaBlock ThisType;
    typedef Solid BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    NegaBlock(Microsoft::Xna::Framework::Vector2 position, float width, float height);
    NegaBlock(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Render() override;
    
protected:

    virtual ~NegaBlock();
    
};

} // namespace Celeste


