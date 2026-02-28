#pragma once

#include <system/shared_ptr.h>

#include "Monocle/Component.h"

namespace Monocle
{
class Component;
class Sprite;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000157 RID: 343
class GrannyLaughSfx : public Monocle::Component
{
    typedef GrannyLaughSfx ThisType;
    typedef Monocle::Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    bool FirstPlay;
    
    GrannyLaughSfx(System::SharedPtr<Monocle::Sprite> sprite);
    
    void Update() override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Monocle::Sprite> sprite;
    bool ready;
    
};

} // namespace Celeste


