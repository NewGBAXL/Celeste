#include "ButtonUI.h"

#include <system/string.h>

#include "Monocle/VirtualButton.h"
#include "Monocle/MTexture.h"
#include "Input.h"
#include "ActiveFont.h"


using namespace Monocle;
namespace Celeste {

float ButtonUI::Width(System::String label, System::SharedPtr<Monocle::VirtualButton> button)
{
    System::SharedPtr<MTexture> mtexture = Input::GuiButton(button, Celeste::Input::PrefixMode::Latest, u"controls/keyboard/oemquestion");
    return ActiveFont::Measure(label).X + 8.f + (float)mtexture->get_Width();
}

void ButtonUI::Render(Microsoft::Xna::Framework::Vector2 position, System::String label, System::SharedPtr<Monocle::VirtualButton> button, float scale, float justifyX /* = 0.5f*/, float wiggle /* = 0.f*/, float alpha /* = 1.f*/)
{
    System::SharedPtr<MTexture> mtexture = Input::GuiButton(button, Celeste::Input::PrefixMode::Latest, u"controls/keyboard/oemquestion");
    float num = ButtonUI::Width(label, button);
    position.X -= scale * num * (justifyX - 0.5f);
    mtexture->Draw(position, Microsoft::Xna::Framework::Vector2((float)mtexture->get_Width() - num / 2.f, (float)mtexture->get_Height() / 2.f), Microsoft::Xna::Framework::Color::get_White() * alpha, scale + wiggle);
    ButtonUI::DrawText(label, position, num / 2.f, scale + wiggle, alpha);
}

void ButtonUI::DrawText(System::String text, Microsoft::Xna::Framework::Vector2 position, float justify, float scale, float alpha)
{
    float x = ActiveFont::Measure(text).X;
    ActiveFont::DrawOutline(text, position, Microsoft::Xna::Framework::Vector2(justify / x, 0.5f), Microsoft::Xna::Framework::Vector2::get_One() * scale, Microsoft::Xna::Framework::Color::get_White() * alpha, 2.f, Microsoft::Xna::Framework::Color::get_Black() * alpha);
}

} // namespace Celeste
