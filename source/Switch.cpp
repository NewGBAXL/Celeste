#include "Switch.h"

#include <system/setters_wrap.h>
#include <system/details/dispose_guard.h>

#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Level.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(185022525u, ::Celeste::Switch, ThisTypeBaseTypesInfo);

bool Switch::get_Activated()
{
    return pr_Activated;
}

void Switch::set_Activated(bool value)
{
    pr_Activated = value;
}

bool Switch::get_Finished()
{
    return pr_Finished;
}

void Switch::set_Finished(bool value)
{
    pr_Finished = value;
}

Switch::Switch(bool groundReset) : Component(true, false), pr_Activated(false), pr_Finished(false), GroundReset(false)
{
    this->GroundReset = groundReset;
}

void Switch::EntityAdded(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Component::EntityAdded(scene);
    if (Switch::CheckLevelFlag(Monocle::Component::SceneAs<System::SharedPtr<Level> >()))
    {
        this->StartFinished();
    }
}

void Switch::Update()
{
    Monocle::Component::Update();
    if (this->GroundReset && this->get_Activated() && !this->get_Finished())
    {
        System::SharedPtr<Player> entity = Monocle::Component::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        if (entity != nullptr && entity->OnGround(1))
        {
            this->Deactivate();
        }
    }
}

bool Switch::Activate()
{
    if (!this->get_Finished() && !this->get_Activated())
    {
        this->set_Activated(true);
        if (this->OnActivate != nullptr)
        {
            this->OnActivate();
        }
        return Switch::FinishedCheck(Monocle::Component::SceneAs<System::SharedPtr<Level> >());
    }
    return false;
}

void Switch::Deactivate()
{
    if (!this->get_Finished() && this->get_Activated())
    {
        this->set_Activated(false);
        if (this->OnDeactivate != nullptr)
        {
            this->OnDeactivate();
        }
    }
}

void Switch::Finish()
{
    this->set_Finished(true);
    if (this->OnFinish != nullptr)
    {
        this->OnFinish();
    }
}

void Switch::StartFinished()
{
    if (!this->get_Finished())
    {
        this->set_Finished((System::setter_wrap(static_cast<Switch*>(this), &Switch::set_Activated, true)));
        if (this->OnStartFinished != nullptr)
        {
            this->OnStartFinished();
        }
    }
}

bool Switch::Check(System::SharedPtr<Monocle::Scene> scene)
{
    System::SharedPtr<Switch> component = scene->get_Tracker()->GetComponent<System::SharedPtr<Switch> >();
    return component != nullptr && component->get_Finished();
}

// Using statement is translated using System::Details::DisposeGuard class which may store exception and then throw from destructor.
// We block the warnings related as these are false alarms (the exception, if caught, will be re-thrown from the destructor).
#if defined(__MSVC__)
#pragma warning( push )
#pragma warning(disable : 4715)
#pragma warning(disable : 4700)
#pragma warning(disable : 4701)
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wreturn-type"
#endif
bool Switch::FinishedCheck(System::SharedPtr<Level> level)
{
    {
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>::Enumerator> enumerator = System::ExplicitCast<System::Collections::Generic::List<System::SharedPtr<Component>>::Enumerator>(level->get_Tracker()->GetComponents<System::SharedPtr<Switch> >()->GetEnumerator());
        // Clearing resources under 'using' statement
        System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator});
        // ------------------------------------------
        
        try
        {
            while (enumerator->MoveNext())
            {
                if (!(System::ExplicitCast<Celeste::Switch>(enumerator->get_Current()))->get_Activated())
                {
                    return false;
                }
            }
        }
        catch(...)
        {
            __dispose_guard_0.SetCurrentException(std::current_exception());
        }
    }
    
    {
        auto component_enumerator = (level->get_Tracker()->GetComponents<System::SharedPtr<Switch> >())->GetEnumerator();
        while (component_enumerator->MoveNext())
        {
            auto&& component = component_enumerator->get_Current();
            
            (System::ExplicitCast<Celeste::Switch>(component))->Finish();
        }
    }
    return true;
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

bool Switch::CheckLevelFlag(System::SharedPtr<Level> level)
{
    return level->Session->GetFlag(System::String(u"switches_") + level->Session->Level);
}

void Switch::SetLevelFlag(System::SharedPtr<Level> level)
{
    level->Session->SetFlag(System::String(u"switches_") + level->Session->Level, true);
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Switch::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Component::GetSharedMembers(result);
    
    result.Add("Celeste::Switch::OnActivate", this->OnActivate);
    result.Add("Celeste::Switch::OnDeactivate", this->OnDeactivate);
    result.Add("Celeste::Switch::OnFinish", this->OnFinish);
    result.Add("Celeste::Switch::OnStartFinished", this->OnStartFinished);
}
#endif

} // namespace Celeste
