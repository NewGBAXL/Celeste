#include "OuiJournalDeaths.h"

#include <system/scope_guard.h>

#include "SaveData.h"
#include "OuiJournal.h"
#include "Monocle/VirtualRenderTarget.h"
#include "Monocle/Draw.h"
#include "ModeProperties.h"
#include "MapData.h"
#include "LevelData.h"
#include "Language.h"
#include "EntityID.h"
#include "EntityData.h"
#include "Dialog.h"
#include "AreaStats.h"
#include "AreaModeStats.h"
#include "AreaMode.h"
#include "AreaData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3517332316u, ::Celeste::OuiJournalDeaths, ThisTypeBaseTypesInfo);

OuiJournalDeaths::OuiJournalDeaths(System::SharedPtr<OuiJournal> journal) : OuiJournalPage(journal)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->PageTexture = u"page";
    this->table = System::MakeObject<OuiJournalPage::Table>()->AddColumn(System::MakeObject<OuiJournalPage::TextCell>(Dialog::Clean(u"journal_deaths", nullptr), Microsoft::Xna::Framework::Vector2(1.f, 0.5f), 0.7f, this->TextColor, 300.f, false));
    for (int32_t i = 0; i < SaveData::Instance->get_UnlockedModes(); i++)
    {
        this->table->AddColumn(System::MakeObject<OuiJournalPage::TextCell>(Dialog::Clean(System::String(u"journal_mode_") + System::ObjectExt::ToString((AreaMode)i), nullptr), this->TextJustify, 0.6f, this->TextColor, 240.f, false));
    }
    System::ArrayPtr<bool> array = System::MakeArray<bool>({true, SaveData::Instance->get_UnlockedModes() >= 2, SaveData::Instance->get_UnlockedModes() >= 3});
    System::ArrayPtr<int32_t> array2 = System::MakeArray<int32_t>(3, 0);
    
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
                    array[0] = (array[1] = (array[2] = false));
                    break;
                }
                System::SharedPtr<OuiJournalPage::Row> row = this->table->AddRow();
                row->Add(System::MakeObject<OuiJournalPage::TextCell>(Dialog::Clean(areaData->Name, nullptr), Microsoft::Xna::Framework::Vector2(1.f, 0.5f), 0.6f, this->TextColor, 0.f, false));
                for (int32_t j = 0; j < SaveData::Instance->get_UnlockedModes(); j++)
                {
                    if (areaData->HasMode((AreaMode)j))
                    {
                        if (areaStats->Modes[j]->SingleRunCompleted)
                        {
                            int32_t num = areaStats->Modes[j]->BestDeaths;
                            if (num > 0)
                            {
                                auto entityData_enumerator = (AreaData::Areas->idx_get(areaStats->ID)->Mode[j]->MapData->Goldenberries)->GetEnumerator();
                                while (entityData_enumerator->MoveNext())
                                {
                                    auto&& entityData = entityData_enumerator->get_Current();
                                    
                                    EntityID item(entityData->Level->Name, entityData->ID);
                                    if (areaStats->Modes[j]->Strawberries->Contains(item))
                                    {
                                        num = 0;
                                    }
                                }
                            }
                            row->Add(System::MakeObject<OuiJournalPage::TextCell>(Dialog::Deaths(num), this->TextJustify, 0.5f, this->TextColor, 0.f, false));
                            array2[j] += num;
                        }
                        else
                        {
                            row->Add(System::MakeObject<OuiJournalPage::IconCell>(u"dot", 0.f));
                            array[j] = false;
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
    if (array[0] || array[1] || array[2])
    {
        this->table->AddRow();
        System::SharedPtr<OuiJournalPage::Row> row2 = this->table->AddRow();
        row2->Add(System::MakeObject<OuiJournalPage::TextCell>(Dialog::Clean(u"journal_totals", nullptr), Microsoft::Xna::Framework::Vector2(1.f, 0.5f), 0.7f, this->TextColor, 0.f, false));
        for (int32_t k = 0; k < SaveData::Instance->get_UnlockedModes(); k++)
        {
            row2->Add(System::MakeObject<OuiJournalPage::TextCell>(Dialog::Deaths(array2[k]), this->TextJustify, 0.6f, this->TextColor, 0.f, false));
        }
        this->table->AddRow();
    }
    int32_t num2 = 0;
    
    {
        auto areaStats2_enumerator = (SaveData::Instance->Areas)->GetEnumerator();
        while (areaStats2_enumerator->MoveNext())
        {
            auto&& areaStats2 = areaStats2_enumerator->get_Current();
            
            System::SharedPtr<AreaData> areaData2 = AreaData::Get(areaStats2->ID);
            if (areaData2->IsFinal)
            {
                if (areaData2->ID > SaveData::Instance->UnlockedAreas)
                {
                    break;
                }
                System::SharedPtr<OuiJournalPage::Row> row3 = this->table->AddRow();
                row3->Add(System::MakeObject<OuiJournalPage::TextCell>(Dialog::Clean(areaData2->Name, nullptr), Microsoft::Xna::Framework::Vector2(1.f, 0.5f), 0.6f, this->TextColor, 0.f, false));
                if (areaStats2->Modes[0]->SingleRunCompleted)
                {
                    int32_t num3 = areaStats2->Modes[0]->BestDeaths;
                    if (num3 > 0)
                    {
                        auto entityData2_enumerator = (AreaData::Areas->idx_get(areaStats2->ID)->Mode[0]->MapData->Goldenberries)->GetEnumerator();
                        while (entityData2_enumerator->MoveNext())
                        {
                            auto&& entityData2 = entityData2_enumerator->get_Current();
                            
                            EntityID item2(entityData2->Level->Name, entityData2->ID);
                            if (areaStats2->Modes[0]->Strawberries->Contains(item2))
                            {
                                num3 = 0;
                            }
                        }
                    }
                    System::SharedPtr<OuiJournalPage::TextCell> entry = System::MakeObject<OuiJournalPage::TextCell>(Dialog::Deaths(num3), this->TextJustify, 0.5f, this->TextColor, 0.f, false);
                    row3->Add(entry);
                    num2 += num3;
                }
                else
                {
                    row3->Add(System::MakeObject<OuiJournalPage::IconCell>(u"dot", 0.f));
                }
                this->table->AddRow();
            }
        }
    }
    if (array[0] && array[1] && array[2])
    {
        System::SharedPtr<OuiJournalPage::TextCell> textCell = System::MakeObject<OuiJournalPage::TextCell>(Dialog::Deaths(array2[0] + array2[1] + array2[2] + num2), this->TextJustify, 0.6f, this->TextColor, 0.f, false);
        textCell->SpreadOverColumns = 3;
        this->table->AddRow()->Add(System::MakeObject<OuiJournalPage::TextCell>(Dialog::Clean(u"journal_grandtotal", nullptr), Microsoft::Xna::Framework::Vector2(1.f, 0.5f), 0.7f, this->TextColor, 0.f, false))->Add(textCell);
    }
}

void OuiJournalDeaths::Redraw(System::SharedPtr<Monocle::VirtualRenderTarget> buffer)
{
    Celeste::OuiJournalPage::Redraw(buffer);
    Draw::get_SpriteBatch()->Begin();
    this->table->Render(Microsoft::Xna::Framework::Vector2(60.f, 20.f));
    Draw::get_SpriteBatch()->End();
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void OuiJournalDeaths::GetSharedMembers(System::Object::shared_members_type& result) const
{
    OuiJournalPage::GetSharedMembers(result);
    
    result.Add("Celeste::OuiJournalDeaths::table", this->table);
}
#endif

} // namespace Celeste
