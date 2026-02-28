#pragma once

#include "Monocle/Entity.h"

namespace Celeste
{
class WaveDashPage;
} // namespace Celeste
namespace FMOD
{
namespace Studio
{
class EventInstance;
} // namespace Studio
} // namespace FMOD
namespace Microsoft
{
namespace Xna
{
namespace Framework
{
namespace Graphics
{
class Texture;
} // namespace Graphics
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Atlas;
class Entity;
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
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x020001DE RID: 478
class WaveDashPresentation : public Monocle::Entity
{
    typedef WaveDashPresentation ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    bool get_Viewing();
    System::SharedPtr<Monocle::Atlas> get_Gfx();
    bool get_ShowInput();
    
    Microsoft::Xna::Framework::Vector2 ScaleInPoint;
    int32_t ScreenWidth;
    int32_t ScreenHeight;
    
    WaveDashPresentation(System::SharedPtr<FMOD::Studio::EventInstance> usingSfx = nullptr);
    
    void Update() override;
    void Render() override;
    void Removed(System::SharedPtr<Monocle::Scene> scene) override;
    void SceneEnd(System::SharedPtr<Monocle::Scene> scene) override;
    static float PseudoRandRange(uint32_t& seed, float min, float max);
    
protected:

    virtual ~WaveDashPresentation();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool pr_Viewing;
    
    void set_Viewing(bool value);
    
    System::SharedPtr<Monocle::Atlas> pr_Gfx;
    
    void set_Gfx(System::SharedPtr<Monocle::Atlas> value);
    System::SharedPtr<WaveDashPage> get_PrevPage();
    System::SharedPtr<WaveDashPage> get_CurrPage();
    
    float ease;
    bool loading;
    float waitingForInputTime;
    System::SharedPtr<Monocle::VirtualRenderTarget> screenBuffer;
    System::SharedPtr<Monocle::VirtualRenderTarget> prevPageBuffer;
    System::SharedPtr<Monocle::VirtualRenderTarget> currPageBuffer;
    int32_t pageIndex;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<WaveDashPage>>> pages;
    float pageEase;
    bool pageTurning;
    bool pageUpdating;
    bool waitingForPageTurn;
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColorTexture> verts;
    System::SharedPtr<FMOD::Studio::EventInstance> usingSfx;
    
    void LoadingThread();
    System::SharedPtr<System::Collections::IEnumerator> Routine();
    System::SharedPtr<System::Collections::IEnumerator> TurnPage(float duration);
    void BeforeRender();
    void RenderQuad(System::SharedPtr<Microsoft::Xna::Framework::Graphics::Texture> texture, float ease, float rotation);
    void Dispose();
    static uint32_t PseudoRand(uint32_t& seed);
    
};

} // namespace Celeste


