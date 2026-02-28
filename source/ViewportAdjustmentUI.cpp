#include "ViewportAdjustmentUI.h"

#include <system/scope_guard.h>

#include "Tags.h"
#include "Settings.h"
#include "Overworld.h"
#include "MountainRenderer.h"
#include "MountainModel.h"
#include "Monocle/VirtualJoystick.h"
#include "Monocle/VirtualButton.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "Language.h"
#include "Input.h"
#include "GFX.h"
#include "Dialog.h"
#include "ButtonUI.h"
#include "ActiveFont.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1387522896u, ::Celeste::ViewportAdjustmentUI, ThisTypeBaseTypesInfo);

const float ViewportAdjustmentUI::minPadding = 0.f;
const float ViewportAdjustmentUI::maxPadding = 128.f;

float ViewportAdjustmentUI::get_Alpha()
{
    return pr_Alpha;
}

void ViewportAdjustmentUI::set_Alpha(float value)
{
    pr_Alpha = value;
}

bool ViewportAdjustmentUI::get_Open()
{
    return pr_Open;
}

void ViewportAdjustmentUI::set_Open(bool value)
{
    pr_Open = value;
}

ViewportAdjustmentUI::ViewportAdjustmentUI() : pr_Alpha(0), pr_Open(false)
    , originalPadding((float)Engine::get_ViewPadding()), viewPadding((float)Engine::get_ViewPadding()), inputDelay(0)
    , closing(false), canceling(false), leftAlpha(1.f), rightAlpha(1.f)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->set_Open(true);
    Monocle::Entity::set_Tag((BitTag::to_Int32(Tags::HUD) | BitTag::to_Int32(Tags::PauseUpdate)));
}

void ViewportAdjustmentUI::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    if (System::ObjectExt::Is<Overworld>(scene))
    {
        (System::AsCast<Celeste::Overworld>(scene))->Mountain->Model->LockBufferResizing = true;
    }
}

void ViewportAdjustmentUI::Removed(System::SharedPtr<Monocle::Scene> scene)
{
    if (System::ObjectExt::Is<Overworld>(scene))
    {
        (System::AsCast<Celeste::Overworld>(scene))->Mountain->Model->LockBufferResizing = false;
    }
    Monocle::Entity::Removed(scene);
}

void ViewportAdjustmentUI::Update()
{
    Monocle::Entity::Update();
    if (!this->closing)
    {
        this->inputDelay += Engine::get_RawDeltaTime();
        if (this->inputDelay > 0.25f)
        {
            if (Input::MenuCancel->get_Pressed() || Input::ESC->get_Pressed())
            {
                this->closing = (this->canceling = true);
            }
            else if (Input::MenuConfirm->get_Pressed())
            {
                this->closing = true;
            }
        }
    }
    else if (this->get_Alpha() <= 0.f)
    {
        if (this->canceling)
        {
            Engine::set_ViewPadding((int32_t)this->originalPadding);
        }
        else
        {
            Settings::Instance->ViewportPadding = (int32_t)this->viewPadding;
        }
        Settings::Instance->SetViewportOnce = true;
        this->set_Open(false);
        Monocle::Entity::RemoveSelf();
        if (this->OnClose != nullptr)
        {
            this->OnClose();
        }
        return;
    }
    this->set_Alpha(Calc::Approach(this->get_Alpha(), (float)(this->closing ? 0 : 1), Engine::get_RawDeltaTime() * 4.f));
    this->viewPadding -= Input::Aim->get_Value().X * 48.f * Engine::get_RawDeltaTime();
    this->viewPadding = Calc::Clamp(this->viewPadding, 0.f, 128.f);
    this->leftAlpha = Calc::Approach(this->leftAlpha, (this->viewPadding < 128.f) ? 1.f : 0.25f, Engine::get_DeltaTime() * 4.f);
    this->rightAlpha = Calc::Approach(this->rightAlpha, (this->viewPadding > 0.f) ? 1.f : 0.25f, Engine::get_DeltaTime() * 4.f);
    Engine::set_ViewPadding((int32_t)this->viewPadding);
}

void ViewportAdjustmentUI::Render()
{
    float num = Ease::SineInOut(this->get_Alpha());
    Microsoft::Xna::Framework::Color color = Microsoft::Xna::Framework::Color::get_Black() * 0.75f * num;
    Microsoft::Xna::Framework::Color color2 = Microsoft::Xna::Framework::Color::get_White() * num;
    if (!(System::ObjectExt::Is<Level>(Monocle::Entity::get_Scene())))
    {
        Draw::Rect(-1.f, -1.f, (float)(Engine::get_Width() + 2), (float)(Engine::get_Height() + 2), color);
    }
    Draw::Rect(0.f, 0.f, (float)Engine::get_Width(), 16.f, color2);
    Draw::Rect(0.f, 16.f, 16.f, (float)(Engine::get_Height() - 32), color2);
    Draw::Rect((float)(Engine::get_Width() - 16), 16.f, 16.f, (float)(Engine::get_Height() - 32), color2);
    Draw::Rect(0.f, (float)(Engine::get_Height() - 16), (float)Engine::get_Width(), 16.f, color2);
    Draw::LineAngle(Microsoft::Xna::Framework::Vector2(8.f, 8.f), 0.7853982f, 128.f, color2, 16.f);
    Draw::LineAngle(Microsoft::Xna::Framework::Vector2((float)(Engine::get_Width() - 8), 8.f), 2.3561945f, 128.f, color2, 16.f);
    Draw::LineAngle(Microsoft::Xna::Framework::Vector2(8.f, (float)(Engine::get_Height() - 8)), -0.7853982f, 128.f, color2, 16.f);
    Draw::LineAngle(Microsoft::Xna::Framework::Vector2((float)(Engine::get_Width() - 8), (float)(Engine::get_Height() - 8)), -2.3561945f, 128.f, color2, 16.f);
    System::String text = Dialog::Clean(u"OPTIONS_VIEWPORT_PC", nullptr);
    ActiveFont::Measure(text);
    float num2 = (float)System::Math::Sin((double)(Monocle::Entity::get_Scene()->RawTimeActive * 2.f)) * 16.f;
    Microsoft::Xna::Framework::Vector2 value = Microsoft::Xna::Framework::Vector2((float)Engine::get_Width(), (float)Engine::get_Height()) * 0.5f;
    ActiveFont::Draw(text, value + Microsoft::Xna::Framework::Vector2(0.f, -60.f), Microsoft::Xna::Framework::Vector2(0.5f, 0.5f), Microsoft::Xna::Framework::Vector2::get_One() * 1.2f, color2);
    float num3 = ButtonUI::Width(Dialog::Clean(u"ui_confirm", nullptr), Input::MenuConfirm) * 0.8f;
    ButtonUI::Render(value + Microsoft::Xna::Framework::Vector2(0.f, 60.f), Dialog::Clean(u"ui_confirm", nullptr), Input::MenuConfirm, 0.8f, 0.5f, 0.f, num);
    Microsoft::Xna::Framework::Vector2 value2 = value + Microsoft::Xna::Framework::Vector2(num3 * 0.6f + 80.f + num2, 60.f);
    GFX::Gui->idx_get(u"adjustarrowright")->DrawCentered(value2 + Microsoft::Xna::Framework::Vector2(8.f, 4.f), color2 * this->rightAlpha, Microsoft::Xna::Framework::Vector2::get_One());
    Microsoft::Xna::Framework::Vector2 value3 = value + Microsoft::Xna::Framework::Vector2(-(num3 * 0.6f + 80.f + num2), 60.f);
    GFX::Gui->idx_get(u"adjustarrowleft")->DrawCentered(value3 + Microsoft::Xna::Framework::Vector2(-8.f, 4.f), color2 * this->leftAlpha, Microsoft::Xna::Framework::Vector2::get_One());
}

ViewportAdjustmentUI::~ViewportAdjustmentUI()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void ViewportAdjustmentUI::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::ViewportAdjustmentUI::OnClose", this->OnClose);
}
#endif

} // namespace Celeste
