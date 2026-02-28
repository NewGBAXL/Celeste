#include "PreviewPostcard.h"

#include <system/scope_guard.h>

#include "Postcard.h"
#include "OverworldLoader.h"
#include "Overworld.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "HudRenderer.h"
#include "HiresSnow.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(741495055u, ::Celeste::PreviewPostcard, ThisTypeBaseTypesInfo);

PreviewPostcard::PreviewPostcard(System::SharedPtr<Postcard> postcard)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Audio::SetMusic(nullptr, true, true);
    Audio::SetAmbience(nullptr, true);
    this->postcard = postcard;
    Monocle::Scene::Add(System::MakeObject<Entity>());
    Monocle::Scene::Add(System::MakeObject<HudRenderer>());
}

System::SharedPtr<System::Collections::IEnumerator> PreviewPostcard::Routine(System::SharedPtr<Postcard> postcard)
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    Monocle::Scene::Add(postcard);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return postcard.DisplayRoutine ();
    
    Engine::set_Scene(System::MakeObject<OverworldLoader>(Celeste::Overworld::StartMode::MainMenu, nullptr));
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void PreviewPostcard::BeforeRender()
{
    Monocle::Scene::BeforeRender();
    if (this->postcard != nullptr)
    {
        this->postcard->BeforeRender();
    }
}

PreviewPostcard::~PreviewPostcard()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void PreviewPostcard::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Scene::GetSharedMembers(result);
    
    result.Add("Celeste::PreviewPostcard::postcard", this->postcard);
}
#endif

} // namespace Celeste
