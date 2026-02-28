#include "ColorGrade.h"

#include <system/object.h>

#include "Monocle/VirtualTexture.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "GFX.h"


using namespace Monocle;
namespace Celeste {

bool ColorGrade::Enabled = true;
System::SharedPtr<Monocle::MTexture> ColorGrade::from;
System::SharedPtr<Monocle::MTexture> ColorGrade::to;
float ColorGrade::percent = 0.f;

System::SharedPtr<Microsoft::Xna::Framework::Graphics::Effect> ColorGrade::get_Effect()
{
    return GFX::FxColorGrading;
}

float ColorGrade::get_Percent()
{
    return ColorGrade::percent;
}

void ColorGrade::set_Percent(float value)
{
    ColorGrade::Set(ColorGrade::from, ColorGrade::to, value);
}

void ColorGrade::Set(System::SharedPtr<Monocle::MTexture> grade)
{
    ColorGrade::Set(grade, grade, 0.f);
}

void ColorGrade::Set(System::SharedPtr<Monocle::MTexture> fromTex, System::SharedPtr<Monocle::MTexture> toTex, float p)
{
    if (!ColorGrade::Enabled || fromTex == nullptr || toTex == nullptr)
    {
        ColorGrade::from = GFX::ColorGrades->idx_get(u"none");
        ColorGrade::to = GFX::ColorGrades->idx_get(u"none");
    }
    else
    {
        ColorGrade::from = fromTex;
        ColorGrade::to = toTex;
    }
    ColorGrade::percent = Calc::Clamp(p, 0.f, 1.f);
    if (ColorGrade::from == ColorGrade::to || ColorGrade::percent <= 0.f)
    {
        ColorGrade::get_Effect()->set_CurrentTechnique(ColorGrade::get_Effect()->get_Techniques()->idx_get(u"ColorGradeSingle"));
        Engine::get_Graphics()->get_GraphicsDevice()->get_Textures()->idx_set(1, ColorGrade::from->get_Texture()->Texture);
        return;
    }
    if (ColorGrade::percent >= 1.f)
    {
        ColorGrade::get_Effect()->set_CurrentTechnique(ColorGrade::get_Effect()->get_Techniques()->idx_get(u"ColorGradeSingle"));
        Engine::get_Graphics()->get_GraphicsDevice()->get_Textures()->idx_set(1, ColorGrade::to->get_Texture()->Texture);
        return;
    }
    ColorGrade::get_Effect()->set_CurrentTechnique(ColorGrade::get_Effect()->get_Techniques()->idx_get(u"ColorGrade"));
    ColorGrade::get_Effect()->get_Parameters()->idx_get(u"percent")->SetValue(ColorGrade::percent);
    Engine::get_Graphics()->get_GraphicsDevice()->get_Textures()->idx_set(1, ColorGrade::from->get_Texture()->Texture);
    Engine::get_Graphics()->get_GraphicsDevice()->get_Textures()->idx_set(2, ColorGrade::to->get_Texture()->Texture);
}

} // namespace Celeste
