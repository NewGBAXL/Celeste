#include "CS10_FreeBird.h"

#include <system/object.h>
#include <system/collections/ienumerator_ng.h>

#include "Monocle/Entity.h"
#include "Monocle/Coroutine.h"
#include "Level.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3347113868u, ::Celeste::CS10_FreeBird, ThisTypeBaseTypesInfo);

CS10_FreeBird::CS10_FreeBird() : CutsceneEntity(true, false)
{
}

void CS10_FreeBird::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Cutscene(level), true));
}

System::SharedPtr<System::Collections::IEnumerator> CS10_FreeBird::Cutscene(System::SharedPtr<Celeste::Level> level)
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return Textbox.Say ("CH9_FREE_BIRD", new Func<IEnumerator>[0]);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return new FadeWipe (level, false, null) {
    	Duration = 3f
    }.Duration;
    
    Celeste::CutsceneEntity::EndCutscene(level, true);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS10_FreeBird::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    level->CompleteArea(false, true, false);
}

CS10_FreeBird::~CS10_FreeBird()
{
}

} // namespace Celeste
