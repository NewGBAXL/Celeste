#include "MenuButton.h"

#include <system/object_ext.h>
#include <system/exceptions.h>
#include <system/details/lambda_capture_holder.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator.h>
#include <functional>

#include "TextMenu.h"
#include "Settings.h"
#include "Oui.h"
#include "Monocle/VirtualButton.h"
#include "Monocle/Tween.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/Ease.h"
#include "Input.h"
#include "FMOD/Studio/EventInstance.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1941592986u, ::Celeste::MenuButton, ThisTypeBaseTypesInfo);

Microsoft::Xna::Framework::Color MenuButton::get_SelectionColor()
{
    if (!this->selected)
    {
        return Microsoft::Xna::Framework::Color::get_White();
    }
    if (!Settings::Instance->DisableFlashes && !Monocle::Entity::get_Scene()->BetweenInterval(0.1f))
    {
        return TextMenu::HighlightColorB;
    }
    return TextMenu::HighlightColorA;
}

bool MenuButton::get_Selected()
{
    return this->selected;
}

void MenuButton::set_Selected(bool value)
{
    if (Monocle::Entity::get_Scene() == nullptr)
    {
        throw System::Exception(u"Cannot set Selected while MenuButton is not in a Scene.");
    }
    if (!this->selected && value)
    {
        System::SharedPtr<MenuButton> selection = MenuButton::GetSelection(Monocle::Entity::get_Scene());
        if (selection != nullptr)
        {
            selection->set_Selected(false);
        }
        this->selected = true;
        this->canAcceptInput = false;
        this->OnSelect();
        return;
    }
    if (this->selected && !value)
    {
        this->selected = false;
        this->OnDeselect();
    }
}

System::SharedPtr<MenuButton> MenuButton::GetSelection(System::SharedPtr<Monocle::Scene> scene)
{
    
    {
        auto entity_enumerator = (scene->get_Tracker()->GetEntities<System::SharedPtr<MenuButton> >())->GetEnumerator();
        while (entity_enumerator->MoveNext())
        {
            auto&& entity = entity_enumerator->get_Current();
            
            System::SharedPtr<MenuButton> menuButton = System::ExplicitCast<Celeste::MenuButton>(entity);
            if (menuButton->get_Selected())
            {
                return menuButton;
            }
        }
    }
    return nullptr;
}

void MenuButton::ClearSelection(System::SharedPtr<Monocle::Scene> scene)
{
    System::SharedPtr<MenuButton> selection = MenuButton::GetSelection(scene);
    if (selection != nullptr)
    {
        selection->set_Selected(false);
    }
}

MenuButton::MenuButton(System::SharedPtr<Oui> oui, Microsoft::Xna::Framework::Vector2 targetPosition, Microsoft::Xna::Framework::Vector2 tweenFrom, System::Action<> onConfirm)
    : Entity(tweenFrom), canAcceptInput(false), selected(false)
{
    this->TargetPosition = targetPosition;
    this->TweenFrom = tweenFrom;
    this->OnConfirm = onConfirm;
    this->oui = oui;
}

void MenuButton::Update()
{
    Monocle::Entity::Update();
    if (!this->canAcceptInput)
    {
        this->canAcceptInput = true;
        return;
    }
    if (this->oui->get_Selected() && this->oui->Focused && this->selected)
    {
        if (Input::MenuConfirm->get_Pressed())
        {
            this->Confirm();
            return;
        }
        if (Input::MenuLeft->get_Pressed() && this->LeftButton != nullptr)
        {
            Audio::Play(u"event:/ui/main/rollover_up");
            this->LeftButton->set_Selected(true);
            return;
        }
        if (Input::MenuRight->get_Pressed() && this->RightButton != nullptr)
        {
            Audio::Play(u"event:/ui/main/rollover_down");
            this->RightButton->set_Selected(true);
            return;
        }
        if (Input::MenuUp->get_Pressed() && this->UpButton != nullptr)
        {
            Audio::Play(u"event:/ui/main/rollover_up");
            this->UpButton->set_Selected(true);
            return;
        }
        if (Input::MenuDown->get_Pressed() && this->DownButton != nullptr)
        {
            Audio::Play(u"event:/ui/main/rollover_down");
            this->DownButton->set_Selected(true);
        }
    }
}

void MenuButton::TweenIn(float time)
{
    if (this->tween != nullptr && this->tween->get_Entity() == this)
    {
        this->tween->RemoveSelf();
    }
    System::Details::LambdaCaptureHolder<Microsoft::Xna::Framework::Vector2> _lch_from = this->Position;
    Microsoft::Xna::Framework::Vector2 &from = _lch_from.GetCapture();
    Monocle::Entity::Add(this->tween = Tween::Create(Monocle::Tween::TweenMode::Oneshot, Ease::CubeOut, time, true));
    auto self = System::SharedPtr<MenuButton>(this);
    // TO DO: The lambda expression captures this by the strong reference, and is assigned to the class field or property
    this->tween->OnUpdate = System::Action<System::SharedPtr<Tween>>(static_cast<std::function<void(System::SharedPtr<Tween> t)>>([_lch_from, &from, self](System::SharedPtr<Tween> t) -> void
    {
        self->Position = Microsoft::Xna::Framework::Vector2::Lerp(from, self->TargetPosition, t->get_Eased());
    })).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("from", from).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("self", self);
}

void MenuButton::TweenOut(float time)
{
    if (this->tween != nullptr && this->tween->get_Entity() == this)
    {
        this->tween->RemoveSelf();
    }
    System::Details::LambdaCaptureHolder<Microsoft::Xna::Framework::Vector2> _lch_from = this->Position;
    Microsoft::Xna::Framework::Vector2 &from = _lch_from.GetCapture();
    Monocle::Entity::Add(this->tween = Tween::Create(Monocle::Tween::TweenMode::Oneshot, Ease::CubeIn, time, true));
    auto self = System::SharedPtr<MenuButton>(this);
    // TO DO: The lambda expression captures this by the strong reference, and is assigned to the class field or property
    this->tween->OnUpdate = System::Action<System::SharedPtr<Tween>>(static_cast<std::function<void(System::SharedPtr<Tween> t)>>([_lch_from, &from, self](System::SharedPtr<Tween> t) -> void
    {
        self->Position = Microsoft::Xna::Framework::Vector2::Lerp(from, self->TweenFrom, t->get_Eased());
    })).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("from", from).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("self", self);
}

void MenuButton::OnSelect()
{
}

void MenuButton::OnDeselect()
{
}

void MenuButton::Confirm()
{
    this->OnConfirm();
}

void MenuButton::StartSelected()
{
    this->selected = true;
}

MenuButton::~MenuButton()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void MenuButton::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::MenuButton::TargetPosition", this->TargetPosition);
    result.Add("Celeste::MenuButton::TweenFrom", this->TweenFrom);
    result.Add("Celeste::MenuButton::LeftButton", this->LeftButton);
    result.Add("Celeste::MenuButton::RightButton", this->RightButton);
    result.Add("Celeste::MenuButton::UpButton", this->UpButton);
    result.Add("Celeste::MenuButton::DownButton", this->DownButton);
    result.Add("Celeste::MenuButton::OnConfirm", this->OnConfirm);
    result.Add("Celeste::MenuButton::oui", this->oui);
    result.Add("Celeste::MenuButton::tween", this->tween);
}
#endif

} // namespace Celeste
