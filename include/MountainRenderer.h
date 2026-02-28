#pragma once

#include <system/shared_ptr.h>
#include <system/nullable.h>
#include <system/action.h>
#include <cstdint>

#include "MountainCamera.h"
#include "Monocle/Renderer.h"

namespace Celeste
{
class MountainModel;
} // namespace Celeste
namespace Monocle
{
class Scene;
} // namespace Monocle
namespace System
{
class String;
} // namespace System

namespace Celeste {

// Token: 0x020002F8 RID: 760
class MountainRenderer : public Monocle::Renderer
{
    typedef MountainRenderer ThisType;
    typedef Monocle::Renderer BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    MountainCamera get_Camera();
    bool get_Animating();
    int32_t get_Area();
    
    bool ForceNearFog;
    System::Action<> OnEaseEnd;
    static Microsoft::Xna::Framework::Vector3 RotateLookAt;
    MountainCamera UntiltedCamera;
    System::SharedPtr<MountainModel> Model;
    bool AllowUserRotation;
    
    MountainRenderer();
    
    void Dispose();
    void Update(System::SharedPtr<Monocle::Scene> scene) override;
    void BeforeRender(System::SharedPtr<Monocle::Scene> scene) override;
    void Render(System::SharedPtr<Monocle::Scene> scene) override;
    void SnapCamera(int32_t area, MountainCamera transform, bool targetRotate = false);
    void SnapState(int32_t state);
    float EaseCamera(int32_t area, MountainCamera transform, System::Nullable<float> duration = nullptr, bool nearTarget = true, bool targetRotate = false);
    void EaseState(int32_t state);
    void GotoRotationMode();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool pr_Animating;
    
    void set_Animating(bool value);
    
    int32_t pr_Area;
    
    void set_Area(int32_t value);
    
    static const float rotateDistance;
    static const float rotateYPosition;
    bool rotateAroundCenter;
    bool rotateAroundTarget;
    float rotateAroundTargetDistance;
    float rotateTimer;
    static const float DurationDivisor;
    Microsoft::Xna::Framework::Vector2 userOffset;
    bool inFreeCameraDebugMode;
    float percent;
    float duration;
    MountainCamera easeCameraFrom;
    MountainCamera easeCameraTo;
    float easeCameraRotationAngleTo;
    float timer;
    float door;
    
    Microsoft::Xna::Framework::Vector3 GetBetween(Microsoft::Xna::Framework::Vector3 from, Microsoft::Xna::Framework::Vector3 to, float ease);
    float GetDuration(MountainCamera from, MountainCamera to);
    void PlayWhoosh(int32_t from, int32_t to);
    System::String GetCameraString();
    
};

} // namespace Celeste


