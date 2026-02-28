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

// Token: 0x0200026A RID: 618
class NPC03_Oshiro_Breakdown : public NPC
{
    typedef NPC03_Oshiro_Breakdown ThisType;
    typedef NPC BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    NPC03_Oshiro_Breakdown(Microsoft::Xna::Framework::Vector2 position);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    
protected:

    virtual ~NPC03_Oshiro_Breakdown();
    
private:

    bool talked;
    
};

} // namespace Celeste


