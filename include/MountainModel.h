#pragma once

#include <system/idisposable.h>
#include <system/array.h>
#include <cstdint>

#include "MountainCamera.h"

namespace Celeste
{
class MountainState;
class Ring;
} // namespace Celeste
namespace Microsoft
{
namespace Xna
{
namespace Framework
{
namespace Graphics
{
class IndexBuffer;
class RasterizerState;
class Texture2D;
class VertexBuffer;
} // namespace Graphics
class Matrix;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Component;
class Scene;
class VirtualRenderTarget;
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

// Token: 0x02000254 RID: 596
class MountainModel : public System::IDisposable
{
    typedef MountainModel ThisType;
    typedef System::IDisposable BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    MountainCamera Camera;
    Microsoft::Xna::Framework::Vector3 Forward;
    float SkyboxOffset;
    bool LockBufferResizing;
    static System::SharedPtr<Microsoft::Xna::Framework::Graphics::RasterizerState> MountainRasterizer;
    static System::SharedPtr<Microsoft::Xna::Framework::Graphics::RasterizerState> CullNoneRasterizer;
    static System::SharedPtr<Microsoft::Xna::Framework::Graphics::RasterizerState> CullCCRasterizer;
    static System::SharedPtr<Microsoft::Xna::Framework::Graphics::RasterizerState> CullCRasterizer;
    Microsoft::Xna::Framework::Vector3 CoreWallPosition;
    float NearFogAlpha;
    float StarEase;
    float SnowStretch;
    float SnowSpeedAddition;
    float SnowForceFloat;
    System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Graphics::VertexPositionColor>> DebugPoints;
    bool DrawDebugPoints;
    
    MountainModel();
    
    void SnapState(int32_t state);
    void EaseState(int32_t state);
    void Update();
    void ResetRenderTargets();
    void ResetBillboardBuffers();
    void Dispose() override;
    void DisposeTargets();
    void DisposeBillboardBuffers();
    void BeforeRender(System::SharedPtr<Monocle::Scene> scene);
    void Render();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Monocle::VirtualRenderTarget> buffer;
    System::SharedPtr<Monocle::VirtualRenderTarget> blurA;
    System::SharedPtr<Monocle::VirtualRenderTarget> blurB;
    int32_t currState;
    int32_t nextState;
    int32_t targetState;
    float easeState;
    System::ArrayPtr<System::SharedPtr<MountainState>> mountainStates;
    System::SharedPtr<Microsoft::Xna::Framework::Graphics::VertexBuffer> billboardVertices;
    System::SharedPtr<Microsoft::Xna::Framework::Graphics::IndexBuffer> billboardIndices;
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColorTexture> billboardInfo;
    System::ArrayPtr<System::SharedPtr<Microsoft::Xna::Framework::Graphics::Texture2D>> billboardTextures;
    System::SharedPtr<Ring> fog;
    System::SharedPtr<Ring> fog2;
    System::SharedPtr<Ring> starsky;
    System::SharedPtr<Ring> starfog;
    System::SharedPtr<Ring> stardots0;
    System::SharedPtr<Ring> starstream0;
    System::SharedPtr<Ring> starstream1;
    System::SharedPtr<Ring> starstream2;
    bool ignoreCameraRotation;
    Microsoft::Xna::Framework::Quaternion lastCameraRotation;
    Microsoft::Xna::Framework::Vector3 starCenter;
    float birdTimer;
    
    void DrawBillboards(Microsoft::Xna::Framework::Matrix matrix, System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::Component>>> billboards);
    void DrawBillboardBatch(System::SharedPtr<Microsoft::Xna::Framework::Graphics::Texture2D> texture, int32_t offset, int32_t sprites);
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
};

} // namespace Celeste


