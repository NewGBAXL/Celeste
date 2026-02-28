#include "OuiJournalCover.h"

#include "SaveData.h"
#include "OuiJournal.h"
#include "Monocle/VirtualRenderTarget.h"
#include "Monocle/Draw.h"
#include "Language.h"
#include "Dialog.h"
#include "ActiveFont.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2226095418u, ::Celeste::OuiJournalCover, ThisTypeBaseTypesInfo);

OuiJournalCover::OuiJournalCover(System::SharedPtr<OuiJournal> journal) : OuiJournalPage(journal)
{
    this->PageTexture = u"cover";
}

void OuiJournalCover::Redraw(System::SharedPtr<Monocle::VirtualRenderTarget> buffer)
{
    Celeste::OuiJournalPage::Redraw(buffer);
    Draw::get_SpriteBatch()->Begin();
    System::String text = Dialog::Clean(u"journal_of", nullptr);
    if (text.get_Length() > 0)
    {
        text += u"\n";
    }
    if (SaveData::Instance != nullptr && Dialog::Language->CanDisplay(SaveData::Instance->Name))
    {
        text += SaveData::Instance->Name;
    }
    else
    {
        text += Dialog::Clean(u"FILE_DEFAULT", nullptr);
    }
    ActiveFont::Draw(text, Microsoft::Xna::Framework::Vector2(805.f, 400.f), Microsoft::Xna::Framework::Vector2(0.5f, 0.5f), Microsoft::Xna::Framework::Vector2::get_One() * 2.f, Microsoft::Xna::Framework::Color::get_Black() * 0.5f);
    Draw::get_SpriteBatch()->End();
}

} // namespace Celeste
