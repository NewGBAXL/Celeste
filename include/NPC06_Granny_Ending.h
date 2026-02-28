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

// Token: 0x020001A3 RID: 419
class NPC06_Granny_Ending : public NPC
{
    typedef NPC06_Granny_Ending ThisType;
    typedef NPC BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    NPC06_Granny_Ending(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 position);
    
    void Update() override;
    
protected:

    virtual ~NPC06_Granny_Ending();
    
private:

    bool talked;
    
};

} // namespace Celeste


