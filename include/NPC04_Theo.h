#pragma once

#include "NPC.h"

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

// Token: 0x02000274 RID: 628
class NPC04_Theo : public NPC
{
    typedef NPC04_Theo ThisType;
    typedef NPC BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    NPC04_Theo(Microsoft::Xna::Framework::Vector2 position);
    
    void Update() override;
    
protected:

    virtual ~NPC04_Theo();
    
private:

    bool started;
    
};

} // namespace Celeste


