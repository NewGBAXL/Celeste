#include "Distort.h"

#include <system/shared_ptr.h>

#include "Settings.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "GFX.h"


using namespace Monocle;
namespace Celeste {

Microsoft::Xna::Framework::Vector2 Distort::anxietyOrigin;
float Distort::anxiety = 0.f;
float Distort::gamerate = 1.f;
float Distort::waterSine = 0.f;
float Distort::WaterSineDirection = 1.f;
float Distort::waterCameraY = 0.f;
float Distort::waterAlpha = 1.f;

Microsoft::Xna::Framework::Vector2 Distort::get_AnxietyOrigin()
{
    return Distort::anxietyOrigin;
}

void Distort::set_AnxietyOrigin(Microsoft::Xna::Framework::Vector2 value)
{
    System::SharedPtr<Microsoft::Xna::Framework::Graphics::EffectParameter> effectParameter = GFX::FxDistort->get_Parameters()->idx_get(u"anxietyOrigin");
    Distort::anxietyOrigin = value;
    effectParameter->SetValue(value);
}

float Distort::get_Anxiety()
{
    return Distort::anxiety;
}

void Distort::set_Anxiety(float value)
{
    Distort::anxiety = value;
    GFX::FxDistort->get_Parameters()->idx_get(u"anxiety")->SetValue((!Settings::Instance->DisableFlashes) ? Distort::anxiety : 0.f);
}

float Distort::get_GameRate()
{
    return Distort::gamerate;
}

void Distort::set_GameRate(float value)
{
    System::SharedPtr<Microsoft::Xna::Framework::Graphics::EffectParameter> effectParameter = GFX::FxDistort->get_Parameters()->idx_get(u"gamerate");
    Distort::gamerate = value;
    effectParameter->SetValue(value);
}

float Distort::get_WaterSine()
{
    return Distort::waterSine;
}

void Distort::set_WaterSine(float value)
{
    GFX::FxDistort->get_Parameters()->idx_get(u"waterSine")->SetValue(Distort::waterSine = Distort::WaterSineDirection * value);
}

float Distort::get_WaterCameraY()
{
    return Distort::waterCameraY;
}

void Distort::set_WaterCameraY(float value)
{
    System::SharedPtr<Microsoft::Xna::Framework::Graphics::EffectParameter> effectParameter = GFX::FxDistort->get_Parameters()->idx_get(u"waterCameraY");
    Distort::waterCameraY = value;
    effectParameter->SetValue(value);
}

float Distort::get_WaterAlpha()
{
    return Distort::waterAlpha;
}

void Distort::set_WaterAlpha(float value)
{
    System::SharedPtr<Microsoft::Xna::Framework::Graphics::EffectParameter> effectParameter = GFX::FxDistort->get_Parameters()->idx_get(u"waterAlpha");
    Distort::waterAlpha = value;
    effectParameter->SetValue(value);
}

void Distort::Render(System::SharedPtr<Microsoft::Xna::Framework::Graphics::Texture2D> source, System::SharedPtr<Microsoft::Xna::Framework::Graphics::Texture2D> map, bool hasDistortion)
{
    System::SharedPtr<Microsoft::Xna::Framework::Graphics::Effect> fxDistort = GFX::FxDistort;
    if (fxDistort != nullptr && (Distort::anxiety > 0.f || Distort::gamerate < 1.f || hasDistortion))
    {
        if (Distort::anxiety > 0.f || Distort::gamerate < 1.f)
        {
            fxDistort->set_CurrentTechnique(fxDistort->get_Techniques()->idx_get(u"Distort"));
        }
        else
        {
            fxDistort->set_CurrentTechnique(fxDistort->get_Techniques()->idx_get(u"Displace"));
        }
        Engine::get_Graphics()->get_GraphicsDevice()->get_Textures()->idx_set(1, map);
        Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend, Microsoft::Xna::Framework::Graphics::SamplerState::PointClamp, Microsoft::Xna::Framework::Graphics::DepthStencilState::Default, Microsoft::Xna::Framework::Graphics::RasterizerState::CullNone, fxDistort);
        Draw::get_SpriteBatch()->Draw(source, Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Color::get_White());
        Draw::get_SpriteBatch()->End();
        return;
    }
    Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend, Microsoft::Xna::Framework::Graphics::SamplerState::PointClamp, Microsoft::Xna::Framework::Graphics::DepthStencilState::Default, Microsoft::Xna::Framework::Graphics::RasterizerState::CullNone, nullptr);
    Draw::get_SpriteBatch()->Draw(source, Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Color::get_White());
    Draw::get_SpriteBatch()->End();
}

} // namespace Celeste
