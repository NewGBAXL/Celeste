#pragma once

#include <system/shared_ptr.h>

#include "NPC.h"

namespace Celeste
{
class GrannyLaughSfx;
class Hahaha;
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
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000266 RID: 614
class NPC00_Granny : public NPC
{
    typedef NPC00_Granny ThisType;
    typedef NPC BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::SharedPtr<Celeste::Hahaha> Hahaha;
    System::SharedPtr<GrannyLaughSfx> LaughSfx;
    
    NPC00_Granny(Microsoft::Xna::Framework::Vector2 position);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    
protected:

    virtual ~NPC00_Granny();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool talking;
    
};

} // namespace Celeste


