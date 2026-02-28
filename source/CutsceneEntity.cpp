#include "CutsceneEntity.h"

#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/action.h>

#include "Monocle/Scene.h"
#include "Monocle/Engine.h"
#include "Level.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(507570134u, ::Celeste::CutsceneEntity, ThisTypeBaseTypesInfo);

bool CutsceneEntity::get_Running()
{
    return pr_Running;
}

void CutsceneEntity::set_Running(bool value)
{
    pr_Running = value;
}

bool CutsceneEntity::get_FadeInOnSkip()
{
    return pr_FadeInOnSkip;
}

void CutsceneEntity::set_FadeInOnSkip(bool value)
{
    pr_FadeInOnSkip = value;
}

CutsceneEntity::CutsceneEntity(bool fadeInOnSkip /* = true*/, bool endingChapterAfter /* = false*/)
    : pr_Running(false), pr_FadeInOnSkip(false), WasSkipped(false), RemoveOnSkipped(true), EndingChapterAfter(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->set_FadeInOnSkip(fadeInOnSkip);
    this->EndingChapterAfter = endingChapterAfter;
}

void CutsceneEntity::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    this->Level = (System::AsCast<Celeste::Level>(scene));
    this->Start();
}

void CutsceneEntity::Start()
{
    this->set_Running(true);
    this->Level->StartCutscene(System::Action<System::SharedPtr<Celeste::Level>>(std::bind(&Celeste::CutsceneEntity::SkipCutscene, System::WeakPtr<CutsceneEntity>(this), std::placeholders::_1)), this->get_FadeInOnSkip(), this->EndingChapterAfter, true);
    this->OnBegin(this->Level);
}

void CutsceneEntity::Update()
{
    if (this->Level->RetryPlayerCorpse != nullptr)
    {
        this->Active = false;
        return;
    }
    Monocle::Entity::Update();
}

void CutsceneEntity::SkipCutscene(System::SharedPtr<Celeste::Level> level)
{
    this->WasSkipped = true;
    this->EndCutscene(level, this->RemoveOnSkipped);
}

void CutsceneEntity::EndCutscene(System::SharedPtr<Celeste::Level> level, bool removeSelf /* = true*/)
{
    this->set_Running(false);
    this->OnEnd(level);
    level->EndCutscene();
    if (removeSelf)
    {
        Monocle::Entity::RemoveSelf();
    }
}

System::SharedPtr<System::Collections::IEnumerator> CutsceneEntity::CameraTo(Microsoft::Xna::Framework::Vector2 target, float duration, Monocle::Ease::Easer ease /* = nullptr*/, float delay /* = 0.f*/)
{
    if (ease == nullptr)
    {
        ease = Ease::CubeInOut;
    }
    if (delay > 0.f)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return delay;
        
    }
    System::SharedPtr<Celeste::Level> level = System::AsCast<Celeste::Level>(Engine::get_Scene());
    Microsoft::Xna::Framework::Vector2 from = level->Camera->Position;
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() / duration)
    {
        level->Camera->Position = from + (target - from) * ease(p);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    level->Camera->Position = target;
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

CutsceneEntity::~CutsceneEntity()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CutsceneEntity::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::CutsceneEntity::Level", this->Level);
}
#endif

} // namespace Celeste
