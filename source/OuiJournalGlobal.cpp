#include "OuiJournalGlobal.h"

#include <system/scope_guard.h>
#include <system/enum.h>
#include <system/convert.h>

#include "Stats.h"
#include "Stat.h"
#include "Settings.h"
#include "SaveData.h"
#include "OuiJournal.h"
#include "Monocle/VirtualRenderTarget.h"
#include "Monocle/Draw.h"
#include "Language.h"
#include "Dialog.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1914522048u, ::Celeste::OuiJournalGlobal, ThisTypeBaseTypesInfo);

OuiJournalGlobal::OuiJournalGlobal(System::SharedPtr<OuiJournal> journal) : OuiJournalPage(journal)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->PageTexture = u"page";
    this->table = System::MakeObject<OuiJournalPage::Table>()->AddColumn(System::MakeObject<OuiJournalPage::TextCell>(u"", Microsoft::Xna::Framework::Vector2(1.f, 0.5f), 1.f, this->TextColor, 700.f, false))->AddColumn(System::MakeObject<OuiJournalPage::TextCell>(Dialog::Clean(u"STATS_TITLE", nullptr), Microsoft::Xna::Framework::Vector2(0.5f, 0.5f), 1.f, this->TextColor, 48.f, true))->AddColumn(System::MakeObject<OuiJournalPage::TextCell>(u"", Microsoft::Xna::Framework::Vector2(1.f, 0.5f), 0.7f, this->TextColor, 700.f, false));
    
    {
        auto obj_enumerator = (System::Enum<Stat>::GetValues())->GetEnumerator();
        while (obj_enumerator->MoveNext())
        {
            auto&& obj = obj_enumerator->get_Current();
            
            Stat stat = System::ExplicitCast<Celeste::Stat>(obj);
            if (SaveData::Instance->CheatMode || SaveData::Instance->DebugMode || ((stat != Celeste::Stat::GOLDBERRIES || SaveData::Instance->get_TotalHeartGems() >= 16) && ((stat != Celeste::Stat::PICO_BERRIES && stat != Celeste::Stat::PICO_COMPLETES && stat != Celeste::Stat::PICO_DEATHS) || Settings::Instance->Pico8OnMainMenu)))
            {
                System::String text = System::Convert::ToString(Stats::Global(stat));
                System::String text2 = Stats::Name(stat);
                System::String text3 = u"";
                int32_t i = text.get_Length() - 1;
                int32_t num = 0;
                while (i >= 0)
                {
                    text3 = System::Convert::ToString(text[i]) + ((num > 0 && num % 3 == 0) ? System::String(u",") : System::String(u"")) + text3;
                    i--;
                    num++;
                }
                System::SharedPtr<OuiJournalPage::Row> row = this->table->AddRow();
                row->Add(System::MakeObject<OuiJournalPage::TextCell>(text2, Microsoft::Xna::Framework::Vector2(1.f, 0.5f), 0.7f, this->TextColor, 0.f, false));
                row->Add(nullptr);
                row->Add(System::MakeObject<OuiJournalPage::TextCell>(text3, Microsoft::Xna::Framework::Vector2(0.f, 0.5f), 0.8f, this->TextColor, 0.f, false));
            }
        }
    }
}

void OuiJournalGlobal::Redraw(System::SharedPtr<Monocle::VirtualRenderTarget> buffer)
{
    Celeste::OuiJournalPage::Redraw(buffer);
    Draw::get_SpriteBatch()->Begin();
    this->table->Render(Microsoft::Xna::Framework::Vector2(60.f, 20.f));
    Draw::get_SpriteBatch()->End();
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void OuiJournalGlobal::GetSharedMembers(System::Object::shared_members_type& result) const
{
    OuiJournalPage::GetSharedMembers(result);
    
    result.Add("Celeste::OuiJournalGlobal::table", this->table);
}
#endif

} // namespace Celeste
