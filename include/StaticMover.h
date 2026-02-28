#pragma once

#include <system/func.h>

#include "Solid.h"
#include "Platform.h"
#include "Monocle/Component.h"
#include "JumpThru.h"

namespace Monocle
{
class Component;
} // namespace Monocle

namespace Celeste {

// Token: 0x0200033B RID: 827
class StaticMover : public Monocle::Component
{
    typedef StaticMover ThisType;
    typedef Monocle::Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::Func<System::SharedPtr<Solid>, bool> SolidChecker;
    System::Func<System::SharedPtr<JumpThru>, bool> JumpThruChecker;
    System::Action<Microsoft::Xna::Framework::Vector2> OnMove;
    System::Action<Microsoft::Xna::Framework::Vector2> OnShake;
    System::Action<System::SharedPtr<Celeste::Platform>> OnAttach;
    System::Action<> OnDestroy;
    System::Action<> OnDisable;
    System::Action<> OnEnable;
    System::SharedPtr<Celeste::Platform> Platform;
    
    StaticMover();
    
    void Destroy();
    void Shake(Microsoft::Xna::Framework::Vector2 amount);
    void Move(Microsoft::Xna::Framework::Vector2 amount);
    bool IsRiding(System::SharedPtr<Solid> solid);
    bool IsRiding(System::SharedPtr<JumpThru> jumpThru);
    void TriggerPlatform();
    void Disable();
    void Enable();
    
protected:

    virtual ~StaticMover();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Celeste


