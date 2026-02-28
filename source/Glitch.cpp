#include "Glitch.h"

#include <system/object_ext.h>

#include "Settings.h"
#include "Monocle/VirtualRenderTarget.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "GFX.h"
#include "GameplayBuffers.h"


using namespace Monocle;
namespace Celeste {

float Glitch::Value = 0;

void Glitch::Apply(System::SharedPtr<Monocle::VirtualRenderTarget> source, float timer, float seed, float amplitude)
{
    if (Glitch::Value > 0.f && !Settings::Instance->DisableFlashes)
    {
        System::SharedPtr<Microsoft::Xna::Framework::Graphics::Effect> fxGlitch = GFX::FxGlitch;
        Microsoft::Xna::Framework::Vector2 value((float)Engine::get_Graphics()->get_GraphicsDevice()->get_Viewport().get_Width(), (float)Engine::get_Graphics()->get_GraphicsDevice()->get_Viewport().get_Height());
        fxGlitch->get_Parameters()->idx_get(u"dimensions")->SetValue(value);
        fxGlitch->get_Parameters()->idx_get(u"amplitude")->SetValue(amplitude);
        fxGlitch->get_Parameters()->idx_get(u"minimum")->SetValue(-1.f);
        fxGlitch->get_Parameters()->idx_get(u"glitch")->SetValue(Glitch::Value);
        fxGlitch->get_Parameters()->idx_get(u"timer")->SetValue(timer);
        fxGlitch->get_Parameters()->idx_get(u"seed")->SetValue(seed);
        System::SharedPtr<VirtualRenderTarget> tempA = GameplayBuffers::TempA;
        Engine::get_Instance()->get_GraphicsDevice()->SetRenderTarget(VirtualRenderTarget::to_RenderTarget2D(tempA));
        Engine::get_Instance()->get_GraphicsDevice()->Clear(Microsoft::Xna::Framework::Color::get_Transparent());
        Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend, Microsoft::Xna::Framework::Graphics::SamplerState::PointClamp, Microsoft::Xna::Framework::Graphics::DepthStencilState::Default, Microsoft::Xna::Framework::Graphics::RasterizerState::CullNone, fxGlitch);
        Draw::get_SpriteBatch()->Draw(System::ExplicitCast<Microsoft::Xna::Framework::Graphics::Texture2D>(VirtualRenderTarget::to_RenderTarget2D(source)), Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Color::get_White());
        Draw::get_SpriteBatch()->End();
        Engine::get_Instance()->get_GraphicsDevice()->SetRenderTarget(VirtualRenderTarget::to_RenderTarget2D(source));
        Engine::get_Instance()->get_GraphicsDevice()->Clear(Microsoft::Xna::Framework::Color::get_Transparent());
        Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend, Microsoft::Xna::Framework::Graphics::SamplerState::PointClamp, Microsoft::Xna::Framework::Graphics::DepthStencilState::Default, Microsoft::Xna::Framework::Graphics::RasterizerState::CullNone, fxGlitch);
        Draw::get_SpriteBatch()->Draw(System::ExplicitCast<Microsoft::Xna::Framework::Graphics::Texture2D>(VirtualRenderTarget::to_RenderTarget2D(tempA)), Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Color::get_White());
        Draw::get_SpriteBatch()->End();
    }
}

} // namespace Celeste
