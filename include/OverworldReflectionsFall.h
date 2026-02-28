#pragma once

#include <system/shared_ptr.h>

#include "MountainCamera.h"
#include "Monocle/Scene.h"

namespace Celeste
{
class Level;
class Maddy3D;
class MountainRenderer;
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

// Token: 0x02000256 RID: 598
class OverworldReflectionsFall : public Monocle::Scene
{
    typedef OverworldReflectionsFall ThisType;
    typedef Monocle::Scene BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    OverworldReflectionsFall(System::SharedPtr<Level> returnTo, System::Action<> returnCallback);
    
    void _anonymous_method_0(System::SharedPtr<OverworldReflectionsFall> self);
    
protected:

    virtual ~OverworldReflectionsFall();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Level> returnTo;
    System::Action<> returnCallback;
    System::SharedPtr<Maddy3D> maddy;
    System::SharedPtr<MountainRenderer> mountain;
    MountainCamera startCamera;
    MountainCamera fallCamera;
    
    System::SharedPtr<System::Collections::IEnumerator> Routine();
    System::SharedPtr<System::Collections::IEnumerator> MaddyFall(float duration);
    void Return();
    
};

} // namespace Celeste


