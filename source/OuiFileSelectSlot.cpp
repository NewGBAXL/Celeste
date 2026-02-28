#include "OuiFileSelectSlot.h"

#include <xml/xml_element.h>
#include <system/setters_wrap.h>
#include <system/scope_guard.h>
#include <system/details/lambda_capture_holder.h>
#include <system/collections/ienumerator_ng.h>
#include <functional>

#include "TextMenu.h"
#include "Tags.h"
#include "StrawberriesCounter.h"
#include "Settings.h"
#include "Session.h"
#include "SaveData.h"
#include "Overworld.h"
#include "OuiFileSelect.h"
#include "OuiFileNaming.h"
#include "OuiChapterSelect.h"
#include "OuiAssistMode.h"
#include "MTN.h"
#include "MountainRenderer.h"
#include "MountainCamera.h"
#include "Monocle/Wiggler.h"
#include "Monocle/VirtualButton.h"
#include "Monocle/SpriteDataSource.h"
#include "Monocle/SpriteData.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/RendererList.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Monocle/Atlas.h"
#include "Maddy3D.h"
#include "LevelEnter.h"
#include "Language.h"
#include "Input.h"
#include "HiresSnow.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "FadeWipe.h"
#include "Dialog.h"
#include "DeathsCounter.h"
#include "Audio.h"
#include "AreaStats.h"
#include "AreaModeStats.h"
#include "AreaMode.h"
#include "AreaKey.h"
#include "AreaData.h"
#include "ActiveFont.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1462339266u, ::Celeste::OuiFileSelectSlot::Button, ThisTypeBaseTypesInfo);

OuiFileSelectSlot::Button::Button() : Scale(1.f)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void OuiFileSelectSlot::Button::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::OuiFileSelectSlot::Button::Action", this->Action);
}
#endif


RTTI_INFO_IMPL_HASH(2800198096u, ::Celeste::OuiFileSelectSlot, ThisTypeBaseTypesInfo);

const int32_t OuiFileSelectSlot::height = 300;
const int32_t OuiFileSelectSlot::spacing = 10;
const float OuiFileSelectSlot::portraitSize = 200.f;

Microsoft::Xna::Framework::Vector2 OuiFileSelectSlot::get_IdlePosition()
{
    return Microsoft::Xna::Framework::Vector2(960.f, (float)(540 + 310 * (this->FileSlot - 1)));
}

Microsoft::Xna::Framework::Vector2 OuiFileSelectSlot::get_SelectedPosition()
{
    return Microsoft::Xna::Framework::Vector2(960.f, 440.f);
}

bool OuiFileSelectSlot::get_highlighted()
{
    return this->fileSelect->SlotIndex == this->FileSlot;
}

bool OuiFileSelectSlot::get_selected()
{
    return this->fileSelect->SlotSelected && this->get_highlighted();
}

bool OuiFileSelectSlot::get_Golden()
{
    return !this->Corrupted && this->Exists && this->SaveData->TotalStrawberries >= 202;
}

System::SharedPtr<Monocle::Sprite> OuiFileSelectSlot::get_Card()
{
    if (!this->get_Golden())
    {
        return this->normalCard;
    }
    return this->goldCard;
}

System::SharedPtr<Monocle::Sprite> OuiFileSelectSlot::get_Ticket()
{
    if (!this->get_Golden())
    {
        return this->normalTicket;
    }
    return this->goldTicket;
}

OuiFileSelectSlot::OuiFileSelectSlot(int32_t index, System::SharedPtr<OuiFileSelect> fileSelect) : FileSlot(0)
    , AssistModeEnabled(false), VariantModeEnabled(false), Exists(false), Corrupted(false), FurthestArea(0)
    , HasBlackgems(false), Cassettes(System::MakeObject<System::Collections::Generic::List<bool>>())
    , HeartGems(System::MakeObject<System::Collections::Generic::List<System::ArrayPtr<bool>>>()), StartingGame(false)
    , Renaming(false), Assisting(false), deleting(false), highlightEase(0), highlightEaseDelay(0), selectedEase(0)
    , deletingEase(0), buttonIndex(0), deleteIndex(0), failedToDeleteEase(0), failedToDeleteTimer(0), screenFlash(0)
    , inputDelay(0), newgameFade(0), timeScale(1.f)
    , buttons(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<OuiFileSelectSlot::Button>>>())
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->FileSlot = index;
    this->fileSelect = fileSelect;
    System::setter_or_wrap(static_cast<Entity*>(this), &Entity::get_Tag, &Entity::set_Tag, (BitTag::to_Int32(Tags::HUD) | BitTag::to_Int32(Tags::PauseUpdate)));
    this->Visible = false;
    Monocle::Entity::Add(this->wiggler = Wiggler::Create(0.4f, 4.f, static_cast<System::Action<float>>(nullptr), false, false));
    this->normalTicket = System::MakeObject<Sprite>(MTN::FileSelect, u"ticket");
    this->normalTicket->AddLoop(u"idle", u"", 0.1f);
    this->normalTicket->Add(u"shine", u"", 0.1f, u"idle");
    this->normalTicket->CenterOrigin();
    this->normalTicket->Play(u"idle", false, false);
    this->normalCard = System::MakeObject<Sprite>(MTN::FileSelect, u"card");
    this->normalCard->AddLoop(u"idle", u"", 0.1f);
    this->normalCard->Add(u"shine", u"", 0.1f, u"idle");
    this->normalCard->CenterOrigin();
    this->normalCard->Play(u"idle", false, false);
    this->goldTicket = System::MakeObject<Sprite>(MTN::FileSelect, u"ticketShine");
    this->goldTicket->AddLoop(u"idle", u"", 0.1f, System::MakeArray<int32_t>(1, 0));
    this->goldTicket->Add(u"shine", u"", 0.05f, u"idle", System::MakeArray<int32_t>({0, 0, 0, 0, 0, 1, 2, 3, 4, 5}));
    this->goldTicket->CenterOrigin();
    this->goldTicket->Play(u"idle", false, false);
    this->goldCard = System::MakeObject<Sprite>(MTN::FileSelect, u"cardShine");
    this->goldCard->AddLoop(u"idle", u"", 0.1f, System::MakeArray<int32_t>({5}));
    this->goldCard->Add(u"shine", u"", 0.05f, u"idle");
    this->goldCard->CenterOrigin();
    this->goldCard->Play(u"idle", false, false);
}

MEMBER_FUNCTION_MAKE_OBJECT_DEFINITION(OuiFileSelectSlot, CODEPORTING_ARGS(int32_t index, System::SharedPtr<OuiFileSelect> fileSelect), CODEPORTING_ARGS(index,fileSelect));

OuiFileSelectSlot::OuiFileSelectSlot(int32_t index, System::SharedPtr<OuiFileSelect> fileSelect, bool corrupted)
    : OuiFileSelectSlot(index, fileSelect)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Corrupted = corrupted;
    this->Exists = corrupted;
    this->Setup();
}

OuiFileSelectSlot::OuiFileSelectSlot(int32_t index, System::SharedPtr<OuiFileSelect> fileSelect, System::SharedPtr<Celeste::SaveData> data)
    : OuiFileSelectSlot(index, fileSelect)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Exists = true;
    this->SaveData = data;
    this->Name = data->Name;
    if (!Dialog::Language->CanDisplay(this->Name))
    {
        this->Name = Dialog::Clean(u"FILE_DEFAULT", nullptr);
    }
    if (!Settings::Instance->VariantsUnlocked && data->get_TotalHeartGems() >= 24)
    {
        Settings::Instance->VariantsUnlocked = true;
    }
    this->AssistModeEnabled = data->AssistMode;
    this->VariantModeEnabled = data->VariantMode;
    Monocle::Entity::Add(this->Deaths = System::MakeObject<DeathsCounter>(Celeste::AreaMode::Normal, false, data->TotalDeaths, 0));
    Monocle::Entity::Add(this->Strawberries = System::MakeObject<StrawberriesCounter>(true, data->TotalStrawberries, 0, false));
    this->Time = Dialog::FileTime(data->Time);
    if (System::TimeSpan::FromTicks(data->Time).get_TotalHours() > 0.0)
    {
        this->timeScale = 0.725f;
    }
    this->FurthestArea = data->UnlockedAreas;
    
    {
        auto areaStats_enumerator = (data->Areas)->GetEnumerator();
        while (areaStats_enumerator->MoveNext())
        {
            auto&& areaStats = areaStats_enumerator->get_Current();
            
            if (areaStats->ID > data->UnlockedAreas)
            {
                break;
            }
            if (!AreaData::Areas->idx_get(areaStats->ID)->Interlude && AreaData::Areas->idx_get(areaStats->ID)->CanFullClear)
            {
                System::ArrayPtr<bool> array = System::MakeArray<bool>(3, false);
                for (int32_t i = 0; i < array->get_Length(); i++)
                {
                    array[i] = areaStats->Modes[i]->HeartGem;
                }
                this->Cassettes->Add(areaStats->Cassette);
                this->HeartGems->Add(array);
            }
        }
    }
    this->Setup();
}

void OuiFileSelectSlot::Setup()
{
    System::String text = u"portrait_madeline";
    System::String id = u"idle_normal";
    this->Portrait = GFX::PortraitsSpriteBank->Create(text);
    this->Portrait->Play(id, false, false);
    this->Portrait->Scale = Microsoft::Xna::Framework::Vector2::get_One() * (200.f / (float)Calc::AttrInt(GFX::PortraitsSpriteBank->SpriteData->idx_get(text)->Sources->idx_get(0)->XML, u"size", 160));
    Monocle::Entity::Add(this->Portrait);
}

void OuiFileSelectSlot::CreateButtons()
{
    this->buttons->Clear();
    System::SharedPtr<OuiFileSelectSlot::Button> item;
    if (this->Exists)
    {
        if (!this->Corrupted)
        {
            this->buttons->Add([&]{ auto tmp_0 = System::MakeObject<OuiFileSelectSlot::Button>(); tmp_0->Label = Dialog::Clean(u"file_continue", nullptr); tmp_0->Action = System::Delegate<void()>(&OuiFileSelectSlot::OnContinueSelected, this); return tmp_0; }());
            if (this->SaveData != nullptr)
            {
                System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<OuiFileSelectSlot::Button>>> list = this->buttons;
                System::SharedPtr<OuiFileSelectSlot::Button> button = System::MakeObject<OuiFileSelectSlot::Button>();
                button->Label = Dialog::Clean(System::String(u"FILE_ASSIST_") + (this->AssistModeEnabled ? System::String(u"ON") : System::String(u"OFF")), nullptr);
                button->Action = System::Delegate<void()>(&OuiFileSelectSlot::OnAssistSelected, this);
                button->Scale = 0.7f;
                item = button;
                this->assistButton = button;
                list->Add(item);
                if (Settings::Instance->VariantsUnlocked || this->SaveData->CheatMode)
                {
                    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<OuiFileSelectSlot::Button>>> list2 = this->buttons;
                    System::SharedPtr<OuiFileSelectSlot::Button> button2 = System::MakeObject<OuiFileSelectSlot::Button>();
                    button2->Label = Dialog::Clean(System::String(u"FILE_VARIANT_") + (this->VariantModeEnabled ? System::String(u"ON") : System::String(u"OFF")), nullptr);
                    button2->Action = System::Delegate<void()>(&OuiFileSelectSlot::OnVariantSelected, this);
                    button2->Scale = 0.7f;
                    item = button2;
                    this->variantButton = button2;
                    list2->Add(item);
                }
            }
        }
        this->buttons->Add([&]{ auto tmp_1 = System::MakeObject<OuiFileSelectSlot::Button>(); tmp_1->Label = Dialog::Clean(u"file_delete", nullptr); tmp_1->Action = System::Delegate<void()>(&OuiFileSelectSlot::OnDeleteSelected, this); tmp_1->Scale = 0.7f; return tmp_1; }());
        return;
    }
    this->buttons->Add([&]{ auto tmp_2 = System::MakeObject<OuiFileSelectSlot::Button>(); tmp_2->Label = Dialog::Clean(u"file_begin", nullptr); tmp_2->Action = System::Delegate<void()>(&OuiFileSelectSlot::OnNewGameSelected, this); return tmp_2; }());
    this->buttons->Add([&]{ auto tmp_3 = System::MakeObject<OuiFileSelectSlot::Button>(); tmp_3->Label = Dialog::Clean(u"file_rename", nullptr); tmp_3->Action = System::Delegate<void()>(&OuiFileSelectSlot::OnRenameSelected, this); tmp_3->Scale = 0.7f; return tmp_3; }());
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<OuiFileSelectSlot::Button>>> list3 = this->buttons;
    System::SharedPtr<OuiFileSelectSlot::Button> button3 = System::MakeObject<OuiFileSelectSlot::Button>();
    button3->Label = Dialog::Clean(System::String(u"FILE_ASSIST_") + (this->AssistModeEnabled ? System::String(u"ON") : System::String(u"OFF")), nullptr);
    button3->Action = System::Delegate<void()>(&OuiFileSelectSlot::OnAssistSelected, this);
    button3->Scale = 0.7f;
    item = button3;
    this->assistButton = button3;
    list3->Add(item);
    if (Settings::Instance->VariantsUnlocked)
    {
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<OuiFileSelectSlot::Button>>> list4 = this->buttons;
        System::SharedPtr<OuiFileSelectSlot::Button> button4 = System::MakeObject<OuiFileSelectSlot::Button>();
        button4->Label = Dialog::Clean(System::String(u"FILE_VARIANT_") + (this->VariantModeEnabled ? System::String(u"ON") : System::String(u"OFF")), nullptr);
        button4->Action = System::Delegate<void()>(&OuiFileSelectSlot::OnVariantSelected, this);
        button4->Scale = 0.7f;
        item = button4;
        this->variantButton = button4;
        list4->Add(item);
    }
}

void OuiFileSelectSlot::_anonymous_method_0()
{
    LevelEnter::Go(Celeste::SaveData::Instance->CurrentSession, true);
}

void OuiFileSelectSlot::OnContinueSelected()
{
    this->StartingGame = true;
    Audio::Play(u"event:/ui/main/savefile_begin");
    Celeste::SaveData::Start(this->SaveData, this->FileSlot);
    Celeste::SaveData::Instance->AssistMode = this->AssistModeEnabled;
    Celeste::SaveData::Instance->VariantMode = this->VariantModeEnabled;
    Celeste::SaveData::Instance->AssistModeChecks();
    if (Celeste::SaveData::Instance->CurrentSession != nullptr && Celeste::SaveData::Instance->CurrentSession->InArea)
    {
        Audio::SetMusic(nullptr, true, true);
        Audio::SetAmbience(nullptr, true);
        this->fileSelect->get_Overworld()->ShowInputUI = false;
        System::MakeObject<FadeWipe>(Monocle::Entity::get_Scene(), false, static_cast<System::Action<>>(&OuiFileSelectSlot::_anonymous_method_0));
        return;
    }
    if (Celeste::SaveData::Instance->Areas->idx_get(0)->Modes[0]->Completed || Celeste::SaveData::Instance->CheatMode)
    {
        if (Celeste::SaveData::Instance->CurrentSession != nullptr && Celeste::SaveData::Instance->CurrentSession->get_ShouldAdvance())
        {
            Celeste::SaveData::Instance->LastArea.ID = Celeste::SaveData::Instance->UnlockedAreas;
        }
        Celeste::SaveData::Instance->CurrentSession.reset();
        (System::AsCast<Celeste::Overworld>(Monocle::Entity::get_Scene()))->Goto<System::SharedPtr<OuiChapterSelect> >();
        return;
    }
    Audio::SetMusic(nullptr, true, true);
    Audio::SetAmbience(nullptr, true);
    this->EnterFirstArea();
}

void OuiFileSelectSlot::OnDeleteSelected()
{
    this->deleting = true;
    this->wiggler->Start();
    Audio::Play(u"event:/ui/main/message_confirm");
}

void OuiFileSelectSlot::OnNewGameSelected()
{
    Audio::SetMusic(nullptr, true, true);
    Audio::SetAmbience(nullptr, true);
    Audio::Play(u"event:/ui/main/savefile_begin");
    Celeste::SaveData::Start([&]{ auto tmp_4 = System::MakeObject<Celeste::SaveData>(); tmp_4->Name = this->Name; tmp_4->AssistMode = this->AssistModeEnabled; tmp_4->VariantMode = this->VariantModeEnabled; return tmp_4; }(), this->FileSlot);
    this->StartingGame = true;
    this->EnterFirstArea();
}

void OuiFileSelectSlot::EnterFirstArea()
{
    this->fileSelect->get_Overworld()->Maddy->Disabled = true;
    this->fileSelect->get_Overworld()->ShowInputUI = false;
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->EnterFirstAreaRoutine(), true));
}

System::SharedPtr<System::Collections::IEnumerator> OuiFileSelectSlot::EnterFirstAreaRoutine()
{
    System::SharedPtr<Overworld> overworld = this->fileSelect->get_Overworld();
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.fileSelect.Leave (null);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return overworld.Mountain.EaseCamera (0, AreaData.Areas [0].MountainIdle, null, true, false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.3f;
    
    overworld->Mountain->EaseCamera(0, AreaData::Areas->idx_get(0)->MountainZoom, System::Nullable<float>(1.f), true, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.4f;
    
    AreaData::Areas->idx_get(0)->Wipe(overworld, false, static_cast<System::Action<>>(nullptr));
    overworld->get_RendererList()->UpdateLists();
    overworld->get_RendererList()->MoveToFront(overworld->Snow);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    LevelEnter::Go(System::MakeObject<Session>(AreaKey(0, Celeste::AreaMode::Normal), nullptr, nullptr), false);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void OuiFileSelectSlot::OnRenameSelected()
{
    this->Renaming = true;
    System::SharedPtr<OuiFileNaming> ouiFileNaming = this->fileSelect->get_Overworld()->Goto<System::SharedPtr<OuiFileNaming> >();
    ouiFileNaming->FileSlot = System::MakeSharedPtr(this);
    ouiFileNaming->StartingName = this->Name;
    Audio::Play(u"event:/ui/main/savefile_rename_start");
}

void OuiFileSelectSlot::OnAssistSelected()
{
    this->Assisting = true;
    this->fileSelect->get_Overworld()->Goto<System::SharedPtr<OuiAssistMode> >()->FileSlot = System::MakeSharedPtr(this);
    Audio::Play(u"event:/ui/main/assist_button_info");
}

void OuiFileSelectSlot::OnVariantSelected()
{
    if (Settings::Instance->VariantsUnlocked || (this->SaveData != nullptr && this->SaveData->CheatMode))
    {
        this->VariantModeEnabled = !this->VariantModeEnabled;
        if (this->VariantModeEnabled)
        {
            this->AssistModeEnabled = false;
            Audio::Play(u"event:/ui/main/button_toggle_on");
        }
        else
        {
            Audio::Play(u"event:/ui/main/button_toggle_off");
        }
        this->assistButton->Label = Dialog::Clean(System::String(u"FILE_ASSIST_") + (this->AssistModeEnabled ? System::String(u"ON") : System::String(u"OFF")), nullptr);
        this->variantButton->Label = Dialog::Clean(System::String(u"FILE_VARIANT_") + (this->VariantModeEnabled ? System::String(u"ON") : System::String(u"OFF")), nullptr);
    }
}

Microsoft::Xna::Framework::Vector2 OuiFileSelectSlot::HiddenPosition(int32_t x, int32_t y)
{
    if (!this->get_selected())
    {
        return Microsoft::Xna::Framework::Vector2(960.f, Monocle::Entity::get_Y()) + Microsoft::Xna::Framework::Vector2((float)x, (float)y) * Microsoft::Xna::Framework::Vector2(1920.f, 1080.f);
    }
    return Microsoft::Xna::Framework::Vector2(1920.f, 1080.f) / 2.f + Microsoft::Xna::Framework::Vector2((float)x, (float)y) * Microsoft::Xna::Framework::Vector2(1920.f, 1080.f);
}

void OuiFileSelectSlot::Show()
{
    this->Visible = true;
    this->deleting = false;
    this->StartingGame = false;
    this->Renaming = false;
    this->Assisting = false;
    this->selectedEase = 0.f;
    this->highlightEase = 0.f;
    this->highlightEaseDelay = 0.35f;
    System::Details::LambdaCaptureHolder<Microsoft::Xna::Framework::Vector2> _lch_from = this->Position;
    Microsoft::Xna::Framework::Vector2 &from = _lch_from.GetCapture();
    auto self = System::SharedPtr<OuiFileSelectSlot>(this);
    this->StartTween(0.25f, static_cast<System::Action<System::SharedPtr<Tween>>>(static_cast<std::function<void(System::SharedPtr<Tween> f)>>([_lch_from, &from, self](System::SharedPtr<Tween> f) -> void
    {
        self->Position = Microsoft::Xna::Framework::Vector2::Lerp(from, self->get_IdlePosition(), f->get_Eased());
    })).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("from", from).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("self", self), false);
}

void OuiFileSelectSlot::Select(bool resetButtonIndex)
{
    this->Visible = true;
    this->deleting = false;
    this->StartingGame = false;
    this->Renaming = false;
    this->Assisting = false;
    this->CreateButtons();
    this->get_Card()->Play(u"shine", false, false);
    this->get_Ticket()->Play(u"shine", false, false);
    System::Details::LambdaCaptureHolder<Microsoft::Xna::Framework::Vector2> _lch_from = this->Position;
    Microsoft::Xna::Framework::Vector2 &from = _lch_from.GetCapture();
    this->wiggler->Start();
    if (resetButtonIndex)
    {
        this->buttonIndex = 0;
    }
    this->deleteIndex = 1;
    this->inputDelay = 0.1f;
    auto self = System::SharedPtr<OuiFileSelectSlot>(this);
    this->StartTween(0.25f, static_cast<System::Action<System::SharedPtr<Tween>>>(static_cast<std::function<void(System::SharedPtr<Tween> f)>>([_lch_from, &from, self](System::SharedPtr<Tween> f) -> void
    {
        self->Position = Microsoft::Xna::Framework::Vector2::Lerp(from, self->get_SelectedPosition(), self->selectedEase = f->get_Eased());
        self->newgameFade = System::Math::Max(self->newgameFade, f->get_Eased());
    })).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("from", from).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("self", self), false);
}

void OuiFileSelectSlot::Unselect()
{
    System::Details::LambdaCaptureHolder<Microsoft::Xna::Framework::Vector2> _lch_from = this->Position;
    Microsoft::Xna::Framework::Vector2 &from = _lch_from.GetCapture();
    this->buttonIndex = 0;
    auto self = System::SharedPtr<OuiFileSelectSlot>(this);
    this->StartTween(0.25f, static_cast<System::Action<System::SharedPtr<Tween>>>(static_cast<std::function<void(System::SharedPtr<Tween> f)>>([_lch_from, &from, self](System::SharedPtr<Tween> f) -> void
    {
        self->selectedEase = 1.f - f->get_Eased();
        self->newgameFade = 1.f - f->get_Eased();
        self->Position = Microsoft::Xna::Framework::Vector2::Lerp(from, self->get_IdlePosition(), f->get_Eased());
    })).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("from", from).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("self", self), false);
}

void OuiFileSelectSlot::MoveTo(float x, float y)
{
    System::Details::LambdaCaptureHolder<Microsoft::Xna::Framework::Vector2> _lch_from = this->Position;
    Microsoft::Xna::Framework::Vector2 &from = _lch_from.GetCapture();
    System::Details::LambdaCaptureHolder<Microsoft::Xna::Framework::Vector2> _lch_to(x, y);
    Microsoft::Xna::Framework::Vector2 &to = _lch_to.GetCapture();
    auto self = System::SharedPtr<OuiFileSelectSlot>(this);
    this->StartTween(0.25f, static_cast<System::Action<System::SharedPtr<Tween>>>(static_cast<std::function<void(System::SharedPtr<Tween> f)>>([_lch_from, &from, _lch_to, &to, self](System::SharedPtr<Tween> f) -> void
    {
        self->Position = Microsoft::Xna::Framework::Vector2::Lerp(from, to, f->get_Eased());
    })).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("from", from).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("to", to).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("self", self), false);
}

void OuiFileSelectSlot::Hide(int32_t x, int32_t y)
{
    System::Details::LambdaCaptureHolder<Microsoft::Xna::Framework::Vector2> _lch_from = this->Position;
    Microsoft::Xna::Framework::Vector2 &from = _lch_from.GetCapture();
    System::Details::LambdaCaptureHolder<Microsoft::Xna::Framework::Vector2> _lch_to = this->HiddenPosition(x, y);
    Microsoft::Xna::Framework::Vector2 &to = _lch_to.GetCapture();
    auto self = System::SharedPtr<OuiFileSelectSlot>(this);
    this->StartTween(0.25f, static_cast<System::Action<System::SharedPtr<Tween>>>(static_cast<std::function<void(System::SharedPtr<Tween> f)>>([_lch_from, &from, _lch_to, &to, self](System::SharedPtr<Tween> f) -> void
    {
        self->Position = Microsoft::Xna::Framework::Vector2::Lerp(from, to, f->get_Eased());
    })).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("from", from).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("to", to).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("self", self), true);
}

void OuiFileSelectSlot::StartTween(float duration, System::Action<System::SharedPtr<Monocle::Tween>> callback, bool hide /* = false*/)
{
    System::Details::LambdaCaptureHolder<bool> _lch_hide = hide;
    bool& _hide = _lch_hide.GetCapture();
    if (this->tween != nullptr && this->tween->get_Entity() == this)
    {
        this->tween->RemoveSelf();
    }
    Monocle::Entity::Add(this->tween = Tween::Create(Monocle::Tween::TweenMode::Oneshot, Ease::CubeInOut, duration, false));
    this->tween->OnUpdate = callback;
    auto self = System::SharedPtr<OuiFileSelectSlot>(this);
    // TO DO: The lambda expression captures this by the strong reference, and is assigned to the class field or property
    this->tween->OnComplete = System::Action<System::SharedPtr<Tween>>(static_cast<std::function<void(System::SharedPtr<Tween> t)>>([_lch_hide, &_hide, self](System::SharedPtr<Tween> t) -> void
    {
        if (_hide)
        {
            self->Visible = false;
        }
        self->tween.reset();
    })).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("_hide", _hide).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("self", self);
    this->tween->Start();
}

void OuiFileSelectSlot::Update()
{
    this->inputDelay -= Engine::get_DeltaTime();
    this->get_Ticket()->Update();
    this->get_Card()->Update();
    if (this->get_selected() && this->fileSelect->get_Selected() && this->fileSelect->Focused && !this->StartingGame && this->tween == nullptr && this->inputDelay <= 0.f && !this->StartingGame)
    {
        if (this->deleting)
        {
            if (Input::MenuCancel->get_Pressed())
            {
                this->deleting = false;
                this->wiggler->Start();
                Audio::Play(u"event:/ui/main/button_back");
            }
            else if (Input::MenuUp->get_Pressed() && this->deleteIndex > 0)
            {
                this->deleteIndex = 0;
                this->wiggler->Start();
                Audio::Play(u"event:/ui/main/rollover_up");
            }
            else if (Input::MenuDown->get_Pressed() && this->deleteIndex < 1)
            {
                this->deleteIndex = 1;
                this->wiggler->Start();
                Audio::Play(u"event:/ui/main/rollover_down");
            }
            else if (Input::MenuConfirm->get_Pressed())
            {
                if (this->deleteIndex == 1)
                {
                    this->deleting = false;
                    this->wiggler->Start();
                    Audio::Play(u"event:/ui/main/button_back");
                }
                else if (Celeste::SaveData::TryDelete(this->FileSlot))
                {
                    this->Exists = false;
                    this->Corrupted = false;
                    this->deleting = false;
                    this->deletingEase = 0.f;
                    this->fileSelect->UnselectHighlighted();
                    Audio::Play(u"event:/ui/main/savefile_delete");
                    if (!Settings::Instance->DisableFlashes)
                    {
                        this->screenFlash = 1.f;
                    }
                    this->CreateButtons();
                }
                else
                {
                    this->failedToDeleteEase = 0.f;
                    this->failedToDeleteTimer = 3.f;
                    Audio::Play(u"event:/ui/main/button_invalid");
                }
            }
        }
        else if (Input::MenuCancel->get_Pressed())
        {
            if (this->fileSelect->HasSlots)
            {
                this->fileSelect->UnselectHighlighted();
                Audio::Play(u"event:/ui/main/whoosh_savefile_in");
                Audio::Play(u"event:/ui/main/button_back");
            }
        }
        else if (Input::MenuUp->get_Pressed() && this->buttonIndex > 0)
        {
            this->buttonIndex--;
            this->wiggler->Start();
            Audio::Play(u"event:/ui/main/rollover_up");
        }
        else if (Input::MenuDown->get_Pressed() && this->buttonIndex < this->buttons->get_Count() - 1)
        {
            this->buttonIndex++;
            this->wiggler->Start();
            Audio::Play(u"event:/ui/main/rollover_down");
        }
        else if (Input::MenuConfirm->get_Pressed())
        {
            this->buttons->idx_get(this->buttonIndex)->Action();
        }
    }
    if (this->highlightEaseDelay <= 0.f)
    {
        this->highlightEase = Calc::Approach(this->highlightEase, (this->get_highlighted() && (this->Exists || !this->get_selected())) ? 1.f : 0.f, Engine::get_DeltaTime() * 4.f);
    }
    else
    {
        this->highlightEaseDelay -= Engine::get_DeltaTime();
    }
    Monocle::Entity::set_Depth((this->get_highlighted() ? -10 : 0));
    if (this->Renaming || this->Assisting)
    {
        this->selectedEase = Calc::Approach(this->selectedEase, 0.f, Engine::get_DeltaTime() * 4.f);
    }
    this->deletingEase = Calc::Approach(this->deletingEase, this->deleting ? 1.f : 0.f, Engine::get_DeltaTime() * 4.f);
    this->failedToDeleteEase = Calc::Approach(this->failedToDeleteEase, (this->failedToDeleteTimer > 0.f) ? 1.f : 0.f, Engine::get_DeltaTime() * 4.f);
    this->failedToDeleteTimer -= Engine::get_DeltaTime();
    this->screenFlash = Calc::Approach(this->screenFlash, 0.f, Engine::get_DeltaTime() * 4.f);
    Monocle::Entity::Update();
}

void OuiFileSelectSlot::Render()
{
    float scaleFactor = Ease::CubeInOut(this->highlightEase);
    float num = this->wiggler->get_Value() * 8.f;
    if (this->selectedEase > 0.f)
    {
        Microsoft::Xna::Framework::Vector2 value = this->Position + Microsoft::Xna::Framework::Vector2(0.f, -150.f + 350.f * this->selectedEase);
        float lineHeight = ActiveFont::get_LineHeight();
        for (int32_t i = 0; i < this->buttons->get_Count(); i++)
        {
            System::SharedPtr<OuiFileSelectSlot::Button> button = this->buttons->idx_get(i);
            Microsoft::Xna::Framework::Vector2 value2 = Microsoft::Xna::Framework::Vector2::get_UnitX() * ((this->buttonIndex == i && !this->deleting) ? num : 0.f);
            Microsoft::Xna::Framework::Color color = this->SelectionColor(this->buttonIndex == i && !this->deleting);
            ActiveFont::DrawOutline(button->Label, value + value2, Microsoft::Xna::Framework::Vector2(0.5f, 0.f), Microsoft::Xna::Framework::Vector2::get_One() * button->Scale, color, 2.f, Microsoft::Xna::Framework::Color::get_Black());
            value.Y += lineHeight * button->Scale + 15.f;
        }
    }
    Microsoft::Xna::Framework::Vector2 vector = this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX() * scaleFactor * 360.f;
    this->get_Ticket()->set_RenderPosition(vector);
    this->get_Ticket()->Render();
    if (this->highlightEase > 0.f && this->Exists && !this->Corrupted)
    {
        int32_t num2 = -280;
        int32_t num3 = 600;
        for (int32_t j = 0; j < this->Cassettes->get_Count(); j++)
        {
            MTN::FileSelect->idx_get(this->Cassettes->idx_get(j) ? System::String(u"cassette") : System::String(u"dot"))->DrawCentered(vector + Microsoft::Xna::Framework::Vector2((float)num2 + ((float)j + 0.5f) * 75.f, -75.f));
            System::ArrayPtr<bool> array = this->HeartGems->idx_get(j);
            int32_t num4 = 0;
            for (int32_t k = 0; k < array->get_Length(); k++)
            {
                if (array[k])
                {
                    num4++;
                }
            }
            Microsoft::Xna::Framework::Vector2 vector2 = vector + Microsoft::Xna::Framework::Vector2((float)num2 + ((float)j + 0.5f) * 75.f, -12.f);
            if (num4 == 0)
            {
                MTN::FileSelect->idx_get(u"dot")->DrawCentered(vector2);
            }
            else
            {
                vector2.Y -= (float)(num4 - 1) * 0.5f * 14.f;
                int32_t l = 0;
                int32_t num5 = 0;
                while (l < array->get_Length())
                {
                    if (array[l])
                    {
                        MTN::FileSelect->idx_get(System::String(u"heartgem") + l)->DrawCentered(vector2 + Microsoft::Xna::Framework::Vector2(0.f, (float)(num5 * 14)));
                        num5++;
                    }
                    l++;
                }
            }
        }
        this->Deaths->Position = vector + Microsoft::Xna::Framework::Vector2((float)num2, 68.f) - this->Position;
        this->Deaths->Render();
        ActiveFont::Draw(this->Time, vector + Microsoft::Xna::Framework::Vector2((float)(num2 + num3), 68.f), Microsoft::Xna::Framework::Vector2(1.f, 0.5f), Microsoft::Xna::Framework::Vector2::get_One() * this->timeScale, Microsoft::Xna::Framework::Color::get_Black() * 0.6f);
    }
    else if (this->Corrupted)
    {
        ActiveFont::Draw(Dialog::Clean(u"file_corrupted", nullptr), vector, Microsoft::Xna::Framework::Vector2(0.5f, 0.5f), Microsoft::Xna::Framework::Vector2::get_One(), Microsoft::Xna::Framework::Color::get_Black() * 0.8f);
    }
    else if (!this->Exists)
    {
        ActiveFont::Draw(Dialog::Clean(u"file_newgame", nullptr), vector, Microsoft::Xna::Framework::Vector2(0.5f, 0.5f), Microsoft::Xna::Framework::Vector2::get_One(), Microsoft::Xna::Framework::Color::get_Black() * 0.8f);
    }
    Microsoft::Xna::Framework::Vector2 vector3 = this->Position - Microsoft::Xna::Framework::Vector2::get_UnitX() * scaleFactor * 360.f;
    int32_t num6 = 64;
    int32_t num7 = 16;
    float num8 = this->get_Card()->get_Width() - (float)(num6 * 2) - 200.f - (float)num7;
    float x = -this->get_Card()->get_Width() / 2.f + (float)num6 + 200.f + (float)num7 + num8 / 2.f;
    float scale = this->Exists ? 1.f : this->newgameFade;
    if (!this->Corrupted)
    {
        if (this->newgameFade > 0.f || this->Exists)
        {
            if (this->AssistModeEnabled)
            {
                MTN::FileSelect->idx_get(u"assist")->DrawCentered(vector3, Microsoft::Xna::Framework::Color::get_White() * scale);
            }
            else if (this->VariantModeEnabled)
            {
                MTN::FileSelect->idx_get(u"variants")->DrawCentered(vector3, Microsoft::Xna::Framework::Color::get_White() * scale);
            }
        }
        if (this->Exists && this->SaveData->CheatMode)
        {
            MTN::FileSelect->idx_get(u"cheatmode")->DrawCentered(vector3, Microsoft::Xna::Framework::Color::get_White() * scale);
        }
    }
    this->get_Card()->set_RenderPosition(vector3);
    this->get_Card()->Render();
    if (!this->Corrupted)
    {
        if (this->Exists)
        {
            if (this->SaveData->TotalStrawberries >= 175)
            {
                MTN::FileSelect->idx_get(u"strawberry")->DrawCentered(vector3, Microsoft::Xna::Framework::Color::get_White() * scale);
            }
            if (this->SaveData->Areas->get_Count() > 7 && this->SaveData->Areas->idx_get(7)->Modes[0]->Completed)
            {
                MTN::FileSelect->idx_get(u"flag")->DrawCentered(vector3, Microsoft::Xna::Framework::Color::get_White() * scale);
            }
            if (this->SaveData->get_TotalCassettes() >= 8)
            {
                MTN::FileSelect->idx_get(u"cassettes")->DrawCentered(vector3, Microsoft::Xna::Framework::Color::get_White() * scale);
            }
            if (this->SaveData->get_TotalHeartGems() >= 16)
            {
                MTN::FileSelect->idx_get(u"heart")->DrawCentered(vector3, Microsoft::Xna::Framework::Color::get_White() * scale);
            }
            if (this->SaveData->TotalGoldenStrawberries >= 25)
            {
                MTN::FileSelect->idx_get(u"goldberry")->DrawCentered(vector3, Microsoft::Xna::Framework::Color::get_White() * scale);
            }
            if (this->SaveData->get_TotalHeartGems() >= 24)
            {
                MTN::FileSelect->idx_get(u"goldheart")->DrawCentered(vector3, Microsoft::Xna::Framework::Color::get_White() * scale);
            }
            if (this->SaveData->Areas->get_Count() > 10 && this->SaveData->Areas->idx_get(10)->Modes[0]->Completed)
            {
                MTN::FileSelect->idx_get(u"farewell")->DrawCentered(vector3, Microsoft::Xna::Framework::Color::get_White() * scale);
            }
        }
        if (this->Exists || this->Renaming || this->newgameFade > 0.f)
        {
            this->Portrait->set_RenderPosition(vector3 + Microsoft::Xna::Framework::Vector2(-this->get_Card()->get_Width() / 2.f + (float)num6 + 100.f, 0.f));
            this->Portrait->Color = Microsoft::Xna::Framework::Color::get_White() * scale;
            this->Portrait->Render();
            MTN::FileSelect->idx_get((!this->get_Golden()) ? System::String(u"portraitOverlay") : System::String(u"portraitOverlayGold"))->DrawCentered(this->Portrait->get_RenderPosition(), Microsoft::Xna::Framework::Color::get_White() * scale);
            System::String name = this->Name;
            Microsoft::Xna::Framework::Vector2 vector4 = vector3 + Microsoft::Xna::Framework::Vector2(x, (float)(-32 + (this->Exists ? 0 : 64)));
            float num9 = System::Math::Min(1.f, 440.f / ActiveFont::Measure(name).X);
            ActiveFont::Draw(name, vector4, Microsoft::Xna::Framework::Vector2(0.5f, 1.f), Microsoft::Xna::Framework::Vector2::get_One() * num9, Microsoft::Xna::Framework::Color::get_Black() * 0.8f * scale);
            if (this->Renaming && Monocle::Entity::get_Scene()->BetweenInterval(0.3f))
            {
                ActiveFont::Draw(u"|", Microsoft::Xna::Framework::Vector2(vector4.X + ActiveFont::Measure(name).X * num9 * 0.5f, vector4.Y), Microsoft::Xna::Framework::Vector2(0.f, 1.f), Microsoft::Xna::Framework::Vector2::get_One() * num9, Microsoft::Xna::Framework::Color::get_Black() * 0.8f * scale);
            }
        }
        if (this->Exists)
        {
            if (this->FurthestArea < AreaData::Areas->get_Count())
            {
                ActiveFont::Draw(Dialog::Clean(AreaData::Areas->idx_get(this->FurthestArea)->Name, nullptr), vector3 + Microsoft::Xna::Framework::Vector2(x, -10.f), Microsoft::Xna::Framework::Vector2(0.5f, 0.5f), Microsoft::Xna::Framework::Vector2::get_One() * 0.8f, Microsoft::Xna::Framework::Color::get_Black() * 0.6f);
            }
            this->Strawberries->Position = vector3 + Microsoft::Xna::Framework::Vector2(x, 55.f) - this->Position;
            this->Strawberries->Render();
        }
    }
    else
    {
        ActiveFont::Draw(Dialog::Clean(u"file_failedtoload", nullptr), vector3, Microsoft::Xna::Framework::Vector2(0.5f, 0.5f), Microsoft::Xna::Framework::Vector2::get_One(), Microsoft::Xna::Framework::Color::get_Black() * 0.8f);
    }
    if (this->deletingEase > 0.f)
    {
        float num10 = Ease::CubeOut(this->deletingEase);
        Microsoft::Xna::Framework::Vector2 value3(960.f, 540.f);
        float lineHeight2 = ActiveFont::get_LineHeight();
        Draw::Rect(-10.f, -10.f, 1940.f, 1100.f, Microsoft::Xna::Framework::Color::get_Black() * num10 * 0.9f);
        ActiveFont::Draw(Dialog::Clean(u"file_delete_really", nullptr), value3 + Microsoft::Xna::Framework::Vector2(0.f, -16.f - 64.f * (1.f - num10)), Microsoft::Xna::Framework::Vector2(0.5f, 1.f), Microsoft::Xna::Framework::Vector2::get_One(), Microsoft::Xna::Framework::Color::get_White() * num10);
        ActiveFont::DrawOutline(Dialog::Clean(u"file_delete_yes", nullptr), value3 + Microsoft::Xna::Framework::Vector2(((this->deleting && this->deleteIndex == 0) ? num : 0.f) * 1.2f * num10, 16.f + 64.f * (1.f - num10)), Microsoft::Xna::Framework::Vector2(0.5f, 0.f), Microsoft::Xna::Framework::Vector2::get_One() * 0.8f, this->deleting ? this->SelectionColor(this->deleteIndex == 0) : Microsoft::Xna::Framework::Color::get_Gray(), 2.f, Microsoft::Xna::Framework::Color::get_Black() * num10);
        ActiveFont::DrawOutline(Dialog::Clean(u"file_delete_no", nullptr), value3 + Microsoft::Xna::Framework::Vector2(((this->deleting && this->deleteIndex == 1) ? num : 0.f) * 1.2f * num10, 16.f + lineHeight2 + 64.f * (1.f - num10)), Microsoft::Xna::Framework::Vector2(0.5f, 0.f), Microsoft::Xna::Framework::Vector2::get_One() * 0.8f, this->deleting ? this->SelectionColor(this->deleteIndex == 1) : Microsoft::Xna::Framework::Color::get_Gray(), 2.f, Microsoft::Xna::Framework::Color::get_Black() * num10);
        if (this->failedToDeleteEase > 0.f)
        {
            Microsoft::Xna::Framework::Vector2 vector5(960.f, 980.f - 100.f * this->deletingEase);
            Microsoft::Xna::Framework::Vector2 scale2 = Microsoft::Xna::Framework::Vector2::get_One() * 0.8f;
            if (this->failedToDeleteEase < 1.f && this->failedToDeleteTimer > 0.f)
            {
                vector5 += Microsoft::Xna::Framework::Vector2((float)(-5 + Calc::Random->Next(10)), (float)(-5 + Calc::Random->Next(10)));
                scale2 = Microsoft::Xna::Framework::Vector2::get_One() * (0.8f + 0.2f * (1.f - this->failedToDeleteEase));
            }
            ActiveFont::DrawOutline(Dialog::Clean(u"file_delete_failed", nullptr), vector5, Microsoft::Xna::Framework::Vector2(0.5f, 0.f), scale2, Microsoft::Xna::Framework::Color::get_PaleVioletRed() * this->deletingEase, 2.f, Microsoft::Xna::Framework::Color::get_Black() * this->deletingEase);
        }
    }
    if (this->screenFlash > 0.f)
    {
        Draw::Rect(-10.f, -10.f, 1940.f, 1100.f, Microsoft::Xna::Framework::Color::get_White() * Ease::CubeOut(this->screenFlash));
    }
}

Microsoft::Xna::Framework::Color OuiFileSelectSlot::SelectionColor(bool selected)
{
    if (!selected)
    {
        return Microsoft::Xna::Framework::Color::get_White();
    }
    if (!Settings::Instance->DisableFlashes && !Monocle::Entity::get_Scene()->BetweenInterval(0.1f))
    {
        return TextMenu::HighlightColorB;
    }
    return TextMenu::HighlightColorA;
}

OuiFileSelectSlot::~OuiFileSelectSlot()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void OuiFileSelectSlot::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::OuiFileSelectSlot::SaveData", this->SaveData);
    result.Add("Celeste::OuiFileSelectSlot::Portrait", this->Portrait);
    result.Add("Celeste::OuiFileSelectSlot::Strawberries", this->Strawberries);
    result.Add("Celeste::OuiFileSelectSlot::Deaths", this->Deaths);
    result.Add("Celeste::OuiFileSelectSlot::Cassettes", this->Cassettes);
    result.Add("Celeste::OuiFileSelectSlot::HeartGems", this->HeartGems);
    result.Add("Celeste::OuiFileSelectSlot::fileSelect", this->fileSelect);
    result.Add("Celeste::OuiFileSelectSlot::tween", this->tween);
    result.Add("Celeste::OuiFileSelectSlot::wiggler", this->wiggler);
    result.Add("Celeste::OuiFileSelectSlot::assistButton", this->assistButton);
    result.Add("Celeste::OuiFileSelectSlot::variantButton", this->variantButton);
    result.Add("Celeste::OuiFileSelectSlot::normalCard", this->normalCard);
    result.Add("Celeste::OuiFileSelectSlot::goldCard", this->goldCard);
    result.Add("Celeste::OuiFileSelectSlot::normalTicket", this->normalTicket);
    result.Add("Celeste::OuiFileSelectSlot::goldTicket", this->goldTicket);
    result.Add("Celeste::OuiFileSelectSlot::buttons", this->buttons);
}
#endif

} // namespace Celeste
