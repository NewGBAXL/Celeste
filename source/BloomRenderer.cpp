#include "BloomRenderer.h"

#include <system/object_ext.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator.h>
#include <system/action.h>
#include <cstdint>

#include "SeekerBarrier.h"
#include "Monocle/VirtualRenderTarget.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Component.h"
#include "Monocle/Collider.h"
#include "Monocle/Camera.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "GFX.h"
#include "GaussianBlur.h"
#include "GameplayBuffers.h"
#include "EffectCutout.h"
#include "CustomBloom.h"
#include "BloomPoint.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(4102515997u, ::Celeste::BloomRenderer, ThisTypeBaseTypesInfo);

System::SharedPtr<Microsoft::Xna::Framework::Graphics::BlendState> BloomRenderer::BlurredScreenToMask;
System::SharedPtr<Microsoft::Xna::Framework::Graphics::BlendState> BloomRenderer::AdditiveMaskToScreen;
System::SharedPtr<Microsoft::Xna::Framework::Graphics::BlendState> BloomRenderer::CutoutBlendstate;

BloomRenderer::__StaticConstructor__ BloomRenderer::s_constructor__;

BloomRenderer::BloomRenderer() : Strength(1.f), Base(0)
{
    this->gradient = GFX::Game->idx_get(u"util/bloomgradient");
}

void BloomRenderer::Apply(System::SharedPtr<Monocle::VirtualRenderTarget> target, System::SharedPtr<Monocle::Scene> scene)
{
    if (this->Strength > 0.f)
    {
        System::SharedPtr<VirtualRenderTarget> tempA = GameplayBuffers::TempA;
        System::SharedPtr<Microsoft::Xna::Framework::Graphics::Texture2D> texture = GaussianBlur::Blur(System::ExplicitCast<Microsoft::Xna::Framework::Graphics::Texture2D>(VirtualRenderTarget::to_RenderTarget2D(target)), GameplayBuffers::TempA, GameplayBuffers::TempB, 0.f, true, Celeste::GaussianBlur::Samples::Nine, 1.f, Celeste::GaussianBlur::Direction::Both, 1.f);
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>> components = scene->get_Tracker()->GetComponents<System::SharedPtr<BloomPoint> >();
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>> components2 = scene->get_Tracker()->GetComponents<System::SharedPtr<EffectCutout> >();
        Engine::get_Instance()->get_GraphicsDevice()->SetRenderTarget(VirtualRenderTarget::to_RenderTarget2D(tempA));
        Engine::get_Instance()->get_GraphicsDevice()->Clear(Microsoft::Xna::Framework::Color::get_Transparent());
        if (this->Base < 1.f)
        {
            System::SharedPtr<Camera> camera = (System::AsCast<Celeste::Level>(scene))->Camera;
            Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend, Microsoft::Xna::Framework::Graphics::SamplerState::PointClamp, Microsoft::Xna::Framework::Graphics::DepthStencilState::None, Microsoft::Xna::Framework::Graphics::RasterizerState::CullNone, nullptr, camera->get_Matrix());
            float num = 1.f / (float)this->gradient->get_Width();
            
            {
                auto component_enumerator = (components)->GetEnumerator();
                while (component_enumerator->MoveNext())
                {
                    auto&& component = component_enumerator->get_Current();
                    
                    System::SharedPtr<BloomPoint> bloomPoint = System::AsCast<Celeste::BloomPoint>(component);
                    if (bloomPoint->Visible && bloomPoint->Radius > 0.f && bloomPoint->Alpha > 0.f)
                    {
                        this->gradient->DrawCentered(bloomPoint->get_Entity()->Position + bloomPoint->Position, Microsoft::Xna::Framework::Color::get_White() * bloomPoint->Alpha, bloomPoint->Radius * 2.f * num);
                    }
                }
            }
            
            {
                auto component2_enumerator = (scene->get_Tracker()->GetComponents<System::SharedPtr<CustomBloom> >())->GetEnumerator();
                while (component2_enumerator->MoveNext())
                {
                    auto&& component2 = component2_enumerator->get_Current();
                    
                    System::SharedPtr<CustomBloom> customBloom = System::ExplicitCast<Celeste::CustomBloom>(component2);
                    if (customBloom->Visible && customBloom->OnRenderBloom != nullptr)
                    {
                        customBloom->OnRenderBloom();
                    }
                }
            }
            
            {
                auto entity_enumerator = (scene->get_Tracker()->GetEntities<System::SharedPtr<SeekerBarrier> >())->GetEnumerator();
                while (entity_enumerator->MoveNext())
                {
                    auto&& entity = entity_enumerator->get_Current();
                    
                    Draw::Rect(entity->get_Collider(), Microsoft::Xna::Framework::Color::get_White());
                }
            }
            Draw::get_SpriteBatch()->End();
            if (components2->get_Count() > 0)
            {
                Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, BloomRenderer::CutoutBlendstate, Microsoft::Xna::Framework::Graphics::SamplerState::PointClamp, nullptr, nullptr, nullptr, camera->get_Matrix());
                
                {
                    auto component3_enumerator = (components2)->GetEnumerator();
                    while (component3_enumerator->MoveNext())
                    {
                        auto&& component3 = component3_enumerator->get_Current();
                        
                        System::SharedPtr<EffectCutout> effectCutout = System::AsCast<Celeste::EffectCutout>(component3);
                        if (effectCutout->Visible)
                        {
                            Draw::Rect((float)effectCutout->get_Left(), (float)effectCutout->get_Top(), (float)(effectCutout->get_Right() - effectCutout->get_Left()), (float)(effectCutout->get_Bottom() - effectCutout->get_Top()), Microsoft::Xna::Framework::Color::get_White() * (1.f - effectCutout->Alpha));
                        }
                    }
                }
                Draw::get_SpriteBatch()->End();
            }
        }
        Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend);
        Draw::Rect(-10.f, -10.f, 340.f, 200.f, Microsoft::Xna::Framework::Color::get_White() * this->Base);
        Draw::get_SpriteBatch()->End();
        Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, BloomRenderer::BlurredScreenToMask);
        Draw::get_SpriteBatch()->Draw(texture, Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Color::get_White());
        Draw::get_SpriteBatch()->End();
        Engine::get_Instance()->get_GraphicsDevice()->SetRenderTarget(VirtualRenderTarget::to_RenderTarget2D(target));
        Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, BloomRenderer::AdditiveMaskToScreen);
        int32_t num2 = 0;
        while ((float)num2 < this->Strength)
        {
            float scale = ((float)num2 < this->Strength - 1.f) ? 1.f : (this->Strength - (float)num2);
            Draw::get_SpriteBatch()->Draw(System::ExplicitCast<Microsoft::Xna::Framework::Graphics::Texture2D>(VirtualRenderTarget::to_RenderTarget2D(tempA)), Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Color::get_White() * scale);
            num2++;
        }
        Draw::get_SpriteBatch()->End();
    }
}

BloomRenderer::__StaticConstructor__::__StaticConstructor__()
{
    BlurredScreenToMask = [&]{ auto tmp_0 = System::MakeObject<Microsoft::Xna::Framework::Graphics::BlendState>(); tmp_0->set_ColorSourceBlend(Microsoft::Xna::Framework::Graphics::Blend::One); tmp_0->set_ColorDestinationBlend(Microsoft::Xna::Framework::Graphics::Blend::Zero); tmp_0->set_ColorBlendFunction(Microsoft::Xna::Framework::Graphics::BlendFunction::Add); tmp_0->set_AlphaSourceBlend(Microsoft::Xna::Framework::Graphics::Blend::Zero); tmp_0->set_AlphaDestinationBlend(Microsoft::Xna::Framework::Graphics::Blend::One); tmp_0->set_AlphaBlendFunction(Microsoft::Xna::Framework::Graphics::BlendFunction::Add); return tmp_0; }();
    AdditiveMaskToScreen = [&]{ auto tmp_1 = System::MakeObject<Microsoft::Xna::Framework::Graphics::BlendState>(); tmp_1->set_ColorSourceBlend(Microsoft::Xna::Framework::Graphics::Blend::SourceAlpha); tmp_1->set_ColorDestinationBlend(Microsoft::Xna::Framework::Graphics::Blend::One); tmp_1->set_ColorBlendFunction(Microsoft::Xna::Framework::Graphics::BlendFunction::Add); tmp_1->set_AlphaSourceBlend(Microsoft::Xna::Framework::Graphics::Blend::Zero); tmp_1->set_AlphaDestinationBlend(Microsoft::Xna::Framework::Graphics::Blend::One); tmp_1->set_AlphaBlendFunction(Microsoft::Xna::Framework::Graphics::BlendFunction::Add); return tmp_1; }();
    CutoutBlendstate = [&]{ auto tmp_2 = System::MakeObject<Microsoft::Xna::Framework::Graphics::BlendState>(); tmp_2->set_ColorSourceBlend(Microsoft::Xna::Framework::Graphics::Blend::One); tmp_2->set_ColorDestinationBlend(Microsoft::Xna::Framework::Graphics::Blend::One); tmp_2->set_AlphaSourceBlend(Microsoft::Xna::Framework::Graphics::Blend::One); tmp_2->set_AlphaDestinationBlend(Microsoft::Xna::Framework::Graphics::Blend::One); tmp_2->set_ColorBlendFunction(Microsoft::Xna::Framework::Graphics::BlendFunction::Min); tmp_2->set_AlphaBlendFunction(Microsoft::Xna::Framework::Graphics::BlendFunction::Min); return tmp_2; }();
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void BloomRenderer::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Renderer::GetSharedMembers(result);
    
    result.Add("Celeste::BloomRenderer::gradient", this->gradient);
}
#endif

} // namespace Celeste
