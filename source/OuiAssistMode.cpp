#include "OuiAssistMode.h"

#include <system/scope_guard.h>
#include <system/primitive_types.h>
#include <system/collections/ienumerator_ng.h>

#include "TextMenu.h"
#include "Settings.h"
#include "Overworld.h"
#include "OuiFileSelectSlot.h"
#include "OuiFileSelect.h"
#include "Monocle/Wiggler.h"
#include "Monocle/VirtualButton.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "Language.h"
#include "Input.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "FMOD/RESULT.h"
#include "Dialog.h"
#include "Audio.h"
#include "ActiveFont.h"


using namespace FMOD::Studio;
using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1903705749u, ::Celeste::OuiAssistMode::Page, ThisTypeBaseTypesInfo);

OuiAssistMode::Page::Page() : Ease(0), Direction(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void OuiAssistMode::Page::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::OuiAssistMode::Page::Text", this->Text);
}
#endif


RTTI_INFO_IMPL_HASH(676365254u, ::Celeste::OuiAssistMode, ThisTypeBaseTypesInfo);

const float OuiAssistMode::textScale = 0.8f;

OuiAssistMode::OuiAssistMode() : fade(0)
    , pages(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<OuiAssistMode::Page>>>())
    , pageIndex(0), questionIndex(1), questionEase(0), dot(0), leftArrowEase(0), rightArrowEase(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->iconColor = Calc::HexToColor(u"44adf7");
    
    this->Visible = false;
    Monocle::Entity::Add(this->wiggler = Wiggler::Create(0.4f, 4.f, static_cast<System::Action<float>>(nullptr), false, false));
}

System::SharedPtr<System::Collections::IEnumerator> OuiAssistMode::Enter(System::SharedPtr<Oui> from)
{
    this->Focused = false;
    this->Visible = true;
    this->pageIndex = 0;
    this->questionIndex = 1;
    this->questionEase = 0.f;
    this->dot = 0.f;
    this->questionText = FancyText::Parse(Dialog::Get(u"ASSIST_ASK", nullptr), 1600, -1, 1.f, System::Nullable<Microsoft::Xna::Framework::Color>(Microsoft::Xna::Framework::Color::get_White()), nullptr);
    if (!this->FileSlot->AssistModeEnabled)
    {
        int32_t num = 0;
        while (Dialog::Has(System::String(u"ASSIST_MODE_") + num, nullptr))
        {
            System::SharedPtr<OuiAssistMode::Page> page = System::MakeObject<OuiAssistMode::Page>();
            page->Text = FancyText::Parse(Dialog::Get(System::String(u"ASSIST_MODE_") + num, nullptr), 2000, -1, 1.f, System::Nullable<Microsoft::Xna::Framework::Color>(Microsoft::Xna::Framework::Color::get_White() * 0.9f), nullptr);
            page->Ease = 0.f;
            this->pages->Add(page);
            num++;
        }
        this->pages->idx_get(0)->Ease = 1.f;
        this->mainSfx = Audio::Play(u"event:/ui/main/assist_info_whistle");
    }
    else
    {
        this->questionEase = 1.f;
    }
    while (this->fade < 1.f)
    {
        this->fade += Engine::get_DeltaTime() * 4.f;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->Focused = true;
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->InputRoutine(), true));
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> OuiAssistMode::Leave(System::SharedPtr<Oui> next)
{
    this->Focused = false;
    while (this->fade > 0.f)
    {
        this->fade -= Engine::get_DeltaTime() * 4.f;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    if (this->mainSfx != nullptr)
    {
        this->mainSfx->release();
    }
    this->pages->Clear();
    this->Visible = false;
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> OuiAssistMode::InputRoutine()
{
    while (!Input::MenuCancel->get_Pressed())
    {
        int32_t was = this->pageIndex;
        if ((Input::MenuConfirm->get_Pressed() || Input::MenuRight->get_Pressed()) && this->pageIndex < this->pages->get_Count())
        {
            this->pageIndex++;
            Audio::Play(u"event:/ui/main/rollover_down");
            Audio::SetParameter(this->mainSfx, u"assist_progress", (float)this->pageIndex);
        }
        else if (Input::MenuLeft->get_Pressed() && this->pageIndex > 0)
        {
            Audio::Play(u"event:/ui/main/rollover_up");
            this->pageIndex--;
        }
        if (was != this->pageIndex)
        {
            if (was < this->pages->get_Count())
            {
                this->pages->idx_get(was)->Direction = (float)System::Math::Sign(was - this->pageIndex);
                while ((this->pages->idx_get(was)->Ease = Calc::Approach(this->pages->idx_get(was)->Ease, 0.f, Engine::get_DeltaTime() * 8.f)) != 0.f)
                {
                    // CSPORTCPP: Unsupported statement type YieldReturnStatement
                    //yield return null;
                    
                }
            }
            else
            {
                while ((this->questionEase = Calc::Approach(this->questionEase, 0.f, Engine::get_DeltaTime() * 8.f)) != 0.f)
                {
                    // CSPORTCPP: Unsupported statement type YieldReturnStatement
                    //yield return null;
                    
                }
            }
            if (this->pageIndex < this->pages->get_Count())
            {
                this->pages->idx_get(this->pageIndex)->Direction = (float)System::Math::Sign(this->pageIndex - was);
                while ((this->pages->idx_get(this->pageIndex)->Ease = Calc::Approach(this->pages->idx_get(this->pageIndex)->Ease, 1.f, Engine::get_DeltaTime() * 8.f)) != 1.f)
                {
                    // CSPORTCPP: Unsupported statement type YieldReturnStatement
                    //yield return null;
                    
                }
            }
            else
            {
                while ((this->questionEase = Calc::Approach(this->questionEase, 1.f, Engine::get_DeltaTime() * 8.f)) != 1.f)
                {
                    // CSPORTCPP: Unsupported statement type YieldReturnStatement
                    //yield return null;
                    
                }
            }
        }
        if (this->pageIndex >= this->pages->get_Count())
        {
            if (Input::MenuConfirm->get_Pressed())
            {
                this->FileSlot->AssistModeEnabled = (this->questionIndex == 0);
                if (this->FileSlot->AssistModeEnabled)
                {
                    this->FileSlot->VariantModeEnabled = false;
                }
                this->FileSlot->CreateButtons();
                this->Focused = false;
                Celeste::Oui::get_Overworld()->Goto<System::SharedPtr<OuiFileSelect> >();
                Audio::Play((this->questionIndex == 0) ? System::String(u"event:/ui/main/assist_button_yes") : System::String(u"event:/ui/main/assist_button_no"));
                Audio::SetParameter(this->mainSfx, u"assist_progress", (float)((this->questionIndex == 0) ? 4 : 5));
                IL_42B:
                // CSPORTCPP: Unsupported statement type YieldBreakStatement
                //yield break;
                
            }
            if (Input::MenuUp->get_Pressed() && this->questionIndex > 0)
            {
                Audio::Play(u"event:/ui/main/rollover_up");
                this->questionIndex--;
                this->wiggler->Start();
            }
            else if (Input::MenuDown->get_Pressed() && this->questionIndex < 1)
            {
                Audio::Play(u"event:/ui/main/rollover_down");
                this->questionIndex++;
                this->wiggler->Start();
            }
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->Focused = false;
    Celeste::Oui::get_Overworld()->Goto<System::SharedPtr<OuiFileSelect> >();
    Audio::Play(u"event:/ui/main/button_back");
    Audio::SetParameter(this->mainSfx, u"assist_progress", 6.f);
    goto IL_42B;
}

void OuiAssistMode::Update()
{
    this->dot = Calc::Approach(this->dot, (float)this->pageIndex, Engine::get_DeltaTime() * 8.f);
    this->leftArrowEase = Calc::Approach(this->leftArrowEase, (float)((this->pageIndex > 0) ? 1 : 0), Engine::get_DeltaTime() * 4.f);
    this->rightArrowEase = Calc::Approach(this->rightArrowEase, (float)((this->pageIndex < this->pages->get_Count()) ? 1 : 0), Engine::get_DeltaTime() * 4.f);
    Monocle::Entity::Update();
}

void OuiAssistMode::Render()
{
    if (!this->Visible)
    {
        return;
    }
    Draw::Rect(-10.f, -10.f, 1940.f, 1100.f, Microsoft::Xna::Framework::Color::get_Black() * this->fade * 0.9f);
    for (int32_t i = 0; i < this->pages->get_Count(); i++)
    {
        System::SharedPtr<OuiAssistMode::Page> page = this->pages->idx_get(i);
        float num = Ease::CubeOut(page->Ease);
        if (num > 0.f)
        {
            Microsoft::Xna::Framework::Vector2 position(960.f, 620.f);
            position.X += page->Direction * (1.f - num) * 256.f;
            page->Text->DrawJustifyPerLine(position, Microsoft::Xna::Framework::Vector2(0.5f, 0.f), Microsoft::Xna::Framework::Vector2::get_One() * 0.8f, num * this->fade, 0, std::numeric_limits<int32_t>::max());
        }
    }
    if (this->questionEase > 0.f)
    {
        float num2 = Ease::CubeOut(this->questionEase);
        float num3 = this->wiggler->get_Value() * 8.f;
        Microsoft::Xna::Framework::Vector2 vector(960.f + (1.f - num2) * 256.f, 620.f);
        float lineHeight = ActiveFont::get_LineHeight();
        this->questionText->DrawJustifyPerLine(vector, Microsoft::Xna::Framework::Vector2(0.5f, 0.f), Microsoft::Xna::Framework::Vector2::get_One(), num2 * this->fade, 0, std::numeric_limits<int32_t>::max());
        ActiveFont::DrawOutline(Dialog::Clean(u"ASSIST_YES", nullptr), vector + Microsoft::Xna::Framework::Vector2(((this->questionIndex == 0) ? num3 : 0.f) * 1.2f * num2, lineHeight * 1.4f + 10.f), Microsoft::Xna::Framework::Vector2(0.5f, 0.f), Microsoft::Xna::Framework::Vector2::get_One() * 0.8f, this->SelectionColor(this->questionIndex == 0), 2.f, Microsoft::Xna::Framework::Color::get_Black() * num2 * this->fade);
        ActiveFont::DrawOutline(Dialog::Clean(u"ASSIST_NO", nullptr), vector + Microsoft::Xna::Framework::Vector2(((this->questionIndex == 1) ? num3 : 0.f) * 1.2f * num2, lineHeight * 2.2f + 20.f), Microsoft::Xna::Framework::Vector2(0.5f, 0.f), Microsoft::Xna::Framework::Vector2::get_One() * 0.8f, this->SelectionColor(this->questionIndex == 1), 2.f, Microsoft::Xna::Framework::Color::get_Black() * num2 * this->fade);
    }
    if (this->pages->get_Count() > 0)
    {
        int32_t num4 = this->pages->get_Count() + 1;
        System::SharedPtr<MTexture> mtexture = GFX::Gui->idx_get(u"dot");
        int32_t num5 = mtexture->get_Width() * num4;
        Microsoft::Xna::Framework::Vector2 value(960.f, 960.f - 40.f * Ease::CubeOut(this->fade));
        for (int32_t j = 0; j < num4; j++)
        {
            mtexture->DrawCentered(value + Microsoft::Xna::Framework::Vector2((float)(-(float)num5 / 2) + (float)mtexture->get_Width() * ((float)j + 0.5f), 0.f), Microsoft::Xna::Framework::Color::get_White() * 0.25f);
        }
        float x = 1.f + Calc::YoYo(System::Math::Modulus(this->dot,1.f)) * 4.f;
        mtexture->DrawCentered(value + Microsoft::Xna::Framework::Vector2((float)(-(float)num5 / 2) + (float)mtexture->get_Width() * (this->dot + 0.5f), 0.f), this->iconColor, Microsoft::Xna::Framework::Vector2(x, 1.f));
        GFX::Gui->idx_get(u"dotarrow")->DrawCentered(value + Microsoft::Xna::Framework::Vector2((float)(-(float)num5 / 2 - 50), 32.f * (1.f - Ease::CubeOut(this->leftArrowEase))), this->iconColor * this->leftArrowEase, Microsoft::Xna::Framework::Vector2(-1.f, 1.f));
        GFX::Gui->idx_get(u"dotarrow")->DrawCentered(value + Microsoft::Xna::Framework::Vector2((float)(num5 / 2 + 50), 32.f * (1.f - Ease::CubeOut(this->rightArrowEase))), this->iconColor * this->rightArrowEase);
    }
    GFX::Gui->idx_get(u"assistmode")->DrawJustified(Microsoft::Xna::Framework::Vector2(960.f, 540.f + 64.f * Ease::CubeOut(this->fade)), Microsoft::Xna::Framework::Vector2(0.5f, 1.f), this->iconColor * this->fade);
}

Microsoft::Xna::Framework::Color OuiAssistMode::SelectionColor(bool selected)
{
    if (selected)
    {
        return ((Settings::Instance->DisableFlashes || Celeste::Oui::get_Scene()->BetweenInterval(0.1f)) ? TextMenu::HighlightColorA : TextMenu::HighlightColorB) * this->fade;
    }
    return Microsoft::Xna::Framework::Color::get_White() * this->fade;
}

OuiAssistMode::~OuiAssistMode()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void OuiAssistMode::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Oui::GetSharedMembers(result);
    
    result.Add("Celeste::OuiAssistMode::FileSlot", this->FileSlot);
    result.Add("Celeste::OuiAssistMode::pages", this->pages);
    result.Add("Celeste::OuiAssistMode::wiggler", this->wiggler);
    result.Add("Celeste::OuiAssistMode::questionText", this->questionText);
    result.Add("Celeste::OuiAssistMode::iconColor", this->iconColor);
    result.Add("Celeste::OuiAssistMode::mainSfx", this->mainSfx);
}
#endif

} // namespace Celeste
