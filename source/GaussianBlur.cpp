#include "GaussianBlur.h"

#include <system/object_ext.h>
#include <cstdint>

#include "Monocle/VirtualRenderTarget.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "GFX.h"


using namespace Monocle;
namespace Celeste {

System::ArrayPtr<System::String> GaussianBlur::techniques;

GaussianBlur::__StaticConstructor__ GaussianBlur::s_constructor__;

System::SharedPtr<Microsoft::Xna::Framework::Graphics::Texture2D> GaussianBlur::Blur(System::SharedPtr<Microsoft::Xna::Framework::Graphics::Texture2D> texture, System::SharedPtr<Monocle::VirtualRenderTarget> temp, System::SharedPtr<Monocle::VirtualRenderTarget> output, float fade /* = 0.f*/, bool clear /* = true*/, GaussianBlur::Samples samples /* = Celeste::GaussianBlur::Samples::Nine*/, float sampleScale /* = 1.f*/, GaussianBlur::Direction direction /* = Celeste::GaussianBlur::Direction::Both*/, float alpha /* = 1.f*/)
{
    System::SharedPtr<Microsoft::Xna::Framework::Graphics::Effect> fxGaussianBlur = GFX::FxGaussianBlur;
    System::String name = GaussianBlur::techniques[(int32_t)samples];
    if (fxGaussianBlur != nullptr)
    {
        fxGaussianBlur->set_CurrentTechnique(fxGaussianBlur->get_Techniques()->idx_get(name));
        fxGaussianBlur->get_Parameters()->idx_get(u"fade")->SetValue(fade);
        fxGaussianBlur->get_Parameters()->idx_get(u"pixel")->SetValue(Microsoft::Xna::Framework::Vector2(1.f / (float)temp->get_Width(), 0.f) * sampleScale);
        Engine::get_Instance()->get_GraphicsDevice()->SetRenderTarget(VirtualRenderTarget::to_RenderTarget2D(temp));
        if (clear)
        {
            Engine::get_Instance()->get_GraphicsDevice()->Clear(Microsoft::Xna::Framework::Color::get_Transparent());
        }
        Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend, Microsoft::Xna::Framework::Graphics::SamplerState::PointClamp, Microsoft::Xna::Framework::Graphics::DepthStencilState::Default, Microsoft::Xna::Framework::Graphics::RasterizerState::CullNone, (direction != Celeste::GaussianBlur::Direction::Vertical) ? fxGaussianBlur : nullptr);
        Draw::get_SpriteBatch()->Draw(texture, Microsoft::Xna::Framework::Rectangle(0, 0, temp->get_Width(), temp->get_Height()), Microsoft::Xna::Framework::Color::get_White());
        Draw::get_SpriteBatch()->End();
        fxGaussianBlur->get_Parameters()->idx_get(u"pixel")->SetValue(Microsoft::Xna::Framework::Vector2(0.f, 1.f / (float)output->get_Height()) * sampleScale);
        Engine::get_Instance()->get_GraphicsDevice()->SetRenderTarget(VirtualRenderTarget::to_RenderTarget2D(output));
        if (clear)
        {
            Engine::get_Instance()->get_GraphicsDevice()->Clear(Microsoft::Xna::Framework::Color::get_Transparent());
        }
        Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend, Microsoft::Xna::Framework::Graphics::SamplerState::PointClamp, Microsoft::Xna::Framework::Graphics::DepthStencilState::Default, Microsoft::Xna::Framework::Graphics::RasterizerState::CullNone, (direction != Celeste::GaussianBlur::Direction::Horizontal) ? fxGaussianBlur : nullptr);
        Draw::get_SpriteBatch()->Draw(System::ExplicitCast<Microsoft::Xna::Framework::Graphics::Texture2D>(VirtualRenderTarget::to_RenderTarget2D(temp)), Microsoft::Xna::Framework::Rectangle(0, 0, output->get_Width(), output->get_Height()), Microsoft::Xna::Framework::Color::get_White());
        Draw::get_SpriteBatch()->End();
        return System::ExplicitCast<Microsoft::Xna::Framework::Graphics::Texture2D>(VirtualRenderTarget::to_RenderTarget2D(output));
    }
    return texture;
}

GaussianBlur::__StaticConstructor__::__StaticConstructor__()
{
    techniques = System::MakeArray<System::String>({u"GaussianBlur3", u"GaussianBlur5", u"GaussianBlur9"});
}

} // namespace Celeste
