#pragma once

#include "Monocle/Component.h"

namespace Monocle
{
class Component;
} // namespace Monocle

namespace Celeste {

// Token: 0x0200015A RID: 346
class PostUpdateHook : public Monocle::Component
{
    typedef PostUpdateHook ThisType;
    typedef Monocle::Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::Action<> OnPostUpdate;
    
    PostUpdateHook(System::Action<> onPostUpdate);
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Celeste


