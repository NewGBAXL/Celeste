#include "MainMenuSmallButton.h"

#include <system/scope_guard.h>

#include "Oui.h"
#include "Monocle/Wiggler.h"
#include "Monocle/MTexture.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "Language.h"
#include "GFX.h"
#include "Dialog.h"
#include "ActiveFont.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2041464184u, ::Celeste::MainMenuSmallButton, ThisTypeBaseTypesInfo);

const float MainMenuSmallButton::IconWidth = 64.f;
const float MainMenuSmallButton::IconSpacing = 20.f;
const float MainMenuSmallButton::MaxLabelWidth = 400.f;

float MainMenuSmallButton::get_ButtonHeight()
{
    return ActiveFont::get_LineHeight() * 1.25f;
}

MainMenuSmallButton::MainMenuSmallButton(System::String labelName, System::String iconName, System::SharedPtr<Oui> oui, Microsoft::Xna::Framework::Vector2 targetPosition, Microsoft::Xna::Framework::Vector2 tweenFrom, System::Action<> onConfirm)
    : MenuButton(oui, targetPosition, tweenFrom, onConfirm), labelScale(0), ease(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->label = Dialog::Clean(labelName, nullptr);
    this->icon = GFX::Gui->idx_get(iconName);
    this->labelScale = 1.f;
    float x = ActiveFont::Measure(this->label).X;
    if (x > 400.f)
    {
        this->labelScale = 400.f / x;
    }
    Monocle::Entity::Add(this->wiggler = Wiggler::Create(0.25f, 4.f, static_cast<System::Action<float>>(nullptr), false, false));
}

void MainMenuSmallButton::Update()
{
    Celeste::MenuButton::Update();
    this->ease = Calc::Approach(this->ease, (float)(Celeste::MenuButton::get_Selected() ? 1 : 0), 6.f * Engine::get_DeltaTime());
}

void MainMenuSmallButton::Render()
{
    Monocle::Entity::Render();
    float scale = 64.f / (float)this->icon->get_Width();
    Microsoft::Xna::Framework::Vector2 value(Ease::CubeInOut(this->ease) * 32.f, ActiveFont::get_LineHeight() / 2.f + this->wiggler->get_Value() * 8.f);
    this->icon->DrawOutlineJustified(this->Position + value, Microsoft::Xna::Framework::Vector2(0.f, 0.5f), Microsoft::Xna::Framework::Color::get_White(), scale);
    ActiveFont::DrawOutline(this->label, this->Position + value + Microsoft::Xna::Framework::Vector2(84.f, 0.f), Microsoft::Xna::Framework::Vector2(0.f, 0.5f), Microsoft::Xna::Framework::Vector2::get_One() * this->labelScale, Celeste::MenuButton::get_SelectionColor(), 2.f, Microsoft::Xna::Framework::Color::get_Black());
}

void MainMenuSmallButton::OnSelect()
{
    this->wiggler->Start();
}

MainMenuSmallButton::~MainMenuSmallButton()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void MainMenuSmallButton::GetSharedMembers(System::Object::shared_members_type& result) const
{
    MenuButton::GetSharedMembers(result);
    
    result.Add("Celeste::MainMenuSmallButton::icon", this->icon);
    result.Add("Celeste::MainMenuSmallButton::wiggler", this->wiggler);
}
#endif

} // namespace Celeste
