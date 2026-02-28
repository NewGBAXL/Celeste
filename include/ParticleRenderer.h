#pragma once

#include <system/array.h>

#include "Monocle/Renderer.h"

namespace Monocle
{
class ParticleSystem;
class Scene;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class List;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000294 RID: 660
class ParticleRenderer : public Monocle::Renderer
{
    typedef ParticleRenderer ThisType;
    typedef Monocle::Renderer BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::ParticleSystem>>> Systems;
    
    ParticleRenderer(const System::ArrayPtr<System::SharedPtr<Monocle::ParticleSystem>>& system);
    
    void Update(System::SharedPtr<Monocle::Scene> scene) override;
    void Render(System::SharedPtr<Monocle::Scene> scene) override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Celeste


