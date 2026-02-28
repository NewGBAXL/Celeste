#pragma once

#include <system/shared_ptr.h>

#include "Monocle/Component.h"

namespace Monocle
{
class Component;
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x0200018C RID: 396
class CameraLocker : public Monocle::Component
{
    typedef CameraLocker ThisType;
    typedef Monocle::Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static const float UpwardMaxYOffset;
    System::SharedPtr<Level::CameraLockModes> LockMode;
    float MaxXOffset;
    float MaxYOffset;
    
    CameraLocker(System::SharedPtr<Level::CameraLockModes> lockMode, float maxXOffset, float maxYOffset);
    
    void EntityAdded(System::SharedPtr<Monocle::Scene> scene) override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Celeste


