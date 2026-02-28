#include "MainMenuClimb.h"

#include <system/scope_guard.h>
#include <system/math.h>
#include <cstdint>

#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "Oui.h"
#include "Monocle/Wiggler.h"
#include "Monocle/MTexture.h"
#include "Monocle/Entity.h"
#include "Monocle/Atlas.h"
#include "Language.h"
#include "Input.h"
#include "GFX.h"
#include "Dialog.h"
#include "ActiveFont.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1860711284u, ::Celeste::MainMenuClimb, ThisTypeBaseTypesInfo);

const float MainMenuClimb::MaxLabelWidth = 256.f;
const float MainMenuClimb::BaseLabelScale = 1.5f;

float MainMenuClimb::get_ButtonHeight()
{
    return (float)this->icon->get_Height() + ActiveFont::get_LineHeight() + 48.f;
}

MainMenuClimb::MainMenuClimb(System::SharedPtr<Oui> oui, Microsoft::Xna::Framework::Vector2 targetPosition, Microsoft::Xna::Framework::Vector2 tweenFrom, System::Action<> onConfirm)
    : MenuButton(oui, targetPosition, tweenFrom, onConfirm), labelScale(0), confirmed(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->label = Dialog::Clean(u"menu_begin", nullptr);
    this->icon = GFX::Gui->idx_get(u"menu/start");
    this->labelScale = 1.f;
    float num = ActiveFont::Measure(this->label).X * 1.5f;
    if (num > 256.f)
    {
        this->labelScale = 256.f / num;
    }
    Monocle::Entity::Add(this->bounceWiggler = Wiggler::Create(0.25f, 4.f, static_cast<System::Action<float>>(nullptr), false, false));
    Monocle::Entity::Add(this->rotateWiggler = Wiggler::Create(0.3f, 6.f, static_cast<System::Action<float>>(nullptr), false, false));
    Monocle::Entity::Add(this->bigBounceWiggler = Wiggler::Create(0.4f, 2.f, static_cast<System::Action<float>>(nullptr), false, false));
}

void MainMenuClimb::OnSelect()
{
    this->confirmed = false;
    this->bounceWiggler->Start();
}

void MainMenuClimb::Confirm()
{
    Celeste::MenuButton::Confirm();
    this->confirmed = true;
    this->bounceWiggler->Start();
    this->bigBounceWiggler->Start();
    this->rotateWiggler->Start();
    Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Medium);
}

void MainMenuClimb::Render()
{
    Microsoft::Xna::Framework::Vector2 value(0.f, this->bounceWiggler->get_Value() * 8.f);
    Microsoft::Xna::Framework::Vector2 vector = Microsoft::Xna::Framework::Vector2::get_UnitY() * (float)this->icon->get_Height() + Microsoft::Xna::Framework::Vector2(0.f, -System::Math::Abs(this->bigBounceWiggler->get_Value() * 40.f));
    if (!this->confirmed)
    {
        vector += value;
    }
    this->icon->DrawOutlineJustified(this->Position + vector, Microsoft::Xna::Framework::Vector2(0.5f, 1.f), Microsoft::Xna::Framework::Color::get_White(), 1.f, this->rotateWiggler->get_Value() * 10.f * 0.017453292f);
    ActiveFont::DrawOutline(this->label, this->Position + value + Microsoft::Xna::Framework::Vector2(0.f, (float)(48 + this->icon->get_Height())), Microsoft::Xna::Framework::Vector2(0.5f, 0.5f), Microsoft::Xna::Framework::Vector2::get_One() * 1.5f * this->labelScale, Celeste::MenuButton::get_SelectionColor(), 2.f, Microsoft::Xna::Framework::Color::get_Black());
}

MainMenuClimb::~MainMenuClimb()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void MainMenuClimb::GetSharedMembers(System::Object::shared_members_type& result) const
{
    MenuButton::GetSharedMembers(result);
    
    result.Add("Celeste::MainMenuClimb::icon", this->icon);
    result.Add("Celeste::MainMenuClimb::bounceWiggler", this->bounceWiggler);
    result.Add("Celeste::MainMenuClimb::rotateWiggler", this->rotateWiggler);
    result.Add("Celeste::MainMenuClimb::bigBounceWiggler", this->bigBounceWiggler);
}
#endif

} // namespace Celeste
