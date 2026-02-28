#pragma once

#include <system/shared_ptr.h>

#include "Monocle/Entity.h"

namespace Celeste
{
class AreaKey;
} // namespace Celeste
namespace Monocle
{
class Entity;
class MTexture;
class Scene;
} // namespace Monocle
namespace System
{
class String;
} // namespace System

namespace Celeste {

// Token: 0x020001EE RID: 494
class ReturnMapHint : public Monocle::Entity
{
    typedef ReturnMapHint ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    ReturnMapHint();
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    static System::String GetCheckpointPreviewName(AreaKey area, System::String level);
    void Render() override;
    
protected:

    virtual ~ReturnMapHint();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Monocle::MTexture> checkpoint;
    
    System::SharedPtr<Monocle::MTexture> GetCheckpointPreview(AreaKey area, System::String level);
    
};

} // namespace Celeste


