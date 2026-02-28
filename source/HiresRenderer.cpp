#include "HiresRenderer.h"

#include <system/object_ext.h>

#include "Monocle/VirtualRenderTarget.h"
#include "Monocle/Scene.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Celeste.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3513166073u, ::Celeste::HiresRenderer, ThisTypeBaseTypesInfo);

System::SharedPtr<Monocle::VirtualRenderTarget> HiresRenderer::get_Buffer()
{
    return Celeste::Celeste::HudTarget;
}

bool HiresRenderer::get_DrawToBuffer()
{
    return HiresRenderer::get_Buffer() != nullptr && (Engine::get_ViewWidth() < 1920 || Engine::get_ViewHeight() < 1080);
}

void HiresRenderer::BeginRender(System::SharedPtr<Microsoft::Xna::Framework::Graphics::BlendState> blend /* = nullptr*/, System::SharedPtr<Microsoft::Xna::Framework::Graphics::SamplerState> sampler /* = nullptr*/)
{
    if (blend == nullptr)
    {
        blend = Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend;
    }
    if (sampler == nullptr)
    {
        sampler = Microsoft::Xna::Framework::Graphics::SamplerState::LinearClamp;
    }
    Microsoft::Xna::Framework::Matrix transformMatrix = HiresRenderer::get_DrawToBuffer() ? Microsoft::Xna::Framework::Matrix::get_Identity() : Engine::ScreenMatrix;
    Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, blend, sampler, Microsoft::Xna::Framework::Graphics::DepthStencilState::Default, Microsoft::Xna::Framework::Graphics::RasterizerState::CullNone, nullptr, transformMatrix);
}

void HiresRenderer::EndRender()
{
    Draw::get_SpriteBatch()->End();
}

void HiresRenderer::BeforeRender(System::SharedPtr<Monocle::Scene> scene)
{
    if (HiresRenderer::get_DrawToBuffer())
    {
        Engine::get_Graphics()->get_GraphicsDevice()->SetRenderTarget(VirtualRenderTarget::to_RenderTarget2D(HiresRenderer::get_Buffer()));
        Engine::get_Graphics()->get_GraphicsDevice()->Clear(Microsoft::Xna::Framework::Color::get_Transparent());
        this->RenderContent(scene);
    }
}

void HiresRenderer::Render(System::SharedPtr<Monocle::Scene> scene)
{
    if (HiresRenderer::get_DrawToBuffer())
    {
        Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend, Microsoft::Xna::Framework::Graphics::SamplerState::LinearClamp, Microsoft::Xna::Framework::Graphics::DepthStencilState::Default, Microsoft::Xna::Framework::Graphics::RasterizerState::CullNone, nullptr, Engine::ScreenMatrix);
        Draw::get_SpriteBatch()->Draw(System::ExplicitCast<Microsoft::Xna::Framework::Graphics::Texture2D>(VirtualRenderTarget::to_RenderTarget2D(HiresRenderer::get_Buffer())), Microsoft::Xna::Framework::Vector2(-1.f, -1.f), Microsoft::Xna::Framework::Color::get_White());
        Draw::get_SpriteBatch()->End();
        return;
    }
    this->RenderContent(scene);
}

void HiresRenderer::RenderContent(System::SharedPtr<Monocle::Scene> scene)
{
}

} // namespace Celeste
