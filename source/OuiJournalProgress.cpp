#include "OuiJournalProgress.h"

#include <system/scope_guard.h>
#include <system/convert.h>

#include "SaveData.h"
#include "OuiJournal.h"
#include "MTN.h"
#include "Monocle/VirtualRenderTarget.h"
#include "Monocle/MTexture.h"
#include "Monocle/Draw.h"
#include "Monocle/Atlas.h"
#include "ModeProperties.h"
#include "Language.h"
#include "Dialog.h"
#include "AreaStats.h"
#include "AreaModeStats.h"
#include "AreaMode.h"
#include "AreaData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2898765930u, ::Celeste::OuiJournalProgress, ThisTypeBaseTypesInfo);

OuiJournalProgress::OuiJournalProgress(System::SharedPtr<OuiJournal> journal) : OuiJournalPage(journal)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->PageTexture = u"page";
    this->table = System::MakeObject<OuiJournalPage::Table>()->AddColumn(System::MakeObject<OuiJournalPage::TextCell>(Dialog::Clean(u"journal_progress", nullptr), Microsoft::Xna::Framework::Vector2(0.f, 0.5f), 1.f, Microsoft::Xna::Framework::Color::get_Black() * 0.7f, 0.f, false))->AddColumn(System::MakeObject<OuiJournalPage::EmptyCell>(20.f))->AddColumn(System::MakeObject<OuiJournalPage::EmptyCell>(64.f))->AddColumn(System::MakeObject<OuiJournalPage::EmptyCell>(64.f))->AddColumn(System::MakeObject<OuiJournalPage::EmptyCell>(100.f))->AddColumn(System::MakeObject<OuiJournalPage::IconCell>(u"strawberry", 150.f))->AddColumn(System::MakeObject<OuiJournalPage::IconCell>(u"skullblue", 100.f));
    if (SaveData::Instance->get_UnlockedModes() >= 2)
    {
        this->table->AddColumn(System::MakeObject<OuiJournalPage::IconCell>(u"skullred", 100.f));
    }
    if (SaveData::Instance->get_UnlockedModes() >= 3)
    {
        this->table->AddColumn(System::MakeObject<OuiJournalPage::IconCell>(u"skullgold", 100.f));
    }
    this->table->AddColumn(System::MakeObject<OuiJournalPage::IconCell>(u"time", 220.f));
    
    {
        auto areaStats_enumerator = (SaveData::Instance->Areas)->GetEnumerator();
        while (areaStats_enumerator->MoveNext())
        {
            auto&& areaStats = areaStats_enumerator->get_Current();
            
            System::SharedPtr<AreaData> areaData = AreaData::Get(areaStats->ID);
            if (!areaData->Interlude)
            {
                if (areaData->ID > SaveData::Instance->UnlockedAreas)
                {
                    break;
                }
                System::String text;
                if (areaData->Mode[0]->TotalStrawberries > 0 || areaStats->get_TotalStrawberries() > 0)
                {
                    text = System::Convert::ToString(areaStats->get_TotalStrawberries());
                    if (areaStats->Modes[0]->Completed)
                    {
                        text = text + u"/" + areaData->Mode[0]->TotalStrawberries;
                    }
                }
                else
                {
                    text = u"-";
                }
                System::SharedPtr<System::Collections::Generic::List<System::String>> list = System::MakeObject<System::Collections::Generic::List<System::String>>();
                for (int32_t i = 0; i < areaStats->Modes->get_Length(); i++)
                {
                    if (areaStats->Modes[i]->HeartGem)
                    {
                        list->Add(System::String(u"heartgem") + i);
                    }
                }
                if (list->get_Count() <= 0)
                {
                    list->Add(u"dot");
                }
                System::SharedPtr<OuiJournalPage::IconsCell> iconsCell;
                System::SharedPtr<OuiJournalPage::Row> row = this->table->AddRow()->Add(System::MakeObject<OuiJournalPage::TextCell>(Dialog::Clean(areaData->Name, nullptr), Microsoft::Xna::Framework::Vector2(1.f, 0.5f), 0.6f, this->TextColor, 0.f, false))->Add(nullptr)->Add(iconsCell = System::MakeObject<OuiJournalPage::IconsCell>(System::MakeArray<System::String>({this->CompletionIcon(areaStats)})));
                if (areaData->CanFullClear)
                {
                    row->Add(System::MakeObject<OuiJournalPage::IconsCell>(System::MakeArray<System::String>({areaStats->Cassette ? System::String(u"cassette") : System::String(u"dot")})));
                    row->Add(System::MakeObject<OuiJournalPage::IconsCell>(-32.f, list->ToArray()));
                }
                else
                {
                    iconsCell->SpreadOverColumns = 3;
                    row->Add(nullptr)->Add(nullptr);
                }
                row->Add(System::MakeObject<OuiJournalPage::TextCell>(text, this->TextJustify, 0.5f, this->TextColor, 0.f, false));
                if (areaData->IsFinal)
                {
                    row->Add([&]{ auto tmp_0 = System::MakeObject<OuiJournalPage::TextCell>(Dialog::Deaths(areaStats->Modes[0]->Deaths), this->TextJustify, 0.5f, this->TextColor, 0.f, false); tmp_0->SpreadOverColumns = SaveData::Instance->get_UnlockedModes(); return tmp_0; }());
                    for (int32_t j = 0; j < SaveData::Instance->get_UnlockedModes() - 1; j++)
                    {
                        row->Add(nullptr);
                    }
                }
                else
                {
                    for (int32_t k = 0; k < SaveData::Instance->get_UnlockedModes(); k++)
                    {
                        if (areaData->HasMode((AreaMode)k))
                        {
                            row->Add(System::MakeObject<OuiJournalPage::TextCell>(Dialog::Deaths(areaStats->Modes[k]->Deaths), this->TextJustify, 0.5f, this->TextColor, 0.f, false));
                        }
                        else
                        {
                            row->Add(System::MakeObject<OuiJournalPage::TextCell>(u"-", this->TextJustify, 0.5f, this->TextColor, 0.f, false));
                        }
                    }
                }
                if (areaStats->get_TotalTimePlayed() > INT64_C(0))
                {
                    row->Add(System::MakeObject<OuiJournalPage::TextCell>(Dialog::Time(areaStats->get_TotalTimePlayed()), this->TextJustify, 0.5f, this->TextColor, 0.f, false));
                }
                else
                {
                    row->Add(System::MakeObject<OuiJournalPage::IconCell>(u"dot", 0.f));
                }
            }
        }
    }
    if (this->table->get_Rows() > 1)
    {
        this->table->AddRow();
        System::SharedPtr<OuiJournalPage::Row> row2 = this->table->AddRow()->Add(System::MakeObject<OuiJournalPage::TextCell>(Dialog::Clean(u"journal_totals", nullptr), Microsoft::Xna::Framework::Vector2(1.f, 0.5f), 0.7f, this->TextColor, 0.f, false))->Add(nullptr)->Add(nullptr)->Add(nullptr)->Add(nullptr)->Add(System::MakeObject<OuiJournalPage::TextCell>(System::Convert::ToString(SaveData::Instance->TotalStrawberries), this->TextJustify, 0.6f, this->TextColor, 0.f, false));
        row2->Add([&]{ auto tmp_1 = System::MakeObject<OuiJournalPage::TextCell>(Dialog::Deaths(SaveData::Instance->TotalDeaths), this->TextJustify, 0.6f, this->TextColor, 0.f, false); tmp_1->SpreadOverColumns = SaveData::Instance->get_UnlockedModes(); return tmp_1; }());
        for (int32_t l = 1; l < SaveData::Instance->get_UnlockedModes(); l++)
        {
            row2->Add(nullptr);
        }
        row2->Add(System::MakeObject<OuiJournalPage::TextCell>(Dialog::Time(SaveData::Instance->Time), this->TextJustify, 0.6f, this->TextColor, 0.f, false));
        this->table->AddRow();
    }
}

System::String OuiJournalProgress::CompletionIcon(System::SharedPtr<AreaStats> data)
{
    if (!AreaData::Get(data->ID)->CanFullClear && data->Modes[0]->Completed)
    {
        return u"beat";
    }
    if (data->Modes[0]->FullClear)
    {
        return u"fullclear";
    }
    if (data->Modes[0]->Completed)
    {
        return u"clear";
    }
    return u"dot";
}

void OuiJournalProgress::Redraw(System::SharedPtr<Monocle::VirtualRenderTarget> buffer)
{
    Celeste::OuiJournalPage::Redraw(buffer);
    Draw::get_SpriteBatch()->Begin();
    this->table->Render(Microsoft::Xna::Framework::Vector2(60.f, 20.f));
    Draw::get_SpriteBatch()->End();
}

void OuiJournalProgress::DrawIcon(Microsoft::Xna::Framework::Vector2 pos, bool obtained, System::String icon)
{
    if (obtained)
    {
        MTN::Journal->idx_get(icon)->DrawCentered(pos);
        return;
    }
    MTN::Journal->idx_get(u"dot")->DrawCentered(pos);
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void OuiJournalProgress::GetSharedMembers(System::Object::shared_members_type& result) const
{
    OuiJournalPage::GetSharedMembers(result);
    
    result.Add("Celeste::OuiJournalProgress::table", this->table);
}
#endif

} // namespace Celeste
