#pragma once

#include <system/shared_ptr.h>

#include "Monocle/Scene.h"

namespace Celeste
{
class CompleteRenderer;
class Session;
} // namespace Celeste
namespace Monocle
{
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000304 RID: 772
class SummitVignette : public Monocle::Scene
{
    typedef SummitVignette ThisType;
    typedef Monocle::Scene BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    SummitVignette(System::SharedPtr<Session> session);
    
    void _anonymous_method_0(System::SharedPtr<SummitVignette> self);
    void _anonymous_method_1(System::SharedPtr<SummitVignette> self);
    void Update() override;
    void End() override;
    
protected:

    virtual ~SummitVignette();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<CompleteRenderer> complete;
    bool slideFinished;
    System::SharedPtr<Session> session;
    bool ending;
    bool ready;
    bool addedRenderer;
    
    void LoadCompleteThread();
    
};

} // namespace Celeste


