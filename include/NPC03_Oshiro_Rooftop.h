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
namespace Monocle
{
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x0200026F RID: 623
class NPC03_Oshiro_Rooftop : public NPC
{
    typedef NPC03_Oshiro_Rooftop ThisType;
    typedef NPC BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    NPC03_Oshiro_Rooftop(Microsoft::Xna::Framework::Vector2 position);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    
protected:

    virtual ~NPC03_Oshiro_Rooftop();
    
};

} // namespace Celeste


