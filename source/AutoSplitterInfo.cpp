#include "AutoSplitterInfo.h"

#include <system/object_ext.h>

#include "SaveData.h"
#include "Monocle/Scene.h"
#include "Monocle/Engine.h"
#include "Level.h"
#include "AreaMode.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2433964493u, ::Celeste::AutoSplitterInfo, ThisTypeBaseTypesInfo);

void AutoSplitterInfo::Update()
{
    System::SharedPtr<Celeste::Level> level = System::AsCast<Celeste::Level>(Engine::get_Scene());
    this->ChapterStarted = (level != nullptr);
    this->ChapterComplete = (this->ChapterStarted && level->Completed);
    this->TimerActive = (this->ChapterStarted && !level->Completed);
    this->Chapter = (this->ChapterStarted ? level->Session->Area->ID : -1);
    this->Mode = (int32_t)(this->ChapterStarted ? level->Session->Area->Mode : ((AreaMode)(-1)));
    this->Level = (this->ChapterStarted ? level->Session->Level : u"");
    this->ChapterTime = (this->ChapterStarted ? level->Session->Time : INT64_C(0));
    this->FileTime = ((SaveData::Instance != nullptr) ? SaveData::Instance->Time : INT64_C(0));
    this->ChapterStrawberries = (this->ChapterStarted ? level->Session->Strawberries->Count : 0);
    this->FileStrawberries = ((SaveData::Instance != nullptr) ? SaveData::Instance->TotalStrawberries : 0);
    this->ChapterHeart = (this->ChapterStarted && level->Session->HeartGem);
    this->FileHearts = ((SaveData::Instance != nullptr) ? SaveData::Instance->get_TotalHeartGems() : 0);
    this->ChapterCassette = (this->ChapterStarted && level->Session->Cassette);
    this->FileCassettes = ((SaveData::Instance != nullptr) ? SaveData::Instance->get_TotalCassettes() : 0);
}

AutoSplitterInfo::AutoSplitterInfo() : Chapter(0), Mode(0), TimerActive(false), ChapterStarted(false)
    , ChapterComplete(false), ChapterTime(0), ChapterStrawberries(0), ChapterCassette(false), ChapterHeart(false)
    , FileTime(0), FileStrawberries(0), FileCassettes(0), FileHearts(0)
{
}

} // namespace Celeste
