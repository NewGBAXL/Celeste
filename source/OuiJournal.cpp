#include "OuiJournal.h"

#include <system/collections/ienumerator_ng.h>

#include "UserIO.h"
#include "Stats.h"
#include "SaveData.h"
#include "Overworld.h"
#include "OuiJournalSpeedrun.h"
#include "OuiJournalProgress.h"
#include "OuiJournalPoem.h"
#include "OuiJournalPage.h"
#include "OuiJournalGlobal.h"
#include "OuiJournalDeaths.h"
#include "OuiJournalCover.h"
#include "OuiChapterSelect.h"
#include "OuiChapterPanel.h"
#include "MTN.h"
#include "MountainRenderer.h"
#include "Monocle/VirtualRenderTarget.h"
#include "Monocle/VirtualContent.h"
#include "Monocle/VirtualButton.h"
#include "Monocle/QuaternionExt.h"
#include "Monocle/MTexture.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "Input.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1697795549u, ::Celeste::OuiJournal, ThisTypeBaseTypesInfo);

const float OuiJournal::onScreenX = 0.f;
const float OuiJournal::offScreenX = -1920.f;

System::SharedPtr<OuiJournalPage> OuiJournal::get_Page()
{
    return this->Pages->idx_get(this->PageIndex);
}

System::SharedPtr<OuiJournalPage> OuiJournal::get_NextPage()
{
    return this->Pages->idx_get(this->PageIndex + 1);
}

System::SharedPtr<OuiJournalPage> OuiJournal::get_PrevPage()
{
    return this->Pages->idx_get(this->PageIndex - 1);
}

System::SharedPtr<System::Collections::IEnumerator> OuiJournal::Enter(System::SharedPtr<Oui> from)
{
    Stats::MakeRequest();
    Celeste::Oui::get_Overworld()->ShowConfirmUI = false;
    this->fromAreaInspect = (System::ObjectExt::Is<OuiChapterPanel>(from));
    this->PageIndex = 0;
    this->Visible = true;
    Celeste::Oui::set_X(-1920.f);
    this->turningPage = false;
    this->turningScale = 1.f;
    this->rotation = 0.f;
    this->dot = 0.f;
    this->dotTarget = 0.f;
    this->dotEase = 0.f;
    this->leftArrowEase = 0.f;
    this->rightArrowEase = 0.f;
    this->NextPageBuffer = VirtualContent::CreateRenderTarget(u"journal-a", 1610, 1000, false, true, 0);
    this->CurrentPageBuffer = VirtualContent::CreateRenderTarget(u"journal-b", 1610, 1000, false, true, 0);
    this->Pages->Add(System::MakeObject<OuiJournalCover>(System::MakeSharedPtr(this)));
    this->Pages->Add(System::MakeObject<OuiJournalProgress>(System::MakeSharedPtr(this)));
    this->Pages->Add(System::MakeObject<OuiJournalSpeedrun>(System::MakeSharedPtr(this)));
    this->Pages->Add(System::MakeObject<OuiJournalDeaths>(System::MakeSharedPtr(this)));
    this->Pages->Add(System::MakeObject<OuiJournalPoem>(System::MakeSharedPtr(this)));
    if (Stats::Has())
    {
        this->Pages->Add(System::MakeObject<OuiJournalGlobal>(System::MakeSharedPtr(this)));
    }
    int32_t num = 0;
    
    {
        auto ouiJournalPage_enumerator = (this->Pages)->GetEnumerator();
        while (ouiJournalPage_enumerator->MoveNext())
        {
            auto&& ouiJournalPage = ouiJournalPage_enumerator->get_Current();
            
            ouiJournalPage->PageIndex = num++;
        }
    }
    this->Pages->idx_get(0)->Redraw(this->CurrentPageBuffer);
    this->cameraStart = Celeste::Oui::get_Overworld()->Mountain->UntiltedCamera;
    this->cameraEnd = this->cameraStart;
    this->cameraEnd.Position = this->cameraEnd.Position + -QuaternionExt::Forward(this->cameraStart.Rotation) * 1.f;
    Celeste::Oui::get_Overworld()->Mountain->EaseCamera(Celeste::Oui::get_Overworld()->Mountain->get_Area(), this->cameraEnd, System::Nullable<float>(2.f), true, false);
    Celeste::Oui::get_Overworld()->Mountain->AllowUserRotation = false;
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() / 0.4f)
    {
        this->rotation = -0.025f * Ease::BackOut(p);
        Celeste::Oui::set_X(-1920.f + 1920.f * Ease::CubeInOut(p));
        this->dotEase = p;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->dotEase = 1.f;
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void OuiJournal::HandleGraphicsReset()
{
    Monocle::Entity::HandleGraphicsReset();
    if (this->Pages->get_Count() > 0)
    {
        this->get_Page()->Redraw(this->CurrentPageBuffer);
    }
}

System::SharedPtr<System::Collections::IEnumerator> OuiJournal::TurnPage(int32_t direction)
{
    this->turningPage = true;
    if (direction < 0)
    {
        this->PageIndex--;
        this->turningScale = -1.f;
        this->dotTarget -= 1.f;
        this->get_Page()->Redraw(this->CurrentPageBuffer);
        this->get_NextPage()->Redraw(this->NextPageBuffer);
        while ((this->turningScale = Calc::Approach(this->turningScale, 1.f, Engine::get_DeltaTime() * 8.f)) < 1.f)
        {
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
    }
    else
    {
        this->get_NextPage()->Redraw(this->NextPageBuffer);
        this->turningScale = 1.f;
        this->dotTarget += 1.f;
        while ((this->turningScale = Calc::Approach(this->turningScale, -1.f, Engine::get_DeltaTime() * 8.f)) > -1.f)
        {
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
        this->PageIndex++;
        this->get_Page()->Redraw(this->CurrentPageBuffer);
    }
    this->turningScale = 1.f;
    this->turningPage = false;
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> OuiJournal::Leave(System::SharedPtr<Oui> next)
{
    Audio::Play(u"event:/ui/world_map/journal/back");
    Celeste::Oui::get_Overworld()->Mountain->EaseCamera(Celeste::Oui::get_Overworld()->Mountain->get_Area(), this->cameraStart, System::Nullable<float>(0.4f), true, false);
    UserIO::SaveHandler(false, true);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.EaseOut (0.4f);
    
    while (UserIO::get_Saving())
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->CurrentPageBuffer->Dispose();
    this->NextPageBuffer->Dispose();
    Celeste::Oui::get_Overworld()->ShowConfirmUI = true;
    this->Pages->Clear();
    this->Visible = false;
    Celeste::Oui::get_Overworld()->Mountain->AllowUserRotation = true;
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> OuiJournal::EaseOut(float duration)
{
    float rotFrom = this->rotation;
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() / duration)
    {
        this->rotation = rotFrom * (1.f - Ease::BackOut(p));
        Celeste::Oui::set_X(0.f + -1920.f * Ease::CubeInOut(p));
        this->dotEase = 1.f - p;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->dotEase = 0.f;
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void OuiJournal::Update()
{
    Monocle::Entity::Update();
    this->dot = Calc::Approach(this->dot, this->dotTarget, Engine::get_DeltaTime() * 8.f);
    this->leftArrowEase = Calc::Approach(this->leftArrowEase, (float)((this->dotTarget > 0.f) ? 1 : 0), Engine::get_DeltaTime() * 5.f) * this->dotEase;
    this->rightArrowEase = Calc::Approach(this->rightArrowEase, (float)((this->dotTarget < (float)(this->Pages->get_Count() - 1)) ? 1 : 0), Engine::get_DeltaTime() * 5.f) * this->dotEase;
    if (this->Focused && !this->turningPage)
    {
        this->get_Page()->Update();
        if (!this->PageTurningLocked)
        {
            if (Input::MenuLeft->get_Pressed() && this->PageIndex > 0)
            {
                if (this->PageIndex == 1)
                {
                    Audio::Play(u"event:/ui/world_map/journal/page_cover_back");
                }
                else
                {
                    Audio::Play(u"event:/ui/world_map/journal/page_main_back");
                }
                Monocle::Entity::Add(System::MakeObject<Coroutine>(this->TurnPage(-1), true));
            }
            else if (Input::MenuRight->get_Pressed() && this->PageIndex < this->Pages->get_Count() - 1)
            {
                if (this->PageIndex == 0)
                {
                    Audio::Play(u"event:/ui/world_map/journal/page_cover_forward");
                }
                else
                {
                    Audio::Play(u"event:/ui/world_map/journal/page_main_forward");
                }
                Monocle::Entity::Add(System::MakeObject<Coroutine>(this->TurnPage(1), true));
            }
        }
        if (!this->PageTurningLocked && (Input::MenuJournal->get_Pressed() || Input::MenuCancel->get_Pressed()))
        {
            this->Close();
        }
    }
}

void OuiJournal::Close()
{
    if (this->fromAreaInspect)
    {
        Celeste::Oui::get_Overworld()->Goto<System::SharedPtr<OuiChapterPanel> >();
        return;
    }
    Celeste::Oui::get_Overworld()->Goto<System::SharedPtr<OuiChapterSelect> >();
}

void OuiJournal::Render()
{
    Microsoft::Xna::Framework::Vector2 vector = this->Position + Microsoft::Xna::Framework::Vector2(128.f, 120.f);
    float num = Ease::CubeInOut(System::Math::Max(0.f, this->turningScale));
    float num2 = Ease::CubeInOut(System::Math::Abs(System::Math::Min(0.f, this->turningScale)));
    if (SaveData::Instance->CheatMode)
    {
        MTN::FileSelect->idx_get(u"cheatmode")->DrawCentered(vector + Microsoft::Xna::Framework::Vector2(80.f, 360.f), Microsoft::Xna::Framework::Color::get_White(), 1.f, 1.5707964f);
    }
    if (SaveData::Instance->AssistMode)
    {
        MTN::FileSelect->idx_get(u"assist")->DrawCentered(vector + Microsoft::Xna::Framework::Vector2(100.f, 370.f), Microsoft::Xna::Framework::Color::get_White(), 1.f, 1.5707964f);
    }
    System::SharedPtr<MTexture> mtexture = MTN::Journal->idx_get(u"edge");
    mtexture->Draw(vector + Microsoft::Xna::Framework::Vector2((float)(-(float)mtexture->get_Width()), 0.f), Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Color::get_White(), 1.f, this->rotation);
    if (this->PageIndex > 0)
    {
        MTN::Journal->idx_get(this->get_PrevPage()->PageTexture)->Draw(vector, Microsoft::Xna::Framework::Vector2::get_Zero(), this->backColor, Microsoft::Xna::Framework::Vector2(-1.f, 1.f), this->rotation);
    }
    if (this->turningPage)
    {
        MTN::Journal->idx_get(this->get_NextPage()->PageTexture)->Draw(vector, Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Color::get_White(), 1.f, this->rotation);
        Draw::get_SpriteBatch()->Draw(System::ExplicitCast<Microsoft::Xna::Framework::Graphics::Texture2D>(VirtualRenderTarget::to_RenderTarget2D(this->NextPageBuffer)), vector, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->NextPageBuffer->get_Bounds()), Microsoft::Xna::Framework::Color::get_White(), this->rotation, Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Vector2::get_One(), Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
    }
    if (this->turningPage && num2 > 0.f)
    {
        MTN::Journal->idx_get(this->get_Page()->PageTexture)->Draw(vector, Microsoft::Xna::Framework::Vector2::get_Zero(), this->backColor, Microsoft::Xna::Framework::Vector2(-1.f * num2, 1.f), this->rotation);
    }
    if (num > 0.f)
    {
        MTN::Journal->idx_get(this->get_Page()->PageTexture)->Draw(vector, Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Color::get_White(), Microsoft::Xna::Framework::Vector2(num, 1.f), this->rotation);
        Draw::get_SpriteBatch()->Draw(System::ExplicitCast<Microsoft::Xna::Framework::Graphics::Texture2D>(VirtualRenderTarget::to_RenderTarget2D(this->CurrentPageBuffer)), vector, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->CurrentPageBuffer->get_Bounds()), Microsoft::Xna::Framework::Color::get_White(), this->rotation, Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Vector2(num, 1.f), Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
    }
    if (this->Pages->get_Count() > 0)
    {
        int32_t count = this->Pages->get_Count();
        System::SharedPtr<MTexture> mtexture2 = GFX::Gui->idx_get(u"dot_outline");
        int32_t num3 = mtexture2->get_Width() * count;
        Microsoft::Xna::Framework::Vector2 value(960.f, 1040.f - 40.f * Ease::CubeOut(this->dotEase));
        for (int32_t i = 0; i < count; i++)
        {
            mtexture2->DrawCentered(value + Microsoft::Xna::Framework::Vector2((float)(-(float)num3 / 2) + (float)mtexture2->get_Width() * ((float)i + 0.5f), 0.f), Microsoft::Xna::Framework::Color::get_White() * 0.25f);
        }
        float x = 1.f + Calc::YoYo(System::Math::Modulus(this->dot,1.f)) * 4.f;
        mtexture2->DrawCentered(value + Microsoft::Xna::Framework::Vector2((float)(-(float)num3 / 2) + (float)mtexture2->get_Width() * (this->dot + 0.5f), 0.f), Microsoft::Xna::Framework::Color::get_White(), Microsoft::Xna::Framework::Vector2(x, 1.f));
        GFX::Gui->idx_get(u"dotarrow_outline")->DrawCentered(value + Microsoft::Xna::Framework::Vector2((float)(-(float)num3 / 2 - 50), 32.f * (1.f - Ease::CubeOut(this->leftArrowEase))), Microsoft::Xna::Framework::Color::get_White() * this->leftArrowEase, Microsoft::Xna::Framework::Vector2(-1.f, 1.f));
        GFX::Gui->idx_get(u"dotarrow_outline")->DrawCentered(value + Microsoft::Xna::Framework::Vector2((float)(num3 / 2 + 50), 32.f * (1.f - Ease::CubeOut(this->rightArrowEase))), Microsoft::Xna::Framework::Color::get_White() * this->rightArrowEase);
    }
}

OuiJournal::OuiJournal() : PageTurningLocked(false)
    , Pages(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<OuiJournalPage>>>()), PageIndex(0)
    , turningPage(false), turningScale(0), fromAreaInspect(false), rotation(0)
    , arrow(MTN::Journal->idx_get(u"pageArrow")), dot(0), dotTarget(0), dotEase(0), leftArrowEase(0)
    , rightArrowEase(0)
{
    this->backColor = Microsoft::Xna::Framework::Color::Lerp(Microsoft::Xna::Framework::Color::get_White(), Microsoft::Xna::Framework::Color::get_Black(), 0.2f);
    
}

OuiJournal::~OuiJournal()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void OuiJournal::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Oui::GetSharedMembers(result);
    
    result.Add("Celeste::OuiJournal::Pages", this->Pages);
    result.Add("Celeste::OuiJournal::CurrentPageBuffer", this->CurrentPageBuffer);
    result.Add("Celeste::OuiJournal::NextPageBuffer", this->NextPageBuffer);
    result.Add("Celeste::OuiJournal::backColor", this->backColor);
    result.Add("Celeste::OuiJournal::cameraStart", this->cameraStart);
    result.Add("Celeste::OuiJournal::cameraEnd", this->cameraEnd);
    result.Add("Celeste::OuiJournal::arrow", this->arrow);
}
#endif

} // namespace Celeste
