#include "OuiChapterSelect.h"

#include <system/collections/ienumerator_ng.h>
#include <functional>

#include "UserIO.h"
#include "SaveData.h"
#include "OuiMainMenu.h"
#include "OuiJournal.h"
#include "OuiChapterSelectIcon.h"
#include "OuiChapterPanel.h"
#include "MountainRenderer.h"
#include "MountainModel.h"
#include "MountainCamera.h"
#include "Monocle/VirtualButton.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "Maddy3D.h"
#include "Input.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "Celeste.h"
#include "Audio.h"
#include "AreaStats.h"
#include "AreaModeStats.h"
#include "AreaMode.h"
#include "AreaKey.h"
#include "AreaData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1080978863u, ::Celeste::OuiChapterSelect, ThisTypeBaseTypesInfo);

const int32_t OuiChapterSelect::scarfSegmentSize = 2;

int32_t OuiChapterSelect::get_area()
{
    return SaveData::Instance->LastArea.ID;
}

void OuiChapterSelect::set_area(int32_t value)
{
    SaveData::Instance->LastArea.ID = value;
}

bool OuiChapterSelect::IsStart(System::SharedPtr<Celeste::Overworld> overworld, Celeste::Overworld::StartMode start)
{
    if (start == Celeste::Overworld::StartMode::AreaComplete || start == Celeste::Overworld::StartMode::AreaQuit)
    {
        this->indexToSnap = this->get_area();
    }
    return false;
}

void OuiChapterSelect::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    int32_t count = AreaData::Areas->get_Count();
    for (int32_t i = 0; i < count; i++)
    {
        System::SharedPtr<MTexture> mtexture = GFX::Gui->idx_get(AreaData::Areas->idx_get(i)->Icon);
        System::SharedPtr<MTexture> back = GFX::Gui->Has(AreaData::Areas->idx_get(i)->Icon + u"_back") ? GFX::Gui->idx_get(AreaData::Areas->idx_get(i)->Icon + u"_back") : mtexture;
        this->icons->Add(System::MakeObject<OuiChapterSelectIcon>(i, mtexture, back));
        Celeste::Oui::get_Scene()->Add(this->icons->idx_get(i));
    }
    this->scarfSegments = System::MakeArray<System::SharedPtr<Monocle::MTexture>>(this->scarf->get_Height() / 2);
    for (int32_t j = 0; j < this->scarfSegments->get_Length(); j++)
    {
        this->scarfSegments[j] = this->scarf->GetSubtexture(0, j * 2, this->scarf->get_Width(), 2, nullptr);
    }
    if (this->indexToSnap >= 0)
    {
        this->set_area(this->indexToSnap);
        this->icons->idx_get(this->indexToSnap)->SnapToSelected();
    }
    Celeste::Oui::set_Depth(-20);
}

System::SharedPtr<System::Collections::IEnumerator> OuiChapterSelect::Enter(System::SharedPtr<Oui> from)
{
    this->Visible = true;
    this->EaseCamera();
    this->display = true;
    this->journalEnabled = (Celeste::Celeste::PlayMode == Celeste::Celeste::PlayModes::Debug || SaveData::Instance->CheatMode);
    int32_t num = 0;
    while (num <= SaveData::Instance->UnlockedAreas && !this->journalEnabled)
    {
        if (SaveData::Instance->Areas->idx_get(num)->Modes[0]->TimePlayed > INT64_C(0) && !AreaData::Get(num)->Interlude)
        {
            this->journalEnabled = true;
        }
        num++;
    }
    System::SharedPtr<OuiChapterSelectIcon> unselected;
    if (System::ObjectExt::Is<OuiChapterPanel>(from))
    {
        (unselected = this->icons->idx_get(this->get_area()))->Unselect();
    }
    
    {
        auto ouiChapterSelectIcon_enumerator = (this->icons)->GetEnumerator();
        while (ouiChapterSelectIcon_enumerator->MoveNext())
        {
            auto&& ouiChapterSelectIcon = ouiChapterSelectIcon_enumerator->get_Current();
            
            if (ouiChapterSelectIcon->Area <= SaveData::Instance->UnlockedAreas && ouiChapterSelectIcon != unselected)
            {
                ouiChapterSelectIcon->Position = ouiChapterSelectIcon->get_HiddenPosition();
                ouiChapterSelectIcon->Show();
                ouiChapterSelectIcon->AssistModeUnlockable = false;
            }
            else if (SaveData::Instance->AssistMode && ouiChapterSelectIcon->Area == SaveData::Instance->UnlockedAreas + 1 && ouiChapterSelectIcon->Area <= SaveData::Instance->get_MaxAssistArea())
            {
                ouiChapterSelectIcon->Position = ouiChapterSelectIcon->get_HiddenPosition();
                ouiChapterSelectIcon->Show();
                ouiChapterSelectIcon->AssistModeUnlockable = true;
            }
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return 0.01f;
            
        }
    }
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<OuiChapterSelectIcon>>::Enumerator> enumerator = System::Default<System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<OuiChapterSelectIcon>>::Enumerator>>();
    if (!this->autoAdvancing && SaveData::Instance->UnlockedAreas == 10 && !SaveData::Instance->RevealedChapter9)
    {
        int32_t ch = this->get_area();
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.SetupCh9Unlock ();
        
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.PerformCh9Unlock (ch != 10);
        
    }
    if (System::ObjectExt::Is<OuiChapterPanel>(from))
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.25f;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> OuiChapterSelect::Leave(System::SharedPtr<Oui> next)
{
    this->display = false;
    if (System::ObjectExt::Is<OuiMainMenu>(next))
    {
        while (this->get_area() > SaveData::Instance->UnlockedAreas)
        {
            int32_t area = this->get_area();
            this->set_area(area - 1);
        }
        UserIO::SaveHandler(true, false);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.EaseOut (next);
        
        while (UserIO::get_Saving())
        {
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
    }
    else
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.EaseOut (next);
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> OuiChapterSelect::EaseOut(System::SharedPtr<Oui> next)
{
    System::SharedPtr<OuiChapterSelectIcon> selected;
    if (System::ObjectExt::Is<OuiChapterPanel>(next))
    {
        (selected = this->icons->idx_get(this->get_area()))->Select();
    }
    
    {
        auto ouiChapterSelectIcon_enumerator = (this->icons)->GetEnumerator();
        while (ouiChapterSelectIcon_enumerator->MoveNext())
        {
            auto&& ouiChapterSelectIcon = ouiChapterSelectIcon_enumerator->get_Current();
            
            if (selected != ouiChapterSelectIcon)
            {
                ouiChapterSelectIcon->Hide();
            }
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return 0.01f;
            
        }
    }
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<OuiChapterSelectIcon>>::Enumerator> enumerator = System::Default<System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<OuiChapterSelectIcon>>::Enumerator>>();
    this->Visible = false;
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void OuiChapterSelect::AdvanceToNext()
{
    this->autoAdvancing = true;
    Celeste::Oui::get_Overworld()->ShowInputUI = false;
    this->Focused = false;
    this->disableInput = true;
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->AutoAdvanceRoutine(), true));
}

System::SharedPtr<System::Collections::IEnumerator> OuiChapterSelect::AutoAdvanceRoutine()
{
    if (this->get_area() < SaveData::Instance->get_MaxArea())
    {
        int32_t nextArea = this->get_area() + 1;
        if (nextArea == 9 || nextArea == 10)
        {
            this->icons->idx_get(nextArea)->HideIcon = true;
        }
        while (!Celeste::Oui::get_Selected())
        {
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 1f;
        
        if (nextArea == 10)
        {
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return this.PerformCh9Unlock (true);
            
        }
        else if (nextArea == 9)
        {
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return this.PerformCh8Unlock ();
            
        }
        else
        {
            Audio::Play(u"event:/ui/postgame/unlock_newchapter");
            Audio::Play(u"event:/ui/world_map/icon/roll_right");
            this->set_area(nextArea);
            this->EaseCamera();
            Celeste::Oui::get_Overworld()->Maddy->Hide(true);
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.25f;
        
    }
    this->autoAdvancing = false;
    this->disableInput = false;
    this->Focused = true;
    Celeste::Oui::get_Overworld()->ShowInputUI = true;
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void OuiChapterSelect::_anonymous_method_0()
{
    this->Focused = true;
    Celeste::Oui::get_Overworld()->ShowInputUI = true;
    this->EaseCamera();
    if (this->get_area() == 10)
    {
        SaveData::Instance->RevealedChapter9 = true;
    }
    if (this->get_area() < SaveData::Instance->get_MaxAssistArea())
    {
        System::SharedPtr<OuiChapterSelectIcon> ouiChapterSelectIcon = this->icons->idx_get(this->get_area() + 1);
        ouiChapterSelectIcon->AssistModeUnlockable = true;
        ouiChapterSelectIcon->Position = ouiChapterSelectIcon->get_HiddenPosition();
        ouiChapterSelectIcon->Show();
    }
}

void OuiChapterSelect::Update()
{
    if (this->Focused && !this->disableInput)
    {
        this->inputDelay -= Engine::get_DeltaTime();
        if (this->get_area() >= 0 && this->get_area() < AreaData::Areas->get_Count())
        {
            Input::SetLightbarColor(AreaData::Get(this->get_area())->TitleBaseColor);
        }
        if (Input::MenuCancel->get_Pressed())
        {
            Audio::Play(u"event:/ui/main/button_back");
            Celeste::Oui::get_Overworld()->Goto<System::SharedPtr<OuiMainMenu> >();
            Celeste::Oui::get_Overworld()->Maddy->Hide(true);
        }
        else if (Input::MenuJournal->get_Pressed() && this->journalEnabled)
        {
            Audio::Play(u"event:/ui/world_map/journal/select");
            Celeste::Oui::get_Overworld()->Goto<System::SharedPtr<OuiJournal> >();
        }
        else if (this->inputDelay <= 0.f)
        {
            if (this->get_area() > 0 && Input::MenuLeft->get_Pressed())
            {
                Audio::Play(u"event:/ui/world_map/icon/roll_left");
                this->inputDelay = 0.15f;
                int32_t area = this->get_area();
                this->set_area(area - 1);
                this->icons->idx_get(this->get_area())->Hovered(-1);
                this->EaseCamera();
                Celeste::Oui::get_Overworld()->Maddy->Hide(true);
            }
            else if (Input::MenuRight->get_Pressed())
            {
                bool flag = SaveData::Instance->AssistMode && this->get_area() == SaveData::Instance->UnlockedAreas && this->get_area() < SaveData::Instance->get_MaxAssistArea();
                if (this->get_area() < SaveData::Instance->UnlockedAreas || flag)
                {
                    Audio::Play(u"event:/ui/world_map/icon/roll_right");
                    this->inputDelay = 0.15f;
                    int32_t area = this->get_area();
                    this->set_area(area + 1);
                    this->icons->idx_get(this->get_area())->Hovered(1);
                    if (this->get_area() <= SaveData::Instance->UnlockedAreas)
                    {
                        this->EaseCamera();
                    }
                    Celeste::Oui::get_Overworld()->Maddy->Hide(true);
                }
            }
            else if (Input::MenuConfirm->get_Pressed())
            {
                if (this->icons->idx_get(this->get_area())->AssistModeUnlockable)
                {
                    Audio::Play(u"event:/ui/world_map/icon/assist_skip");
                    this->Focused = false;
                    Celeste::Oui::get_Overworld()->ShowInputUI = false;
                    this->icons->idx_get(this->get_area())->AssistModeUnlock(static_cast<System::Action<>>(std::bind(&OuiChapterSelect::_anonymous_method_0, this)));
                }
                else
                {
                    Audio::Play(u"event:/ui/world_map/icon/select");
                    SaveData::Instance->LastArea.Mode = Celeste::AreaMode::Normal;
                    Celeste::Oui::get_Overworld()->Goto<System::SharedPtr<OuiChapterPanel> >();
                }
            }
        }
    }
    this->ease = Calc::Approach(this->ease, this->display ? 1.f : 0.f, Engine::get_DeltaTime() * 3.f);
    this->journalEase = Calc::Approach(this->journalEase, (this->display && !this->disableInput && this->Focused && this->journalEnabled) ? 1.f : 0.f, Engine::get_DeltaTime() * 4.f);
    Monocle::Entity::Update();
}

void OuiChapterSelect::Render()
{
    Microsoft::Xna::Framework::Vector2 value(960.f, (float)(-(float)this->scarf->get_Height()) * Ease::CubeInOut(1.f - this->ease));
    for (int32_t i = 0; i < this->scarfSegments->get_Length(); i++)
    {
        float num = Ease::CubeIn((float)i / (float)this->scarfSegments->get_Length());
        float x = num * (float)System::Math::Sin((double)(Celeste::Oui::get_Scene()->RawTimeActive * 4.f + (float)i * 0.05f)) * 4.f - num * 16.f;
        this->scarfSegments[i]->DrawJustified(value + Microsoft::Xna::Framework::Vector2(x, (float)(i * 2)), Microsoft::Xna::Framework::Vector2(0.5f, 0.f));
    }
    if (this->journalEase > 0.f)
    {
        Microsoft::Xna::Framework::Vector2 position(128.f * Ease::CubeOut(this->journalEase), 952.f);
        GFX::Gui->idx_get(u"menu/journal")->DrawCentered(position, Microsoft::Xna::Framework::Color::get_White() * Ease::CubeOut(this->journalEase));
        Input::GuiButton(Input::MenuJournal, Celeste::Input::PrefixMode::Latest, u"controls/keyboard/oemquestion")->Draw(position, Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Color::get_White() * Ease::CubeOut(this->journalEase));
    }
}

void OuiChapterSelect::EaseCamera()
{
    System::SharedPtr<AreaData> areaData = AreaData::Areas->idx_get(this->get_area());
    Celeste::Oui::get_Overworld()->Mountain->EaseCamera(this->get_area(), areaData->MountainIdle, nullptr, true, this->get_area() == 10);
    Celeste::Oui::get_Overworld()->Mountain->Model->EaseState(areaData->MountainState);
}

System::SharedPtr<System::Collections::IEnumerator> OuiChapterSelect::PerformCh8Unlock()
{
    Audio::Play(u"event:/ui/postgame/unlock_newchapter");
    Audio::Play(u"event:/ui/world_map/icon/roll_right");
    this->set_area(9);
    this->EaseCamera();
    Celeste::Oui::get_Overworld()->Maddy->Hide(true);
    bool ready = false;
    this->icons->idx_get(9)->HighlightUnlock(static_cast<System::Action<>>(static_cast<std::function<void()>>([&ready]() -> void
    {
        ready = true;
    })));
    while (!ready)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> OuiChapterSelect::SetupCh9Unlock()
{
    this->icons->idx_get(10)->HideIcon = true;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    while (this->get_area() < 9)
    {
        int32_t area = this->get_area();
        this->set_area(area + 1);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.1f;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> OuiChapterSelect::PerformCh9Unlock(bool easeCamera /* = true*/)
{
    Audio::Play(u"event:/ui/postgame/unlock_newchapter");
    Audio::Play(u"event:/ui/world_map/icon/roll_right");
    this->set_area(10);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    bool ready = false;
    this->icons->idx_get(10)->HighlightUnlock(static_cast<System::Action<>>(static_cast<std::function<void()>>([&ready]() -> void
    {
        ready = true;
    })));
    while (!ready)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    if (easeCamera)
    {
        this->EaseCamera();
    }
    Celeste::Oui::get_Overworld()->Maddy->Hide(true);
    SaveData::Instance->RevealedChapter9 = true;
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

OuiChapterSelect::OuiChapterSelect()
    : icons(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<OuiChapterSelectIcon>>>())
    , indexToSnap(-1), scarf(GFX::Gui->idx_get(u"areas/hover")), ease(0), journalEase(0), journalEnabled(false)
    , disableInput(false), display(false), inputDelay(0), autoAdvancing(false)
{
}

OuiChapterSelect::~OuiChapterSelect()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void OuiChapterSelect::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Oui::GetSharedMembers(result);
    
    result.Add("Celeste::OuiChapterSelect::icons", this->icons);
    result.Add("Celeste::OuiChapterSelect::scarf", this->scarf);
    result.Add("Celeste::OuiChapterSelect::scarfSegments", this->scarfSegments);
}
#endif

} // namespace Celeste
