#include "TempleEndingMusicHandler.h"

#include <system/text/regularexpressions/regex.h>
#include <system/scope_guard.h>
#include <system/collections/hashset.h>
#include <cstdint>

#include "Tags.h"
#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "LevelData.h"
#include "Level.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1754746850u, ::Celeste::TempleEndingMusicHandler, ThisTypeBaseTypesInfo);

const System::String TempleEndingMusicHandler::StartLevel = u"e-01";
const System::String TempleEndingMusicHandler::EndLevel = u"e-09";
const System::String TempleEndingMusicHandler::ApplyIn = u"e-*";

TempleEndingMusicHandler::TempleEndingMusicHandler()
    : levels(System::MakeObject<System::Collections::Generic::HashSet<System::String>>()), startX(0), endX(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Tag((BitTag::to_Int32(Tags::TransitionUpdate) | BitTag::to_Int32(Tags::Global)));
}

void TempleEndingMusicHandler::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Awake(scene);
    System::SharedPtr<System::Text::RegularExpressions::Regex> regex = System::MakeObject<System::Text::RegularExpressions::Regex>(System::Text::RegularExpressions::Regex::Escape(u"e-*").Replace(u"\\*", u".*") + u"$");
    
    {
        auto levelData_enumerator = ((System::AsCast<Celeste::Level>(scene))->Session->MapData->Levels)->GetEnumerator();
        while (levelData_enumerator->MoveNext())
        {
            auto&& levelData = levelData_enumerator->get_Current();
            
            if (System::ObjectExt::Equals(levelData->Name, u"e-01"))
            {
                this->startX = (float)levelData->Bounds.get_Left();
            }
            else if (System::ObjectExt::Equals(levelData->Name, u"e-09"))
            {
                this->endX = (float)levelData->Bounds.get_Right();
            }
            if (regex->IsMatch(levelData->Name))
            {
                this->levels->TryAdd(levelData->Name);
            }
        }
    }
}

void TempleEndingMusicHandler::Update()
{
    Monocle::Entity::Update();
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
    System::SharedPtr<Player> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (entity != nullptr && this->levels->Contains(level->Session->Level) && Audio::CurrentMusic == u"event:/music/lvl5/mirror")
    {
        float num = Calc::Clamp((entity->get_X() - this->startX) / (this->endX - this->startX), 0.f, 1.f);
        level->Session->Audio->Music->Layer(1, 1.f - num);
        level->Session->Audio->Music->Layer(5, num);
        level->Session->Audio->Apply(false);
    }
}

TempleEndingMusicHandler::~TempleEndingMusicHandler()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void TempleEndingMusicHandler::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::TempleEndingMusicHandler::levels", this->levels);
}
#endif

} // namespace Celeste
