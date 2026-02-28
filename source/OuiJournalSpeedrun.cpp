#include "OuiJournalSpeedrun.h"

#include <system/scope_guard.h>

#include "SaveData.h"
#include "OuiJournal.h"
#include "Monocle/VirtualRenderTarget.h"
#include "Monocle/Draw.h"
#include "Language.h"
#include "Dialog.h"
#include "AreaStats.h"
#include "AreaModeStats.h"
#include "AreaMode.h"
#include "AreaData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(4280006081u, ::Celeste::OuiJournalSpeedrun, ThisTypeBaseTypesInfo);

OuiJournalSpeedrun::OuiJournalSpeedrun(System::SharedPtr<OuiJournal> journal) : OuiJournalPage(journal)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->PageTexture = u"page";
    Microsoft::Xna::Framework::Vector2 justify(0.5f, 0.5f);
    float num = 0.5f;
    Microsoft::Xna::Framework::Color color = Microsoft::Xna::Framework::Color::get_Black() * 0.6f;
    this->table = System::MakeObject<OuiJournalPage::Table>()->AddColumn(System::MakeObject<OuiJournalPage::TextCell>(Dialog::Clean(u"journal_speedruns", nullptr), Microsoft::Xna::Framework::Vector2(1.f, 0.5f), 0.7f, Microsoft::Xna::Framework::Color::get_Black() * 0.7f, 0.f, false))->AddColumn(System::MakeObject<OuiJournalPage::TextCell>(Dialog::Clean(u"journal_mode_normal", nullptr), justify, num + 0.1f, color, 240.f, false))->AddColumn(System::MakeObject<OuiJournalPage::TextCell>(Dialog::Clean(u"journal_mode_normal_fullclear", nullptr), justify, num + 0.1f, color, 240.f, false));
    if (SaveData::Instance->get_UnlockedModes() >= 2)
    {
        this->table->AddColumn(System::MakeObject<OuiJournalPage::TextCell>(Dialog::Clean(u"journal_mode_bside", nullptr), justify, num + 0.1f, color, 240.f, false));
    }
    if (SaveData::Instance->get_UnlockedModes() >= 3)
    {
        this->table->AddColumn(System::MakeObject<OuiJournalPage::TextCell>(Dialog::Clean(u"journal_mode_cside", nullptr), justify, num + 0.1f, color, 240.f, false));
    }
    
    {
        auto areaStats_enumerator = (SaveData::Instance->Areas)->GetEnumerator();
        while (areaStats_enumerator->MoveNext())
        {
            auto&& areaStats = areaStats_enumerator->get_Current();
            
            System::SharedPtr<AreaData> areaData = AreaData::Get(areaStats->ID);
            if (!areaData->Interlude && !areaData->IsFinal)
            {
                if (areaData->ID > SaveData::Instance->UnlockedAreas)
                {
                    break;
                }
                System::SharedPtr<OuiJournalPage::Row> row = this->table->AddRow()->Add(System::MakeObject<OuiJournalPage::TextCell>(Dialog::Clean(areaData->Name, nullptr), Microsoft::Xna::Framework::Vector2(1.f, 0.5f), num + 0.1f, color, 0.f, false));
                if (areaStats->Modes[0]->BestTime > INT64_C(0))
                {
                    row->Add(System::MakeObject<OuiJournalPage::TextCell>(Dialog::Time(areaStats->Modes[0]->BestTime), justify, num, color, 0.f, false));
                }
                else
                {
                    row->Add(System::MakeObject<OuiJournalPage::IconCell>(u"dot", 0.f));
                }
                if (areaData->CanFullClear)
                {
                    if (areaStats->Modes[0]->BestFullClearTime > INT64_C(0))
                    {
                        row->Add(System::MakeObject<OuiJournalPage::TextCell>(Dialog::Time(areaStats->Modes[0]->BestFullClearTime), justify, num, color, 0.f, false));
                    }
                    else
                    {
                        row->Add(System::MakeObject<OuiJournalPage::IconCell>(u"dot", 0.f));
                    }
                }
                else
                {
                    row->Add(System::MakeObject<OuiJournalPage::TextCell>(u"-", this->TextJustify, 0.5f, this->TextColor, 0.f, false));
                }
                if (SaveData::Instance->get_UnlockedModes() >= 2)
                {
                    if (areaData->HasMode(Celeste::AreaMode::BSide))
                    {
                        if (areaStats->Modes[1]->BestTime > INT64_C(0))
                        {
                            row->Add(System::MakeObject<OuiJournalPage::TextCell>(Dialog::Time(areaStats->Modes[1]->BestTime), justify, num, color, 0.f, false));
                        }
                        else
                        {
                            row->Add(System::MakeObject<OuiJournalPage::IconCell>(u"dot", 0.f));
                        }
                    }
                    else
                    {
                        row->Add(System::MakeObject<OuiJournalPage::TextCell>(u"-", this->TextJustify, 0.5f, this->TextColor, 0.f, false));
                    }
                }
                if (SaveData::Instance->get_UnlockedModes() >= 3)
                {
                    if (areaData->HasMode(Celeste::AreaMode::CSide))
                    {
                        if (areaStats->Modes[2]->BestTime > INT64_C(0))
                        {
                            row->Add(System::MakeObject<OuiJournalPage::TextCell>(Dialog::Time(areaStats->Modes[2]->BestTime), justify, num, color, 0.f, false));
                        }
                        else
                        {
                            row->Add(System::MakeObject<OuiJournalPage::IconCell>(u"dot", 0.f));
                        }
                    }
                    else
                    {
                        row->Add(System::MakeObject<OuiJournalPage::TextCell>(u"-", this->TextJustify, 0.5f, this->TextColor, 0.f, false));
                    }
                }
            }
        }
    }
    bool flag = true;
    bool flag2 = true;
    bool flag3 = true;
    bool flag4 = true;
    int64_t num2 = INT64_C(0);
    int64_t num3 = INT64_C(0);
    int64_t num4 = INT64_C(0);
    int64_t num5 = INT64_C(0);
    
    {
        auto areaStats2_enumerator = (SaveData::Instance->Areas)->GetEnumerator();
        while (areaStats2_enumerator->MoveNext())
        {
            auto&& areaStats2 = areaStats2_enumerator->get_Current();
            
            System::SharedPtr<AreaData> areaData2 = AreaData::Get(areaStats2->ID);
            if (!areaData2->Interlude && !areaData2->IsFinal)
            {
                if (areaStats2->ID > SaveData::Instance->UnlockedAreas)
                {
                    flag2 = (flag = (flag3 = (flag4 = false)));
                    break;
                }
                num2 += areaStats2->Modes[0]->BestTime;
                num3 += areaStats2->Modes[0]->BestFullClearTime;
                num4 += areaStats2->Modes[1]->BestTime;
                num5 += areaStats2->Modes[2]->BestTime;
                if (areaStats2->Modes[0]->BestTime <= INT64_C(0))
                {
                    flag = false;
                }
                if (areaData2->CanFullClear && areaStats2->Modes[0]->BestFullClearTime <= INT64_C(0))
                {
                    flag2 = false;
                }
                if (areaData2->HasMode(Celeste::AreaMode::BSide) && areaStats2->Modes[1]->BestTime <= INT64_C(0))
                {
                    flag3 = false;
                }
                if (areaData2->HasMode(Celeste::AreaMode::CSide) && areaStats2->Modes[2]->BestTime <= INT64_C(0))
                {
                    flag4 = false;
                }
            }
        }
    }
    if (flag || flag2 || flag3 || flag4)
    {
        this->table->AddRow();
        System::SharedPtr<OuiJournalPage::Row> row2 = this->table->AddRow()->Add(System::MakeObject<OuiJournalPage::TextCell>(Dialog::Clean(u"journal_totals", nullptr), Microsoft::Xna::Framework::Vector2(1.f, 0.5f), num + 0.2f, color, 0.f, false));
        if (flag)
        {
            row2->Add(System::MakeObject<OuiJournalPage::TextCell>(Dialog::Time(num2), justify, num + 0.1f, color, 0.f, false));
        }
        else
        {
            row2->Add(System::MakeObject<OuiJournalPage::IconCell>(u"dot", 0.f));
        }
        if (flag2)
        {
            row2->Add(System::MakeObject<OuiJournalPage::TextCell>(Dialog::Time(num3), justify, num + 0.1f, color, 0.f, false));
        }
        else
        {
            row2->Add(System::MakeObject<OuiJournalPage::IconCell>(u"dot", 0.f));
        }
        if (SaveData::Instance->get_UnlockedModes() >= 2)
        {
            if (flag3)
            {
                row2->Add(System::MakeObject<OuiJournalPage::TextCell>(Dialog::Time(num4), justify, num + 0.1f, color, 0.f, false));
            }
            else
            {
                row2->Add(System::MakeObject<OuiJournalPage::IconCell>(u"dot", 0.f));
            }
        }
        if (SaveData::Instance->get_UnlockedModes() >= 3)
        {
            if (flag4)
            {
                row2->Add(System::MakeObject<OuiJournalPage::TextCell>(Dialog::Time(num5), justify, num + 0.1f, color, 0.f, false));
            }
            else
            {
                row2->Add(System::MakeObject<OuiJournalPage::IconCell>(u"dot", 0.f));
            }
        }
        this->table->AddRow();
    }
    int64_t num6 = INT64_C(0);
    
    {
        auto areaStats3_enumerator = (SaveData::Instance->Areas)->GetEnumerator();
        while (areaStats3_enumerator->MoveNext())
        {
            auto&& areaStats3 = areaStats3_enumerator->get_Current();
            
            System::SharedPtr<AreaData> areaData3 = AreaData::Get(areaStats3->ID);
            if (areaData3->IsFinal)
            {
                if (areaData3->ID > SaveData::Instance->UnlockedAreas)
                {
                    break;
                }
                num6 += areaStats3->Modes[0]->BestTime;
                System::SharedPtr<OuiJournalPage::Row> row3 = this->table->AddRow()->Add(System::MakeObject<OuiJournalPage::TextCell>(Dialog::Clean(areaData3->Name, nullptr), Microsoft::Xna::Framework::Vector2(1.f, 0.5f), num + 0.1f, color, 0.f, false));
                row3->Add(nullptr);
                if (areaStats3->Modes[0]->BestTime > INT64_C(0))
                {
                    row3->Add(System::MakeObject<OuiJournalPage::TextCell>(Dialog::Time(areaStats3->Modes[0]->BestTime), justify, num, color, 0.f, false));
                }
                else
                {
                    row3->Add(System::MakeObject<OuiJournalPage::IconCell>(u"dot", 0.f));
                }
                this->table->AddRow();
            }
        }
    }
    if (flag && flag2 && flag3 && flag4)
    {
        System::SharedPtr<OuiJournalPage::TextCell> textCell = System::MakeObject<OuiJournalPage::TextCell>(Dialog::Time(num2 + num3 + num4 + num5 + num6), justify, num + 0.2f, color, 0.f, false);
        textCell->SpreadOverColumns = 1 + SaveData::Instance->get_UnlockedModes();
        this->table->AddRow()->Add(System::MakeObject<OuiJournalPage::TextCell>(Dialog::Clean(u"journal_grandtotal", nullptr), Microsoft::Xna::Framework::Vector2(1.f, 0.5f), num + 0.3f, color, 0.f, false))->Add(textCell);
    }
}

void OuiJournalSpeedrun::Redraw(System::SharedPtr<Monocle::VirtualRenderTarget> buffer)
{
    Celeste::OuiJournalPage::Redraw(buffer);
    Draw::get_SpriteBatch()->Begin();
    this->table->Render(Microsoft::Xna::Framework::Vector2(60.f, 20.f));
    Draw::get_SpriteBatch()->End();
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void OuiJournalSpeedrun::GetSharedMembers(System::Object::shared_members_type& result) const
{
    OuiJournalPage::GetSharedMembers(result);
    
    result.Add("Celeste::OuiJournalSpeedrun::table", this->table);
}
#endif

} // namespace Celeste
