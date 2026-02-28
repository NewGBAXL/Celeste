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

// Token: 0x020001A5 RID: 421
class NPC06_Theo_Ending : public NPC
{
    typedef NPC06_Theo_Ending ThisType;
    typedef NPC BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    NPC06_Theo_Ending(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Update() override;
    
protected:

    virtual ~NPC06_Theo_Ending();
    
private:

    float speedY;
    
};

} // namespace Celeste


