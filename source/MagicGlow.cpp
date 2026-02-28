#include "MagicGlow.h"

#include "Monocle/VirtualTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "GFX.h"


using namespace Monocle;
namespace Celeste {

void MagicGlow::Render(System::SharedPtr<Microsoft::Xna::Framework::Graphics::Texture2D> texture, float noiseEase, float direction, Microsoft::Xna::Framework::Matrix matrix)
{
    GFX::FxMagicGlow->get_Parameters()->idx_get(u"alpha")->SetValue(0.5f);
    GFX::FxMagicGlow->get_Parameters()->idx_get(u"pixel")->SetValue(Microsoft::Xna::Framework::Vector2(1.f / (float)texture->get_Width(), 1.f / (float)texture->get_Height()) * 3.f);
    GFX::FxMagicGlow->get_Parameters()->idx_get(u"noiseSample")->SetValue(Microsoft::Xna::Framework::Vector2(1.f, 0.5f));
    GFX::FxMagicGlow->get_Parameters()->idx_get(u"noiseDistort")->SetValue(Microsoft::Xna::Framework::Vector2(1.f, 1.f));
    GFX::FxMagicGlow->get_Parameters()->idx_get(u"noiseEase")->SetValue(noiseEase * 0.05f);
    GFX::FxMagicGlow->get_Parameters()->idx_get(u"direction")->SetValue(-direction);
    Engine::get_Graphics()->get_GraphicsDevice()->get_Textures()->idx_set(1, GFX::MagicGlowNoise->Texture);
    Engine::get_Graphics()->get_GraphicsDevice()->get_SamplerStates()->idx_set(1, Microsoft::Xna::Framework::Graphics::SamplerState::LinearWrap);
    Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend, Microsoft::Xna::Framework::Graphics::SamplerState::LinearClamp, nullptr, nullptr, GFX::FxMagicGlow, matrix);
    Draw::get_SpriteBatch()->Draw(texture, Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Color::get_White());
    Draw::get_SpriteBatch()->End();
}

} // namespace Celeste
