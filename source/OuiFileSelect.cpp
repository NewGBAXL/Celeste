#include "OuiFileSelect.h"

#include "UserIO.h"
#include "Settings.h"
#include "SaveData.h"
#include "RunThread.h"
#include "Overworld.h"
#include "OuiMainMenu.h"
#include "OuiFileSelectSlot.h"
#include "OuiFileNaming.h"
#include "OuiChapterSelect.h"
#include "OuiAssistMode.h"
#include "Monocle/VirtualButton.h"
#include "Monocle/Scene.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Alarm.h"
#include "Language.h"
#include "Input.h"
#include "FMOD/Studio/EventInstance.h"
#include "FileErrorOverlay.h"
#include "Dialog.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1859731378u, ::Celeste::OuiFileSelect, ThisTypeBaseTypesInfo);

bool OuiFileSelect::Loaded = false;

OuiFileSelect::OuiFileSelect() : SlotIndex(0), SlotSelected(false), HasSlots(false), loadedSuccess(false)
{
    this->Slots = System::MakeArray<System::SharedPtr<Celeste::OuiFileSelectSlot>>(3);
    
    OuiFileSelect::Loaded = false;
}

void OuiFileSelect::_anonymous_method_0()
{
    Audio::Play(u"event:/ui/main/savefile_rollover_first");
}

System::SharedPtr<System::Collections::IEnumerator> OuiFileSelect::Enter(System::SharedPtr<Oui> from)
{
    this->SlotSelected = false;
    if (!OuiFileSelect::Loaded)
    {
        for (int32_t j = 0; j < this->Slots->get_Length(); j++)
        {
            if (this->Slots[j] != nullptr)
            {
                Celeste::Oui::get_Scene()->Remove(this->Slots[j]);
            }
        }
        RunThread::Start(static_cast<System::Action<>>(System::Delegate<void()>(&OuiFileSelect::LoadThread, this)), u"FILE_LOADING", false);
        float elapsed = 0.f;
        while (!OuiFileSelect::Loaded || elapsed < 0.5f)
        {
            elapsed += Engine::get_DeltaTime();
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
        for (int32_t k = 0; k < this->Slots->get_Length(); k++)
        {
            if (this->Slots[k] != nullptr)
            {
                Celeste::Oui::get_Scene()->Add(this->Slots[k]);
            }
        }
        if (!this->loadedSuccess)
        {
            System::SharedPtr<FileErrorOverlay> error = System::MakeObject<FileErrorOverlay>(Celeste::FileErrorOverlay::Error::Load);
            while (error->get_Open())
            {
                // CSPORTCPP: Unsupported statement type YieldReturnStatement
                //yield return null;
                
            }
            if (!error->get_Ignore())
            {
                Celeste::Oui::get_Overworld()->Goto<System::SharedPtr<OuiMainMenu> >();
                // CSPORTCPP: Unsupported statement type YieldBreakStatement
                //yield break;
                
            }
            error.reset();
        }
    }
    else if (!(System::ObjectExt::Is<OuiFileNaming>(from)) && !(System::ObjectExt::Is<OuiAssistMode>(from)))
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.2f;
        
    }
    this->HasSlots = false;
    for (int32_t l = 0; l < this->Slots->get_Length(); l++)
    {
        if (this->Slots[l]->Exists)
        {
            this->HasSlots = true;
        }
    }
    Audio::Play(u"event:/ui/main/whoosh_savefile_in");
    if (System::ObjectExt::Is<OuiFileNaming>(from) || System::ObjectExt::Is<OuiAssistMode>(from))
    {
        if (!this->SlotSelected)
        {
            this->SelectSlot(false);
        }
    }
    else if (!this->HasSlots)
    {
        this->SlotIndex = 0;
        this->Slots[this->SlotIndex]->Position = Microsoft::Xna::Framework::Vector2(this->Slots[this->SlotIndex]->HiddenPosition(1, 0).X, this->Slots[this->SlotIndex]->get_SelectedPosition().Y);
        this->SelectSlot(true);
    }
    else if (!this->SlotSelected)
    {
        Alarm::Set(System::MakeSharedPtr(this), 0.4f, static_cast<System::Action<>>(&OuiFileSelect::_anonymous_method_0), Monocle::Alarm::AlarmMode::Oneshot);
        int32_t num;
        for (int32_t i = 0; i < this->Slots->get_Length(); i = num + 1)
        {
            this->Slots[i]->Position = Microsoft::Xna::Framework::Vector2(this->Slots[i]->HiddenPosition(1, 0).X, this->Slots[i]->get_IdlePosition().Y);
            this->Slots[i]->Show();
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return 0.02f;
            
            num = i;
        }
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void OuiFileSelect::LoadThread()
{
    if (UserIO::Open(Celeste::UserIO::Mode::Read))
    {
        for (int32_t i = 0; i < this->Slots->get_Length(); i++)
        {
            System::SharedPtr<OuiFileSelectSlot> ouiFileSelectSlot;
            if (!UserIO::Exists(SaveData::GetFilename(i)))
            {
                ouiFileSelectSlot = System::MakeObject<OuiFileSelectSlot>(i, System::MakeSharedPtr(this), false);
            }
            else
            {
                System::SharedPtr<SaveData> saveData = UserIO::Load<System::SharedPtr<SaveData> >(SaveData::GetFilename(i), false);
                if (saveData != nullptr)
                {
                    saveData->AfterInitialize();
                    ouiFileSelectSlot = System::MakeObject<OuiFileSelectSlot>(i, System::MakeSharedPtr(this), saveData);
                }
                else
                {
                    ouiFileSelectSlot = System::MakeObject<OuiFileSelectSlot>(i, System::MakeSharedPtr(this), true);
                }
            }
            this->Slots[i] = ouiFileSelectSlot;
        }
        UserIO::Close();
        this->loadedSuccess = true;
    }
    OuiFileSelect::Loaded = true;
}

System::SharedPtr<System::Collections::IEnumerator> OuiFileSelect::Leave(System::SharedPtr<Oui> next)
{
    Audio::Play(u"event:/ui/main/whoosh_savefile_out");
    int32_t slideTo = 1;
    if (next == nullptr || System::ObjectExt::Is<OuiChapterSelect>(next) || System::ObjectExt::Is<OuiFileNaming>(next) || System::ObjectExt::Is<OuiAssistMode>(next))
    {
        slideTo = -1;
    }
    int32_t num;
    for (int32_t i = 0; i < this->Slots->get_Length(); i = num + 1)
    {
        if (System::ObjectExt::Is<OuiFileNaming>(next) && this->SlotIndex == i)
        {
            this->Slots[i]->MoveTo(this->Slots[i]->get_IdlePosition().X, this->Slots[0]->get_IdlePosition().Y);
        }
        else if (System::ObjectExt::Is<OuiAssistMode>(next) && this->SlotIndex == i)
        {
            this->Slots[i]->MoveTo(this->Slots[i]->get_IdlePosition().X, -400.f);
        }
        else
        {
            this->Slots[i]->Hide(slideTo, 0);
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.02f;
        
        num = i;
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void OuiFileSelect::UnselectHighlighted()
{
    this->SlotSelected = false;
    this->Slots[this->SlotIndex]->Unselect();
    for (int32_t i = 0; i < this->Slots->get_Length(); i++)
    {
        if (this->SlotIndex != i)
        {
            this->Slots[i]->Show();
        }
    }
}

void OuiFileSelect::SelectSlot(bool reset)
{
    if (!this->Slots[this->SlotIndex]->Exists && reset)
    {
        if (Settings::Instance != nullptr && !System::String::IsNullOrWhiteSpace(Settings::Instance->DefaultFileName))
        {
            this->Slots[this->SlotIndex]->Name = Settings::Instance->DefaultFileName;
        }
        else
        {
            this->Slots[this->SlotIndex]->Name = Dialog::Clean(u"FILE_DEFAULT", nullptr);
        }
        this->Slots[this->SlotIndex]->AssistModeEnabled = false;
        this->Slots[this->SlotIndex]->VariantModeEnabled = false;
    }
    this->SlotSelected = true;
    this->Slots[this->SlotIndex]->Select(reset);
    for (int32_t i = 0; i < this->Slots->get_Length(); i++)
    {
        if (this->SlotIndex != i)
        {
            this->Slots[i]->Hide(0, (i < this->SlotIndex) ? -1 : 1);
        }
    }
}

void OuiFileSelect::Update()
{
    Monocle::Entity::Update();
    if (this->Focused)
    {
        if (!this->SlotSelected)
        {
            if (Input::MenuUp->get_Pressed() && this->SlotIndex > 0)
            {
                Audio::Play(u"event:/ui/main/savefile_rollover_up");
                this->SlotIndex--;
                return;
            }
            if (Input::MenuDown->get_Pressed() && this->SlotIndex < this->Slots->get_Length() - 1)
            {
                Audio::Play(u"event:/ui/main/savefile_rollover_down");
                this->SlotIndex++;
                return;
            }
            if (Input::MenuConfirm->get_Pressed())
            {
                Audio::Play(u"event:/ui/main/button_select");
                Audio::Play(u"event:/ui/main/whoosh_savefile_out");
                this->SelectSlot(true);
                return;
            }
            if (Input::MenuCancel->get_Pressed())
            {
                Audio::Play(u"event:/ui/main/button_back");
                Celeste::Oui::get_Overworld()->Goto<System::SharedPtr<OuiMainMenu> >();
                return;
            }
        }
        else if (Input::MenuCancel->get_Pressed() && !this->HasSlots && !this->Slots[this->SlotIndex]->StartingGame)
        {
            Audio::Play(u"event:/ui/main/button_back");
            Celeste::Oui::get_Overworld()->Goto<System::SharedPtr<OuiMainMenu> >();
        }
    }
}

OuiFileSelect::~OuiFileSelect()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void OuiFileSelect::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Oui::GetSharedMembers(result);
    
    result.Add("Celeste::OuiFileSelect::Slots", this->Slots);
}
#endif

} // namespace Celeste
