#include "MirrorSurfaces.h"

#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/math.h>
#include <system/comparison.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator.h>
#include <functional>

#include "Tags.h"
#include "Monocle/VirtualRenderTarget.h"
#include "Monocle/VirtualContent.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Component.h"
#include "Monocle/BitTag.h"
#include "MirrorSurface.h"
#include "MirrorReflection.h"
#include "Level.h"
#include "GFX.h"
#include "GameplayBuffers.h"
#include "BeforeRenderHook.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(128394318u, ::Celeste::MirrorSurfaces, ThisTypeBaseTypesInfo);

const int32_t MirrorSurfaces::MaxMirrorOffset = 32;

MirrorSurfaces::MirrorSurfaces() : hasReflections(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Depth(9490);
    Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::Global));
    Monocle::Entity::Add(System::MakeObject<BeforeRenderHook>(static_cast<System::Action<>>(System::Delegate<void()>(&MirrorSurfaces::BeforeRender, this))));
}

void MirrorSurfaces::BeforeRender()
{
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>> components = Monocle::Entity::get_Scene()->get_Tracker()->GetComponents<System::SharedPtr<MirrorReflection> >();
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>> components2 = Monocle::Entity::get_Scene()->get_Tracker()->GetComponents<System::SharedPtr<MirrorSurface> >();
    if (this->hasReflections = (components2->get_Count() > 0 && components->get_Count() > 0))
    {
        if (this->target == nullptr)
        {
            this->target = VirtualContent::CreateRenderTarget(u"mirror-surfaces", 320, 180, false, true, 0);
        }
        Microsoft::Xna::Framework::Matrix transformMatrix = Microsoft::Xna::Framework::Matrix::CreateTranslation(32.f, 32.f, 0.f) * level->Camera->Matrix;
        components->Sort(static_cast<System::Comparison<System::SharedPtr<Component>>>(static_cast<std::function<int32_t(System::SharedPtr<Component> a, System::SharedPtr<Component> b)>>([](System::SharedPtr<Component> a, System::SharedPtr<Component> b) -> int32_t
        {
            return b->get_Entity()->get_Depth() - a->get_Entity()->get_Depth();
        })), true);
        Engine::get_Graphics()->get_GraphicsDevice()->SetRenderTarget(VirtualRenderTarget::to_RenderTarget2D(GameplayBuffers::MirrorSources));
        Engine::get_Graphics()->get_GraphicsDevice()->Clear(Microsoft::Xna::Framework::Color::get_Transparent());
        Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend, Microsoft::Xna::Framework::Graphics::SamplerState::PointClamp, Microsoft::Xna::Framework::Graphics::DepthStencilState::None, Microsoft::Xna::Framework::Graphics::RasterizerState::CullNone, nullptr, transformMatrix);
        
        {
            auto component_enumerator = (components)->GetEnumerator();
            while (component_enumerator->MoveNext())
            {
                auto&& component = component_enumerator->get_Current();
                
                System::SharedPtr<MirrorReflection> mirrorReflection = System::ExplicitCast<Celeste::MirrorReflection>(component);
                if ((mirrorReflection->get_Entity()->Visible || mirrorReflection->IgnoreEntityVisible) && mirrorReflection->Visible)
                {
                    mirrorReflection->IsRendering = true;
                    mirrorReflection->get_Entity()->Render();
                    mirrorReflection->IsRendering = false;
                }
            }
        }
        Draw::get_SpriteBatch()->End();
        Engine::get_Graphics()->get_GraphicsDevice()->SetRenderTarget(VirtualRenderTarget::to_RenderTarget2D(GameplayBuffers::MirrorMasks));
        Engine::get_Graphics()->get_GraphicsDevice()->Clear(Microsoft::Xna::Framework::Color::get_Transparent());
        Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend, Microsoft::Xna::Framework::Graphics::SamplerState::PointClamp, nullptr, Microsoft::Xna::Framework::Graphics::RasterizerState::CullNone, nullptr, transformMatrix);
        
        {
            auto component2_enumerator = (components2)->GetEnumerator();
            while (component2_enumerator->MoveNext())
            {
                auto&& component2 = component2_enumerator->get_Current();
                
                System::SharedPtr<MirrorSurface> mirrorSurface = System::ExplicitCast<Celeste::MirrorSurface>(component2);
                if (mirrorSurface->Visible && mirrorSurface->OnRender != nullptr)
                {
                    mirrorSurface->OnRender();
                }
            }
        }
        Draw::get_SpriteBatch()->End();
        Engine::get_Graphics()->get_GraphicsDevice()->SetRenderTarget(VirtualRenderTarget::to_RenderTarget2D(this->target));
        Engine::get_Graphics()->get_GraphicsDevice()->Clear(Microsoft::Xna::Framework::Color::get_Transparent());
        Engine::get_Graphics()->get_GraphicsDevice()->get_Textures()->idx_set(1, System::ExplicitCast<Microsoft::Xna::Framework::Graphics::Texture>(VirtualRenderTarget::to_RenderTarget2D(GameplayBuffers::MirrorSources)));
        GFX::FxMirrors->get_Parameters()->idx_get(u"pixel")->SetValue(Microsoft::Xna::Framework::Vector2(1.f / (float)GameplayBuffers::MirrorMasks->get_Width(), 1.f / (float)GameplayBuffers::MirrorMasks->get_Height()));
        Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend, Microsoft::Xna::Framework::Graphics::SamplerState::PointClamp, nullptr, nullptr, GFX::FxMirrors, Microsoft::Xna::Framework::Matrix::get_Identity());
        Draw::get_SpriteBatch()->Draw(System::ExplicitCast<Microsoft::Xna::Framework::Graphics::Texture2D>(VirtualRenderTarget::to_RenderTarget2D(GameplayBuffers::MirrorMasks)), Microsoft::Xna::Framework::Vector2(-32.f, -32.f), Microsoft::Xna::Framework::Color::get_White());
        Draw::get_SpriteBatch()->End();
    }
}

void MirrorSurfaces::Render()
{
    if (this->hasReflections)
    {
        Microsoft::Xna::Framework::Vector2 position = this->FlooredCamera();
        Draw::get_SpriteBatch()->Draw(System::ExplicitCast<Microsoft::Xna::Framework::Graphics::Texture2D>(VirtualRenderTarget::to_RenderTarget2D(this->target)), position, Microsoft::Xna::Framework::Color::get_White() * 0.5f);
    }
}

Microsoft::Xna::Framework::Vector2 MirrorSurfaces::FlooredCamera()
{
    Microsoft::Xna::Framework::Vector2 position = (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Camera->Position;
    position.X = (float)((int32_t)System::Math::Floor((double)position.X));
    position.Y = (float)((int32_t)System::Math::Floor((double)position.Y));
    return position;
}

void MirrorSurfaces::Removed(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Removed(scene);
    this->Dispose();
}

void MirrorSurfaces::SceneEnd(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::SceneEnd(scene);
    this->Dispose();
}

void MirrorSurfaces::Dispose()
{
    if (this->target != nullptr && !this->target->get_IsDisposed())
    {
        this->target->Dispose();
    }
    this->target.reset();
}

MirrorSurfaces::~MirrorSurfaces()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void MirrorSurfaces::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::MirrorSurfaces::target", this->target);
}
#endif

} // namespace Celeste
