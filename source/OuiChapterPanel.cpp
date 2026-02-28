#include "OuiChapterPanel.h"

#include <system/scope_guard.h>
#include <system/convert.h>
#include <system/collections/ienumerator_ng.h>

#include "Tags.h"
#include "StrawberriesCounter.h"
#include "SpotlightWipe.h"
#include "SpeedrunType.h"
#include "Settings.h"
#include "Session.h"
#include "ScreenWipe.h"
#include "SaveData.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "OuiChapterSelect.h"
#include "MTN.h"
#include "MountainRenderer.h"
#include "MountainCamera.h"
#include "Monocle/Wiggler.h"
#include "Monocle/VirtualButton.h"
#include "Monocle/Scene.h"
#include "Monocle/RendererList.h"
#include "Monocle/MTexture.h"
#include "Monocle/MInput.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Monocle/Atlas.h"
#include "ModeProperties.h"
#include "MapData.h"
#include "Maddy3D.h"
#include "LevelEnter.h"
#include "LevelData.h"
#include "Language.h"
#include "Input.h"
#include "HiresSnow.h"
#include "HiresRenderer.h"
#include "HeartGemDisplay.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityID.h"
#include "EntityData.h"
#include "Dialog.h"
#include "DeathsCounter.h"
#include "CheckpointData.h"
#include "Celeste.h"
#include "Audio.h"
#include "Assists.h"
#include "AreaStats.h"
#include "AreaModeStats.h"
#include "AreaMode.h"
#include "AreaData.h"
#include "AreaCompleteTitle.h"
#include "ActiveFont.h"


using namespace FMOD::Studio;
using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(754507942u, ::Celeste::OuiChapterPanel::Option, ThisTypeBaseTypesInfo);

float OuiChapterPanel::Option::get_Scale()
{
    if (this->Siblings < 5)
    {
        return 1.f;
    }
    return 0.8f;
}

bool OuiChapterPanel::Option::get_OnTopOfUI()
{
    return this->Pop > 0.5f;
}

void OuiChapterPanel::Option::SlideTowards(int32_t i, int32_t count, bool snap)
{
    float num = (float)count / 2.f - 0.5f;
    float num2 = (float)i - num;
    if (snap)
    {
        this->Slide = num2;
        return;
    }
    this->Slide = Calc::Approach(this->Slide, num2, Engine::get_DeltaTime() * 4.f);
}

Microsoft::Xna::Framework::Vector2 OuiChapterPanel::Option::GetRenderPosition(Microsoft::Xna::Framework::Vector2 center)
{
    float num = (float)(this->Large ? 170 : 130) * this->get_Scale();
    if (this->Siblings > 0 && num * (float)this->Siblings > 750.f)
    {
        num = (float)(750 / this->Siblings);
    }
    Microsoft::Xna::Framework::Vector2 result = center + Microsoft::Xna::Framework::Vector2(this->Slide * num, (float)System::Math::Sin((double)(this->Pop * 3.1415927f)) * 70.f - this->Pop * 12.f);
    result.Y += (1.f - Ease::CubeOut(this->Appear)) * -200.f;
    result.Y -= (1.f - this->get_Scale()) * 80.f;
    return result;
}

void OuiChapterPanel::Option::Render(Microsoft::Xna::Framework::Vector2 center, bool selected, System::SharedPtr<Monocle::Wiggler> wiggler, System::SharedPtr<Monocle::Wiggler> appearWiggler)
{
    float num = this->get_Scale() + (selected ? (wiggler->get_Value() * 0.25f) : 0.f) + (this->Appeared ? (appearWiggler->get_Value() * 0.25f) : 0.f);
    Microsoft::Xna::Framework::Vector2 renderPosition = this->GetRenderPosition(center);
    Microsoft::Xna::Framework::Color color = Microsoft::Xna::Framework::Color::Lerp(this->BgColor, Microsoft::Xna::Framework::Color::get_Black(), (1.f - this->Pop) * 0.6f);
    this->Bg->DrawCentered(renderPosition + Microsoft::Xna::Framework::Vector2(0.f, 10.f), color, (this->Appeared ? this->get_Scale() : num) * Microsoft::Xna::Framework::Vector2(this->Large ? 1.f : 0.9f, 1.f));
    if (this->IconEase > 0.f)
    {
        float num2 = Ease::CubeIn(this->IconEase);
        Microsoft::Xna::Framework::Color color2 = Microsoft::Xna::Framework::Color::Lerp(Microsoft::Xna::Framework::Color::get_White(), Microsoft::Xna::Framework::Color::get_Black(), this->Faded * 0.6f) * num2;
        this->Icon->DrawCentered(renderPosition, color2, (float)(this->Bg->get_Width() - 50) / (float)this->Icon->get_Width() * num * (2.5f - num2 * 1.5f));
    }
}

OuiChapterPanel::Option::Option() : Bg(GFX::Gui->idx_get(u"areaselect/tab")), Pop(0), Large(true), Siblings(0)
    , Slide(0), Appear(1.f), IconEase(1.f), Appeared(false), Faded(0), CheckpointSlideOut(0), CheckpointRotation(0)
{
    this->BgColor = Calc::HexToColor(u"3c6180");
    
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void OuiChapterPanel::Option::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::OuiChapterPanel::Option::Icon", this->Icon);
    result.Add("Celeste::OuiChapterPanel::Option::Bg", this->Bg);
    result.Add("Celeste::OuiChapterPanel::Option::BgColor", this->BgColor);
    result.Add("Celeste::OuiChapterPanel::Option::CheckpointOffset", this->CheckpointOffset);
}
#endif


RTTI_INFO_IMPL_HASH(1838633745u, ::Celeste::OuiChapterPanel, ThisTypeBaseTypesInfo);

const int32_t OuiChapterPanel::ContentOffsetX = 440;
const int32_t OuiChapterPanel::NoStatsHeight = 300;
const int32_t OuiChapterPanel::StatsHeight = 540;
const int32_t OuiChapterPanel::CheckpointsHeight = 730;

Microsoft::Xna::Framework::Vector2 OuiChapterPanel::get_OpenPosition()
{
    return Microsoft::Xna::Framework::Vector2(1070.f, 100.f);
}

Microsoft::Xna::Framework::Vector2 OuiChapterPanel::get_ClosePosition()
{
    return Microsoft::Xna::Framework::Vector2(2220.f, 100.f);
}

Microsoft::Xna::Framework::Vector2 OuiChapterPanel::get_IconOffset()
{
    return Microsoft::Xna::Framework::Vector2(690.f, 86.f);
}

Microsoft::Xna::Framework::Vector2 OuiChapterPanel::get_OptionsRenderPosition()
{
    return this->Position + Microsoft::Xna::Framework::Vector2(this->contentOffset.X, 128.f + this->height);
}

int32_t OuiChapterPanel::get_option()
{
    if (!this->selectingMode)
    {
        return this->checkpoint;
    }
    return (int32_t)this->Area.Mode;
}

void OuiChapterPanel::set_option(int32_t value)
{
    if (this->selectingMode)
    {
        this->Area.Mode = (AreaMode)value;
        return;
    }
    this->checkpoint = value;
}

System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<OuiChapterPanel::Option>>> OuiChapterPanel::get_options()
{
    if (!this->selectingMode)
    {
        return this->checkpoints;
    }
    return this->modes;
}

OuiChapterPanel::OuiChapterPanel() : OverworldStartMode(((Celeste::Overworld::StartMode)0)), EnteringChapter(false)
    , initialized(false), chapter(u""), selectingMode(true), height(0), resizing(false)
    , card(System::MakeObject<MTexture>()), spotlightRadius(0), spotlightAlpha(0)
    , strawberries(System::MakeObject<StrawberriesCounter>(true, 0, 0, true))
    , deaths(System::MakeObject<DeathsCounter>(Celeste::AreaMode::Normal, true, 0, 0))
    , heart(System::MakeObject<HeartGemDisplay>(0, false)), checkpoint(0)
    , modes(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<OuiChapterPanel::Option>>>())
    , checkpoints(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<OuiChapterPanel::Option>>>())
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->strawberries);
    Monocle::Entity::Add(this->deaths);
    Monocle::Entity::Add(this->heart);
    this->deaths->CanWiggle = false;
    this->strawberries->CanWiggle = false;
    this->strawberries->OverworldSfx = true;
    Monocle::Entity::Add(this->wiggler = Wiggler::Create(0.4f, 4.f, static_cast<System::Action<float>>(nullptr), false, false));
    Monocle::Entity::Add(this->modeAppearWiggler = Wiggler::Create(0.4f, 4.f, static_cast<System::Action<float>>(nullptr), false, false));
}

bool OuiChapterPanel::IsStart(System::SharedPtr<Celeste::Overworld> overworld, Celeste::Overworld::StartMode start)
{
    if (start == Celeste::Overworld::StartMode::AreaComplete || start == Celeste::Overworld::StartMode::AreaQuit)
    {
        bool shouldAdvance = start == Celeste::Overworld::StartMode::AreaComplete && (Celeste::Celeste::PlayMode == Celeste::Celeste::PlayModes::Event || (SaveData::Instance->CurrentSession != nullptr && SaveData::Instance->CurrentSession->get_ShouldAdvance()));
        this->Position = this->get_OpenPosition();
        this->Reset();
        Monocle::Entity::Add(System::MakeObject<Coroutine>(this->IncrementStats(shouldAdvance), true));
        overworld->ShowInputUI = false;
        overworld->Mountain->SnapState(this->Data->MountainState);
        overworld->Mountain->SnapCamera(this->Area.ID, this->Data->MountainZoom, false);
        overworld->Mountain->EaseCamera(this->Area.ID, this->Data->MountainSelect, System::Nullable<float>(1.f), true, false);
        this->OverworldStartMode = start;
        return true;
    }
    this->Position = this->get_ClosePosition();
    return false;
}

System::SharedPtr<System::Collections::IEnumerator> OuiChapterPanel::Enter(System::SharedPtr<Oui> from)
{
    this->Visible = true;
    this->Area.Mode = Celeste::AreaMode::Normal;
    this->Reset();
    Celeste::Oui::get_Overworld()->Mountain->EaseCamera(this->Area.ID, this->Data->MountainSelect, nullptr, true, false);
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() * 4.f)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
        this->Position = this->get_ClosePosition() + (this->get_OpenPosition() - this->get_ClosePosition()) * Ease::CubeOut(p);
    }
    this->Position = this->get_OpenPosition();
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void OuiChapterPanel::Reset()
{
    this->Area = SaveData::Instance->LastArea;
    this->Data = AreaData::Areas->idx_get(this->Area.ID);
    this->RealStats = SaveData::Instance->Areas->idx_get(this->Area.ID);
    if (SaveData::Instance->CurrentSession != nullptr && SaveData::Instance->CurrentSession->OldStats != nullptr && SaveData::Instance->CurrentSession->Area.ID == this->Area.ID)
    {
        this->DisplayedStats = SaveData::Instance->CurrentSession->OldStats;
        SaveData::Instance->CurrentSession.reset();
    }
    else
    {
        this->DisplayedStats = this->RealStats;
    }
    this->height = (float)this->GetModeHeight();
    this->modes->Clear();
    bool flag = false;
    if (!this->Data->Interlude && this->Data->HasMode(Celeste::AreaMode::BSide) && (this->DisplayedStats->Cassette || ((SaveData::Instance->DebugMode || SaveData::Instance->CheatMode) && this->DisplayedStats->Cassette == this->RealStats->Cassette)))
    {
        flag = true;
    }
    bool flag2 = !this->Data->Interlude && this->Data->HasMode(Celeste::AreaMode::CSide) && SaveData::Instance->get_UnlockedModes() >= 3 && Celeste::Celeste::PlayMode != Celeste::Celeste::PlayModes::Event;
    this->modes->Add([&]{ auto tmp_0 = System::MakeObject<OuiChapterPanel::Option>(); tmp_0->Label = Dialog::Clean(this->Data->Interlude ? System::String(u"FILE_BEGIN") : System::String(u"overworld_normal"), nullptr).ToUpper(); tmp_0->Icon = GFX::Gui->idx_get(u"menu/play"); tmp_0->ID = u"A"; return tmp_0; }());
    if (flag)
    {
        this->AddRemixButton();
    }
    if (flag2)
    {
        this->modes->Add([&]{ auto tmp_1 = System::MakeObject<OuiChapterPanel::Option>(); tmp_1->Label = Dialog::Clean(u"overworld_remix2", nullptr); tmp_1->Icon = GFX::Gui->idx_get(u"menu/rmx2"); tmp_1->ID = u"C"; return tmp_1; }());
    }
    this->selectingMode = true;
    this->UpdateStats(false, nullptr, nullptr, nullptr);
    this->SetStatsPosition(false);
    for (int32_t i = 0; i < this->get_options()->get_Count(); i++)
    {
        this->get_options()->idx_get(i)->SlideTowards(i, this->get_options()->get_Count(), true);
    }
    this->chapter = Dialog::Get(u"area_chapter", nullptr).Replace(u"{x}", System::Convert::ToString(this->Area.get_ChapterIndex()).PadLeft(2));
    this->contentOffset = Microsoft::Xna::Framework::Vector2(440.f, 120.f);
    this->initialized = true;
}

int32_t OuiChapterPanel::GetModeHeight()
{
    System::SharedPtr<AreaModeStats> areaModeStats = this->RealStats->Modes[(int32_t)this->Area.Mode];
    bool flag = areaModeStats->Strawberries->get_Count() <= 0;
    if (!this->Data->Interlude && ((areaModeStats->Deaths > 0 && this->Area.Mode != Celeste::AreaMode::Normal) || areaModeStats->Completed || areaModeStats->HeartGem))
    {
        flag = false;
    }
    if (!flag)
    {
        return 540;
    }
    return 300;
}

System::SharedPtr<OuiChapterPanel::Option> OuiChapterPanel::AddRemixButton()
{
    System::SharedPtr<OuiChapterPanel::Option> option = System::MakeObject<OuiChapterPanel::Option>();
    option->Label = Dialog::Clean(u"overworld_remix", nullptr);
    option->Icon = GFX::Gui->idx_get(u"menu/remix");
    option->ID = u"B";
    this->modes->Insert(1, option);
    return option;
}

System::SharedPtr<System::Collections::IEnumerator> OuiChapterPanel::Leave(System::SharedPtr<Oui> next)
{
    Celeste::Oui::get_Overworld()->Mountain->EaseCamera(this->Area.ID, this->Data->MountainIdle, nullptr, true, false);
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->EaseOut(true), true));
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> OuiChapterPanel::EaseOut(bool removeChildren /* = true*/)
{
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() * 4.f)
    {
        this->Position = this->get_OpenPosition() + (this->get_ClosePosition() - this->get_OpenPosition()) * Ease::CubeIn(p);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    if (!Celeste::Oui::get_Selected())
    {
        this->Visible = false;
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void OuiChapterPanel::Start(System::String checkpoint /* = nullptr*/)
{
    this->Focused = false;
    Audio::Play(u"event:/ui/world_map/chapter/checkpoint_start");
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->StartRoutine(checkpoint), true));
}

System::SharedPtr<System::Collections::IEnumerator> OuiChapterPanel::StartRoutine(System::String checkpoint /* = nullptr*/)
{
    this->EnteringChapter = true;
    Celeste::Oui::get_Overworld()->Maddy->Hide(false);
    Celeste::Oui::get_Overworld()->Mountain->EaseCamera(this->Area.ID, this->Data->MountainZoom, System::Nullable<float>(1.f), true, false);
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->EaseOut(false), true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    ScreenWipe::WipeColor = Microsoft::Xna::Framework::Color::get_Black();
    AreaData::Get(this->Area)->Wipe(Celeste::Oui::get_Overworld(), false, static_cast<System::Action<>>(nullptr));
    Audio::SetMusic(nullptr, true, true);
    Audio::SetAmbience(nullptr, true);
    if ((this->Area.ID == 0 || this->Area.ID == 9) && checkpoint == nullptr && this->Area.Mode == Celeste::AreaMode::Normal)
    {
        Celeste::Oui::get_Overworld()->get_RendererList()->UpdateLists();
        Celeste::Oui::get_Overworld()->get_RendererList()->MoveToFront(Celeste::Oui::get_Overworld()->Snow);
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    LevelEnter::Go(System::MakeObject<Session>(this->Area, checkpoint, nullptr), false);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void OuiChapterPanel::Swap()
{
    this->Focused = false;
    Celeste::Oui::get_Overworld()->ShowInputUI = !this->selectingMode;
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->SwapRoutine(), true));
}

System::SharedPtr<System::Collections::IEnumerator> OuiChapterPanel::SwapRoutine()
{
    float fromHeight = this->height;
    int32_t toHeight = this->selectingMode ? 730 : this->GetModeHeight();
    this->resizing = true;
    this->PlayExpandSfx(fromHeight, (float)toHeight);
    float offset = 800.f;
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() * 4.f)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
        this->contentOffset.X = 440.f + offset * Ease::CubeIn(p);
        this->height = Microsoft::Xna::Framework::MathHelper::Lerp(fromHeight, (float)toHeight, Ease::CubeOut(p * 0.5f));
    }
    this->selectingMode = !this->selectingMode;
    if (!this->selectingMode)
    {
        System::SharedPtr<System::Collections::Generic::HashSet<System::String>> hashSet = SaveData::Instance->GetCheckpoints(this->Area);
        int32_t siblings = hashSet->get_Count() + 1;
        this->checkpoints->Clear();
        this->checkpoints->Add([&]{ auto tmp_2 = System::MakeObject<OuiChapterPanel::Option>(); tmp_2->Label = Dialog::Clean(u"overworld_start", nullptr); tmp_2->BgColor = Calc::HexToColor(u"eabe26"); tmp_2->Icon = GFX::Gui->idx_get(u"areaselect/startpoint"); tmp_2->CheckpointLevelName = nullptr; tmp_2->CheckpointRotation = (float)Calc::Choose(Calc::Random, -1, 1) * Calc::Range(Calc::Random, 0.05f, 0.2f); tmp_2->CheckpointOffset = Microsoft::Xna::Framework::Vector2((float)Calc::Range(Calc::Random, -16, 16), (float)Calc::Range(Calc::Random, -16, 16)); tmp_2->Large = false; tmp_2->Siblings = siblings; return tmp_2; }());
        
        {
            auto text_enumerator = (hashSet)->GetEnumerator();
            while (text_enumerator->MoveNext())
            {
                auto&& text = text_enumerator->get_Current();
                
                this->checkpoints->Add([&]{ auto tmp_3 = System::MakeObject<OuiChapterPanel::Option>(); tmp_3->Label = AreaData::GetCheckpointName(this->Area, text); tmp_3->Icon = GFX::Gui->idx_get(u"areaselect/checkpoint"); tmp_3->CheckpointLevelName = text; tmp_3->CheckpointRotation = (float)Calc::Choose(Calc::Random, -1, 1) * Calc::Range(Calc::Random, 0.05f, 0.2f); tmp_3->CheckpointOffset = Microsoft::Xna::Framework::Vector2((float)Calc::Range(Calc::Random, -16, 16), (float)Calc::Range(Calc::Random, -16, 16)); tmp_3->Large = false; tmp_3->Siblings = siblings; return tmp_3; }());
            }
        }
        if (!this->RealStats->Modes[(int32_t)this->Area.Mode]->Completed && !SaveData::Instance->DebugMode && !SaveData::Instance->CheatMode)
        {
            this->set_option(this->checkpoints->get_Count() - 1);
            for (int32_t i = 0; i < this->checkpoints->get_Count() - 1; i++)
            {
                this->get_options()->idx_get(i)->CheckpointSlideOut = 1.f;
            }
        }
        else
        {
            this->set_option(0);
        }
        for (int32_t j = 0; j < this->get_options()->get_Count(); j++)
        {
            this->get_options()->idx_get(j)->SlideTowards(j, this->get_options()->get_Count(), true);
        }
    }
    this->get_options()->idx_get(this->get_option())->Pop = 1.f;
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() * 4.f)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
        this->height = Microsoft::Xna::Framework::MathHelper::Lerp(fromHeight, (float)toHeight, Ease::CubeOut(System::Math::Min(1.f, 0.5f + p * 0.5f)));
        this->contentOffset.X = 440.f + offset * (1.f - Ease::CubeOut(p));
    }
    this->contentOffset.X = 440.f;
    this->height = (float)toHeight;
    this->Focused = true;
    this->resizing = false;
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void OuiChapterPanel::Update()
{
    if (!this->initialized)
    {
        return;
    }
    Monocle::Entity::Update();
    for (int32_t i = 0; i < this->get_options()->get_Count(); i++)
    {
        System::SharedPtr<OuiChapterPanel::Option> option = this->get_options()->idx_get(i);
        option->Pop = Calc::Approach(option->Pop, (this->get_option() == i) ? 1.f : 0.f, Engine::get_DeltaTime() * 4.f);
        option->Appear = Calc::Approach(option->Appear, 1.f, Engine::get_DeltaTime() * 3.f);
        option->CheckpointSlideOut = Calc::Approach(option->CheckpointSlideOut, (float)((this->get_option() > i) ? 1 : 0), Engine::get_DeltaTime() * 4.f);
        option->Faded = Calc::Approach(option->Faded, (float)((this->get_option() == i || option->Appeared) ? 0 : 1), Engine::get_DeltaTime() * 4.f);
        option->SlideTowards(i, this->get_options()->get_Count(), false);
    }
    if (this->selectingMode && !this->resizing)
    {
        this->height = Calc::Approach(this->height, (float)this->GetModeHeight(), Engine::get_DeltaTime() * 1600.f);
    }
    if (Celeste::Oui::get_Selected() && this->Focused)
    {
        if (Input::MenuLeft->get_Pressed() && this->get_option() > 0)
        {
            Audio::Play(u"event:/ui/world_map/chapter/tab_roll_left");
            int32_t option2 = this->get_option();
            this->set_option(option2 - 1);
            this->wiggler->Start();
            if (this->selectingMode)
            {
                this->UpdateStats(true, nullptr, nullptr, nullptr);
                this->PlayExpandSfx(this->height, (float)this->GetModeHeight());
            }
            else
            {
                Audio::Play(u"event:/ui/world_map/chapter/checkpoint_photo_add");
            }
        }
        else if (Input::MenuRight->get_Pressed() && this->get_option() + 1 < this->get_options()->get_Count())
        {
            Audio::Play(u"event:/ui/world_map/chapter/tab_roll_right");
            int32_t option2 = this->get_option();
            this->set_option(option2 + 1);
            this->wiggler->Start();
            if (this->selectingMode)
            {
                this->UpdateStats(true, nullptr, nullptr, nullptr);
                this->PlayExpandSfx(this->height, (float)this->GetModeHeight());
            }
            else
            {
                Audio::Play(u"event:/ui/world_map/chapter/checkpoint_photo_remove");
            }
        }
        else if (Input::MenuConfirm->get_Pressed())
        {
            if (this->selectingMode)
            {
                if (!SaveData::Instance->FoundAnyCheckpoints(this->Area))
                {
                    this->Start(nullptr);
                }
                else
                {
                    Audio::Play(u"event:/ui/world_map/chapter/level_select");
                    this->Swap();
                }
            }
            else
            {
                this->Start(this->get_options()->idx_get(this->get_option())->CheckpointLevelName);
            }
        }
        else if (Input::MenuCancel->get_Pressed())
        {
            if (this->selectingMode)
            {
                Audio::Play(u"event:/ui/world_map/chapter/back");
                Celeste::Oui::get_Overworld()->Goto<System::SharedPtr<OuiChapterSelect> >();
            }
            else
            {
                Audio::Play(u"event:/ui/world_map/chapter/checkpoint_back");
                this->Swap();
            }
        }
    }
    this->SetStatsPosition(true);
}

void OuiChapterPanel::Render()
{
    if (!this->initialized)
    {
        return;
    }
    Microsoft::Xna::Framework::Vector2 optionsRenderPosition = this->get_OptionsRenderPosition();
    for (int32_t i = 0; i < this->get_options()->get_Count(); i++)
    {
        if (!this->get_options()->idx_get(i)->get_OnTopOfUI())
        {
            this->get_options()->idx_get(i)->Render(optionsRenderPosition, this->get_option() == i, this->wiggler, this->modeAppearWiggler);
        }
    }
    bool flag = false;
    if (this->RealStats->Modes[(int32_t)this->Area.Mode]->Completed)
    {
        int32_t mode = (int32_t)this->Area.Mode;
        
        {
            auto entityData_enumerator = (AreaData::Areas->idx_get(this->Area.ID)->Mode[mode]->MapData->Goldenberries)->GetEnumerator();
            while (entityData_enumerator->MoveNext())
            {
                auto&& entityData = entityData_enumerator->get_Current();
                
                EntityID item(entityData->Level->Name, entityData->ID);
                if (this->RealStats->Modes[mode]->Strawberries->Contains(item))
                {
                    flag = true;
                    break;
                }
            }
        }
    }
    System::SharedPtr<MTexture> mtexture = GFX::Gui->idx_get((!flag) ? System::String(u"areaselect/cardtop") : System::String(u"areaselect/cardtop_golden"));
    mtexture->Draw(this->Position + Microsoft::Xna::Framework::Vector2(0.f, -32.f));
    System::SharedPtr<MTexture> mtexture2 = GFX::Gui->idx_get((!flag) ? System::String(u"areaselect/card") : System::String(u"areaselect/card_golden"));
    this->card = mtexture2->GetSubtexture(0, mtexture2->get_Height() - (int32_t)this->height, mtexture2->get_Width(), (int32_t)this->height, this->card);
    this->card->Draw(this->Position + Microsoft::Xna::Framework::Vector2(0.f, (float)(-32 + mtexture->get_Height())));
    for (int32_t j = 0; j < this->get_options()->get_Count(); j++)
    {
        if (this->get_options()->idx_get(j)->get_OnTopOfUI())
        {
            this->get_options()->idx_get(j)->Render(optionsRenderPosition, this->get_option() == j, this->wiggler, this->modeAppearWiggler);
        }
    }
    ActiveFont::Draw(this->get_options()->idx_get(this->get_option())->Label, optionsRenderPosition + Microsoft::Xna::Framework::Vector2(0.f, -140.f), Microsoft::Xna::Framework::Vector2::get_One() * 0.5f, Microsoft::Xna::Framework::Vector2::get_One() * (1.f + this->wiggler->get_Value() * 0.1f), Microsoft::Xna::Framework::Color::get_Black() * 0.8f);
    if (this->selectingMode)
    {
        this->strawberries->Position = this->contentOffset + Microsoft::Xna::Framework::Vector2(0.f, 170.f) + this->strawberriesOffset;
        this->deaths->Position = this->contentOffset + Microsoft::Xna::Framework::Vector2(0.f, 170.f) + this->deathsOffset;
        this->heart->Position = this->contentOffset + Microsoft::Xna::Framework::Vector2(0.f, 170.f) + this->heartOffset;
        Monocle::Entity::Render();
    }
    if (!this->selectingMode)
    {
        Microsoft::Xna::Framework::Vector2 center = this->Position + Microsoft::Xna::Framework::Vector2(this->contentOffset.X, 340.f);
        for (int32_t k = this->get_options()->get_Count() - 1; k >= 0; k--)
        {
            this->DrawCheckpoint(center, this->get_options()->idx_get(k), k);
        }
    }
    GFX::Gui->idx_get(u"areaselect/title")->Draw(this->Position + Microsoft::Xna::Framework::Vector2(-60.f, 0.f), Microsoft::Xna::Framework::Vector2::get_Zero(), this->Data->TitleBaseColor);
    GFX::Gui->idx_get(u"areaselect/accent")->Draw(this->Position + Microsoft::Xna::Framework::Vector2(-60.f, 0.f), Microsoft::Xna::Framework::Vector2::get_Zero(), this->Data->TitleAccentColor);
    System::String text = Dialog::Clean(AreaData::Get(this->Area)->Name, nullptr);
    if (this->Data->Interlude)
    {
        ActiveFont::Draw(text, this->Position + this->get_IconOffset() + Microsoft::Xna::Framework::Vector2(-100.f, 0.f), Microsoft::Xna::Framework::Vector2(1.f, 0.5f), Microsoft::Xna::Framework::Vector2::get_One() * 1.f, this->Data->TitleTextColor * 0.8f);
    }
    else
    {
        ActiveFont::Draw(this->chapter, this->Position + this->get_IconOffset() + Microsoft::Xna::Framework::Vector2(-100.f, -2.f), Microsoft::Xna::Framework::Vector2(1.f, 1.f), Microsoft::Xna::Framework::Vector2::get_One() * 0.6f, this->Data->TitleAccentColor * 0.8f);
        ActiveFont::Draw(text, this->Position + this->get_IconOffset() + Microsoft::Xna::Framework::Vector2(-100.f, -18.f), Microsoft::Xna::Framework::Vector2(1.f, 0.f), Microsoft::Xna::Framework::Vector2::get_One() * 1.f, this->Data->TitleTextColor * 0.8f);
    }
    if (this->spotlightAlpha > 0.f)
    {
        HiresRenderer::EndRender();
        SpotlightWipe::DrawSpotlight(this->spotlightPosition, this->spotlightRadius, Microsoft::Xna::Framework::Color::get_Black() * this->spotlightAlpha);
        HiresRenderer::BeginRender(nullptr, nullptr);
    }
}

void OuiChapterPanel::DrawCheckpoint(Microsoft::Xna::Framework::Vector2 center, System::SharedPtr<OuiChapterPanel::Option> option, int32_t checkpointIndex)
{
    System::SharedPtr<MTexture> checkpointPreview = this->GetCheckpointPreview(this->Area, option->CheckpointLevelName);
    System::SharedPtr<MTexture> mtexture = MTN::Checkpoints->idx_get(u"polaroid");
    float checkpointRotation = option->CheckpointRotation;
    Microsoft::Xna::Framework::Vector2 vector = center + option->CheckpointOffset;
    vector += Microsoft::Xna::Framework::Vector2::get_UnitX() * 800.f * Ease::CubeIn(option->CheckpointSlideOut);
    mtexture->DrawCentered(vector, Microsoft::Xna::Framework::Color::get_White(), 0.75f, checkpointRotation);
    System::SharedPtr<MTexture> mtexture2 = GFX::Gui->idx_get(u"collectables/strawberry");
    if (checkpointPreview != nullptr)
    {
        Microsoft::Xna::Framework::Vector2 vector2 = Microsoft::Xna::Framework::Vector2::get_One() * 0.75f;
        if (SaveData::Instance->Assists.MirrorMode)
        {
            vector2.X = -vector2.X;
        }
        vector2 *= 720.f / (float)checkpointPreview->get_Width();
        HiresRenderer::EndRender();
        HiresRenderer::BeginRender(Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend, Microsoft::Xna::Framework::Graphics::SamplerState::PointClamp);
        checkpointPreview->DrawCentered(vector, Microsoft::Xna::Framework::Color::get_White(), vector2, checkpointRotation);
        HiresRenderer::EndRender();
        HiresRenderer::BeginRender(nullptr, nullptr);
    }
    int32_t mode = (int32_t)this->Area.Mode;
    if (this->RealStats->Modes[mode]->Completed || SaveData::Instance->CheatMode || SaveData::Instance->DebugMode)
    {
        Microsoft::Xna::Framework::Vector2 vector3(300.f, 220.f);
        vector3 = vector + Calc::Rotate(vector3, checkpointRotation);
        int32_t num = 0;
        if (checkpointIndex == 0)
        {
            num = this->Data->Mode[mode]->StartStrawberries;
        }
        else
        {
            num = this->Data->Mode[mode]->Checkpoints[checkpointIndex - 1]->Strawberries;
        }
        System::ArrayPtr<bool> array = System::MakeArray<bool>(num, false);
        
        {
            auto entityID_enumerator = (this->RealStats->Modes[mode]->Strawberries)->GetEnumerator();
            while (entityID_enumerator->MoveNext())
            {
                auto&& entityID = entityID_enumerator->get_Current();
                
                for (int32_t i = 0; i < num; i++)
                {
                    System::SharedPtr<EntityData> entityData = this->Data->Mode[mode]->StrawberriesByCheckpoint[checkpointIndex][i];
                    if (entityData != nullptr && entityData->Level->Name == entityID.Level && entityData->ID == entityID.ID)
                    {
                        array[i] = true;
                    }
                }
            }
        }
        Microsoft::Xna::Framework::Vector2 value = Calc::AngleToVector(checkpointRotation, 1.f);
        Microsoft::Xna::Framework::Vector2 vector4 = vector3 - value * (float)num * 44.f;
        if (this->Area.Mode == Celeste::AreaMode::Normal && this->Data->CassetteCheckpointIndex == checkpointIndex)
        {
            Microsoft::Xna::Framework::Vector2 position = vector4 - value * 60.f;
            if (this->RealStats->Cassette)
            {
                MTN::Journal->idx_get(u"cassette")->DrawCentered(position, Microsoft::Xna::Framework::Color::get_White(), 1.f, checkpointRotation);
            }
            else
            {
                MTN::Journal->idx_get(u"cassette_outline")->DrawCentered(position, Microsoft::Xna::Framework::Color::get_DarkGray(), 1.f, checkpointRotation);
            }
        }
        for (int32_t j = 0; j < num; j++)
        {
            mtexture2->DrawCentered(vector4, array[j] ? Microsoft::Xna::Framework::Color::get_White() : (Microsoft::Xna::Framework::Color::get_Black() * 0.3f), 0.5f, checkpointRotation);
            vector4 += value * 44.f;
        }
    }
}

void OuiChapterPanel::UpdateStats(bool wiggle /* = true*/, System::Nullable<bool> overrideStrawberryWiggle /* = nullptr*/, System::Nullable<bool> overrideDeathWiggle /* = nullptr*/, System::Nullable<bool> overrideHeartWiggle /* = nullptr*/)
{
    System::SharedPtr<AreaModeStats> areaModeStats = this->DisplayedStats->Modes[(int32_t)this->Area.Mode];
    System::SharedPtr<AreaData> areaData = AreaData::Get(this->Area);
    this->deaths->Visible = (areaModeStats->Deaths > 0 && (this->Area.Mode != Celeste::AreaMode::Normal || this->RealStats->Modes[(int32_t)this->Area.Mode]->Completed) && !AreaData::Get(this->Area)->Interlude);
    this->deaths->set_Amount(areaModeStats->Deaths);
    this->deaths->SetMode(areaData->IsFinal ? Celeste::AreaMode::CSide : this->Area.Mode);
    this->heart->Visible = (areaModeStats->HeartGem && !areaData->Interlude && areaData->CanFullClear);
    this->heart->SetCurrentMode(this->Area.Mode, areaModeStats->HeartGem);
    this->strawberries->Visible = ((areaModeStats->TotalStrawberries > 0 || (areaModeStats->Completed && this->Area.Mode == Celeste::AreaMode::Normal && AreaData::Get(this->Area)->Mode[0]->TotalStrawberries > 0)) && !AreaData::Get(this->Area)->Interlude);
    this->strawberries->set_Amount(areaModeStats->TotalStrawberries);
    this->strawberries->set_OutOf(this->Data->Mode[0]->TotalStrawberries);
    this->strawberries->set_ShowOutOf((areaModeStats->Completed && this->Area.Mode == Celeste::AreaMode::Normal));
    this->strawberries->Golden = (this->Area.Mode > Celeste::AreaMode::Normal);
    if (wiggle)
    {
        if (this->strawberries->Visible && (overrideStrawberryWiggle == nullptr || overrideStrawberryWiggle.get_Value()))
        {
            this->strawberries->Wiggle();
        }
        if (this->heart->Visible && (overrideHeartWiggle == nullptr || overrideHeartWiggle.get_Value()))
        {
            this->heart->Wiggle();
        }
        if (this->deaths->Visible && (overrideDeathWiggle == nullptr || overrideDeathWiggle.get_Value()))
        {
            this->deaths->Wiggle();
        }
    }
}

void OuiChapterPanel::SetStatsPosition(bool approach)
{
    if (this->heart->Visible && (this->strawberries->Visible || this->deaths->Visible))
    {
        this->heartOffset = this->Approach(this->heartOffset, Microsoft::Xna::Framework::Vector2(-120.f, 0.f), !approach);
        this->strawberriesOffset = this->Approach(this->strawberriesOffset, Microsoft::Xna::Framework::Vector2(120.f, (float)(this->deaths->Visible ? -40 : 0)), !approach);
        this->deathsOffset = this->Approach(this->deathsOffset, Microsoft::Xna::Framework::Vector2(120.f, (float)(this->strawberries->Visible ? 40 : 0)), !approach);
        return;
    }
    if (this->heart->Visible)
    {
        this->heartOffset = this->Approach(this->heartOffset, Microsoft::Xna::Framework::Vector2::get_Zero(), !approach);
        return;
    }
    this->strawberriesOffset = this->Approach(this->strawberriesOffset, Microsoft::Xna::Framework::Vector2(0.f, (float)(this->deaths->Visible ? -40 : 0)), !approach);
    this->deathsOffset = this->Approach(this->deathsOffset, Microsoft::Xna::Framework::Vector2(0.f, (float)(this->strawberries->Visible ? 40 : 0)), !approach);
}

Microsoft::Xna::Framework::Vector2 OuiChapterPanel::Approach(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to, bool snap)
{
    if (snap)
    {
        return to;
    }
    return from += (to - from) * (1.f - (float)System::Math::Pow(0.0010000000474974513, (double)Engine::get_DeltaTime()));
}

System::SharedPtr<System::Collections::IEnumerator> OuiChapterPanel::IncrementStatsDisplay(System::SharedPtr<AreaModeStats> modeStats, System::SharedPtr<AreaModeStats> newModeStats, bool doHeartGem, bool doStrawberries, bool doDeaths, bool doRemixUnlock)
{
    if (doHeartGem)
    {
        Audio::Play(u"event:/ui/postgame/crystal_heart");
        this->heart->Visible = true;
        this->heart->SetCurrentMode(this->Area.Mode, true);
        this->heart->Appear(this->Area.Mode);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 1.8f;
        
    }
    if (doStrawberries)
    {
        this->strawberries->CanWiggle = true;
        this->strawberries->Visible = true;
        while (newModeStats->TotalStrawberries > modeStats->TotalStrawberries)
        {
            int32_t num = newModeStats->TotalStrawberries - modeStats->TotalStrawberries;
            if (num < 3)
            {
                // CSPORTCPP: Unsupported statement type YieldReturnStatement
                //yield return 0.3f;
                
            }
            else if (num < 8)
            {
                // CSPORTCPP: Unsupported statement type YieldReturnStatement
                //yield return 0.2f;
                
            }
            else
            {
                // CSPORTCPP: Unsupported statement type YieldReturnStatement
                //yield return 0.1f;
                
                modeStats->TotalStrawberries++;
            }
            modeStats->TotalStrawberries++;
            this->strawberries->set_Amount(modeStats->TotalStrawberries);
            Input::Rumble(Celeste::RumbleStrength::Light, Celeste::RumbleLength::Short);
        }
        this->strawberries->CanWiggle = false;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.5f;
        
        if (newModeStats->Completed && !modeStats->Completed && this->Area.Mode == Celeste::AreaMode::Normal)
        {
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return 0.25f;
            
            Audio::Play((this->strawberries->get_Amount() >= this->Data->Mode[0]->TotalStrawberries) ? System::String(u"event:/ui/postgame/strawberry_total_all") : System::String(u"event:/ui/postgame/strawberry_total"));
            this->strawberries->set_OutOf(this->Data->Mode[0]->TotalStrawberries);
            this->strawberries->set_ShowOutOf(true);
            this->strawberries->Wiggle();
            modeStats->Completed = true;
            Input::Rumble(Celeste::RumbleStrength::Light, Celeste::RumbleLength::Medium);
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return 0.6f;
            
        }
    }
    if (doDeaths)
    {
        Audio::Play(u"event:/ui/postgame/death_appear");
        this->deaths->CanWiggle = true;
        this->deaths->Visible = true;
        while (newModeStats->Deaths > modeStats->Deaths)
        {
            int32_t add;
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return this.HandleDeathTick (modeStats.Deaths, newModeStats.Deaths, out add);
            
            modeStats->Deaths += add;
            this->deaths->set_Amount(modeStats->Deaths);
            if (modeStats->Deaths >= newModeStats->Deaths)
            {
                Audio::Play(u"event:/ui/postgame/death_final");
            }
            else
            {
                Audio::Play(u"event:/ui/postgame/death_count");
            }
            Input::Rumble(Celeste::RumbleStrength::Light, Celeste::RumbleLength::Short);
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.8f;
        
        this->deaths->CanWiggle = false;
    }
    if (doRemixUnlock)
    {
        this->bSideUnlockSfx = Audio::Play(u"event:/ui/postgame/unlock_bside");
        System::SharedPtr<OuiChapterPanel::Option> o = this->AddRemixButton();
        o->Appear = 0.f;
        o->IconEase = 0.f;
        o->Appeared = true;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.5f;
        
        this->spotlightPosition = o->GetRenderPosition(this->get_OptionsRenderPosition());
        for (float t = 0.f; t < 1.f; t += Engine::get_DeltaTime() / 0.5f)
        {
            this->spotlightAlpha = t * 0.9f;
            this->spotlightRadius = 128.f * Ease::CubeOut(t);
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.3f;
        
        while ((o->IconEase += Engine::get_DeltaTime() * 2.f) < 1.f)
        {
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
        o->IconEase = 1.f;
        this->modeAppearWiggler->Start();
        Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Medium);
        this->remixUnlockText = System::MakeObject<AreaCompleteTitle>(this->spotlightPosition + Microsoft::Xna::Framework::Vector2(0.f, 80.f), Dialog::Clean(u"OVERWORLD_REMIX_UNLOCKED", nullptr), 1.f, false);
        this->remixUnlockText->set_Tag(BitTag::to_Int32(Tags::HUD));
        Celeste::Oui::get_Overworld()->Add(this->remixUnlockText);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 1.5f;
        
        for (float t = 0.f; t < 1.f; t += Engine::get_DeltaTime() / 0.5f)
        {
            this->spotlightAlpha = (1.f - t) * 0.5f;
            this->spotlightRadius = 128.f + 128.f * Ease::CubeOut(t);
            this->remixUnlockText->Alpha = 1.f - Ease::CubeOut(t);
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
        this->remixUnlockText->RemoveSelf();
        this->remixUnlockText.reset();
        o->Appeared = false;
        o.reset();
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> OuiChapterPanel::IncrementStats(bool shouldAdvance)
{
    this->Focused = false;
    Celeste::Oui::get_Overworld()->ShowInputUI = false;
    if (this->Data->Interlude)
    {
        if (shouldAdvance && this->OverworldStartMode == Celeste::Overworld::StartMode::AreaComplete)
        {
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return 1.2f;
            
            Celeste::Oui::get_Overworld()->Goto<System::SharedPtr<OuiChapterSelect> >()->AdvanceToNext();
        }
        else
        {
            this->Focused = true;
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
        // CSPORTCPP: Unsupported statement type YieldBreakStatement
        //yield break;
        
    }
    System::SharedPtr<AreaData> data = this->Data;
    System::SharedPtr<AreaStats> displayedStats = this->DisplayedStats;
    System::SharedPtr<AreaStats> areaStats = SaveData::Instance->Areas->idx_get(data->ID);
    System::SharedPtr<AreaModeStats> modeStats = displayedStats->Modes[(int32_t)this->Area.Mode];
    System::SharedPtr<AreaModeStats> newModeStats = areaStats->Modes[(int32_t)this->Area.Mode];
    bool doStrawberries = newModeStats->TotalStrawberries > modeStats->TotalStrawberries;
    bool doHeartGem = newModeStats->HeartGem && !modeStats->HeartGem;
    bool doDeaths = newModeStats->Deaths > modeStats->Deaths && (this->Area.Mode != Celeste::AreaMode::Normal || newModeStats->Completed);
    bool doRemixUnlock = this->Area.Mode == Celeste::AreaMode::Normal && data->HasMode(Celeste::AreaMode::BSide) && areaStats->Cassette && !displayedStats->Cassette;
    if (doStrawberries || doHeartGem || doDeaths || doRemixUnlock)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.8f;
        
    }
    bool skipped = false;
    System::SharedPtr<Coroutine> routine = System::MakeObject<Coroutine>(this->IncrementStatsDisplay(modeStats, newModeStats, doHeartGem, doStrawberries, doDeaths, doRemixUnlock), true);
    Monocle::Entity::Add(routine);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    while (!routine->get_Finished())
    {
        if (MInput::get_GamePads()[0]->Pressed(Microsoft::Xna::Framework::Input::Buttons::Start) || MInput::get_Keyboard()->Pressed(Microsoft::Xna::Framework::Input::Keys::Enter))
        {
            routine->Active = false;
            routine->RemoveSelf();
            skipped = true;
            Audio::Stop(this->bSideUnlockSfx, true);
            Audio::Play(u"event:/new_content/ui/skip_all");
            break;
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    if (skipped && doRemixUnlock)
    {
        this->spotlightAlpha = 0.f;
        this->spotlightRadius = 0.f;
        if (this->remixUnlockText != nullptr)
        {
            this->remixUnlockText->RemoveSelf();
            this->remixUnlockText.reset();
        }
        if (this->modes->get_Count() <= 1 || this->modes->idx_get(1)->ID != u"B")
        {
            this->AddRemixButton();
        }
        else
        {
            System::SharedPtr<OuiChapterPanel::Option> option = this->modes->idx_get(1);
            option->IconEase = 1.f;
            option->Appear = 1.f;
            option->Appeared = false;
        }
    }
    this->DisplayedStats = this->RealStats;
    if (skipped)
    {
        doStrawberries = (doStrawberries && modeStats->TotalStrawberries != newModeStats->TotalStrawberries);
        doDeaths &= (modeStats->Deaths != newModeStats->Deaths);
        doHeartGem = (doHeartGem && !this->heart->Visible);
        this->UpdateStats(true, System::Nullable<bool>(doStrawberries), System::Nullable<bool>(doDeaths), System::Nullable<bool>(doHeartGem));
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    routine.reset();
    if (shouldAdvance && this->OverworldStartMode == Celeste::Overworld::StartMode::AreaComplete)
    {
        if ((!doDeaths && !doStrawberries && !doHeartGem) || Settings::Instance->SpeedrunClock != Celeste::SpeedrunType::Off)
        {
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return 1.2f;
            
        }
        Celeste::Oui::get_Overworld()->Goto<System::SharedPtr<OuiChapterSelect> >()->AdvanceToNext();
    }
    else
    {
        this->Focused = true;
        Celeste::Oui::get_Overworld()->ShowInputUI = true;
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

float OuiChapterPanel::HandleDeathTick(int32_t oldDeaths, int32_t newDeaths, int32_t& add)
{
    int32_t num = newDeaths - oldDeaths;
    if (num < 3)
    {
        add = 1;
        return 0.3f;
    }
    if (num < 8)
    {
        add = 2;
        return 0.2f;
    }
    if (num < 30)
    {
        add = 5;
        return 0.1f;
    }
    if (num < 100)
    {
        add = 10;
        return 0.1f;
    }
    if (num < 1000)
    {
        add = 25;
        return 0.1f;
    }
    add = 100;
    return 0.1f;
}

void OuiChapterPanel::PlayExpandSfx(float currentHeight, float nextHeight)
{
    if (nextHeight > currentHeight)
    {
        Audio::Play(u"event:/ui/world_map/chapter/pane_expand");
        return;
    }
    if (nextHeight < currentHeight)
    {
        Audio::Play(u"event:/ui/world_map/chapter/pane_contract");
    }
}

System::String OuiChapterPanel::GetCheckpointPreviewName(AreaKey area, System::String level)
{
    if (level == nullptr)
    {
        return System::ObjectExt::ToString(area);
    }
    return System::ObjectExt::ToString(area) + u"_" + level;
}

System::SharedPtr<Monocle::MTexture> OuiChapterPanel::GetCheckpointPreview(AreaKey area, System::String level)
{
    System::String checkpointPreviewName = OuiChapterPanel::GetCheckpointPreviewName(area, level);
    if (MTN::Checkpoints->Has(checkpointPreviewName))
    {
        return MTN::Checkpoints->idx_get(checkpointPreviewName);
    }
    return nullptr;
}

OuiChapterPanel::~OuiChapterPanel()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void OuiChapterPanel::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Oui::GetSharedMembers(result);
    
    result.Add("Celeste::OuiChapterPanel::Area", this->Area);
    result.Add("Celeste::OuiChapterPanel::RealStats", this->RealStats);
    result.Add("Celeste::OuiChapterPanel::DisplayedStats", this->DisplayedStats);
    result.Add("Celeste::OuiChapterPanel::Data", this->Data);
    result.Add("Celeste::OuiChapterPanel::OverworldStartMode", this->OverworldStartMode);
    result.Add("Celeste::OuiChapterPanel::wiggler", this->wiggler);
    result.Add("Celeste::OuiChapterPanel::modeAppearWiggler", this->modeAppearWiggler);
    result.Add("Celeste::OuiChapterPanel::card", this->card);
    result.Add("Celeste::OuiChapterPanel::contentOffset", this->contentOffset);
    result.Add("Celeste::OuiChapterPanel::spotlightPosition", this->spotlightPosition);
    result.Add("Celeste::OuiChapterPanel::remixUnlockText", this->remixUnlockText);
    result.Add("Celeste::OuiChapterPanel::strawberries", this->strawberries);
    result.Add("Celeste::OuiChapterPanel::strawberriesOffset", this->strawberriesOffset);
    result.Add("Celeste::OuiChapterPanel::deaths", this->deaths);
    result.Add("Celeste::OuiChapterPanel::deathsOffset", this->deathsOffset);
    result.Add("Celeste::OuiChapterPanel::heart", this->heart);
    result.Add("Celeste::OuiChapterPanel::heartOffset", this->heartOffset);
    result.Add("Celeste::OuiChapterPanel::modes", this->modes);
    result.Add("Celeste::OuiChapterPanel::checkpoints", this->checkpoints);
    result.Add("Celeste::OuiChapterPanel::bSideUnlockSfx", this->bSideUnlockSfx);
}
#endif

} // namespace Celeste
