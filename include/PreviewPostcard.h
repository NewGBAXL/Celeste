#pragma once

#include <system/shared_ptr.h>

#include "Monocle/Scene.h"

namespace Celeste
{
class Postcard;
} // namespace Celeste
namespace Monocle
{
class Scene;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000242 RID: 578
class PreviewPostcard : public Monocle::Scene
{
    typedef PreviewPostcard ThisType;
    typedef Monocle::Scene BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    PreviewPostcard(System::SharedPtr<Postcard> postcard);
    
    void BeforeRender() override;
    
protected:

    virtual ~PreviewPostcard();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Postcard> postcard;
    
    System::SharedPtr<System::Collections::IEnumerator> Routine(System::SharedPtr<Postcard> postcard);
    
};

} // namespace Celeste


