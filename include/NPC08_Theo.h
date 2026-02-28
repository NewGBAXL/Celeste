#pragma once

#include "NPC.h"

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

// Token: 0x02000187 RID: 391
class NPC08_Theo : public NPC
{
    typedef NPC08_Theo ThisType;
    typedef NPC BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    NPC08_Theo(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 position);
    
protected:

    virtual ~NPC08_Theo();
    
};

} // namespace Celeste


