#include "Monocle/StateMachine.h"

#include <system/string_extra.h>
#include <system/scope_guard.h>

#include "Monocle/Scene.h"
#include "Monocle/Entity.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(2212325967u, ::Monocle::StateMachine, ThisTypeBaseTypesInfo);

int32_t StateMachine::get_PreviousState()
{
    return pr_PreviousState;
}

void StateMachine::set_PreviousState(int32_t value)
{
    pr_PreviousState = value;
}

int32_t StateMachine::get_State()
{
    return this->state;
}

void StateMachine::set_State(int32_t value)
{
    if (!this->Locked && this->state != value)
    {
        if (this->Log)
        {
            Calc::Log(System::MakeArray<System::SharedPtr<System::Object>>({System::ExplicitCast<System::Object>(System::StringExtra::Concat(System::MakeArray<System::SharedPtr<System::Object>>({System::ExplicitCast<System::Object>(u"Enter State "), System::ExplicitCast<System::Object>(value), System::ExplicitCast<System::Object>(u" (leaving "), System::ExplicitCast<System::Object>(this->state), System::ExplicitCast<System::Object>(u")")})))}));
        }
        this->ChangedStates = true;
        this->set_PreviousState(this->state);
        this->state = value;
        if (this->get_PreviousState() != -1 && this->ends[this->get_PreviousState()] != nullptr)
        {
            if (this->Log)
            {
                Calc::Log(System::MakeArray<System::SharedPtr<System::Object>>({System::ExplicitCast<System::Object>(System::String(u"Calling End ") + this->get_PreviousState())}));
            }
            this->ends[this->get_PreviousState()]();
        }
        if (this->begins[this->state] != nullptr)
        {
            if (this->Log)
            {
                Calc::Log(System::MakeArray<System::SharedPtr<System::Object>>({System::ExplicitCast<System::Object>(System::String(u"Calling Begin ") + this->state)}));
            }
            this->begins[this->state]();
        }
        if (this->coroutines[this->state] != nullptr)
        {
            if (this->Log)
            {
                Calc::Log(System::MakeArray<System::SharedPtr<System::Object>>({System::ExplicitCast<System::Object>(System::String(u"Starting Coroutine ") + this->state)}));
            }
            this->currentCoroutine->Replace(this->coroutines[this->state]());
            return;
        }
        this->currentCoroutine->Cancel();
    }
}

StateMachine::StateMachine(int32_t maxStates /* = 10*/) : Component(true, false), pr_PreviousState(0)
    , ChangedStates(false), Log(false), Locked(false), state(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->set_PreviousState((this->state = -1));
    this->begins = System::MakeArray<System::Action<>>(maxStates);
    this->updates = System::MakeArray<System::Func<int32_t>>(maxStates);
    this->ends = System::MakeArray<System::Action<>>(maxStates);
    this->coroutines = System::MakeArray<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>(maxStates);
    this->currentCoroutine = System::MakeObject<Coroutine>(true);
    this->currentCoroutine->RemoveOnComplete = false;
}

void StateMachine::Added(System::SharedPtr<Monocle::Entity> entity)
{
    Monocle::Component::Added(entity);
    if (Monocle::Component::get_Entity()->get_Scene() != nullptr && this->state == -1)
    {
        this->set_State(0);
    }
}

void StateMachine::EntityAdded(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Component::EntityAdded(scene);
    if (this->state == -1)
    {
        this->set_State(0);
    }
}

void StateMachine::ForceState(int32_t toState)
{
    if (this->state != toState)
    {
        this->set_State(toState);
        return;
    }
    if (this->Log)
    {
        Calc::Log(System::MakeArray<System::SharedPtr<System::Object>>({System::ExplicitCast<System::Object>(System::StringExtra::Concat(System::MakeArray<System::SharedPtr<System::Object>>({System::ExplicitCast<System::Object>(u"Enter State "), System::ExplicitCast<System::Object>(toState), System::ExplicitCast<System::Object>(u" (leaving "), System::ExplicitCast<System::Object>(this->state), System::ExplicitCast<System::Object>(u")")})))}));
    }
    this->ChangedStates = true;
    this->set_PreviousState(this->state);
    this->state = toState;
    if (this->get_PreviousState() != -1 && this->ends[this->get_PreviousState()] != nullptr)
    {
        if (this->Log)
        {
            Calc::Log(System::MakeArray<System::SharedPtr<System::Object>>({System::ExplicitCast<System::Object>(System::String(u"Calling End ") + this->state)}));
        }
        this->ends[this->get_PreviousState()]();
    }
    if (this->begins[this->state] != nullptr)
    {
        if (this->Log)
        {
            Calc::Log(System::MakeArray<System::SharedPtr<System::Object>>({System::ExplicitCast<System::Object>(System::String(u"Calling Begin ") + this->state)}));
        }
        this->begins[this->state]();
    }
    if (this->coroutines[this->state] != nullptr)
    {
        if (this->Log)
        {
            Calc::Log(System::MakeArray<System::SharedPtr<System::Object>>({System::ExplicitCast<System::Object>(System::String(u"Starting Coroutine ") + this->state)}));
        }
        this->currentCoroutine->Replace(this->coroutines[this->state]());
        return;
    }
    this->currentCoroutine->Cancel();
}

void StateMachine::SetCallbacks(int32_t state, System::Func<int32_t> onUpdate, System::Func<System::SharedPtr<System::Collections::IEnumerator>> coroutine /* = nullptr*/, System::Action<> begin /* = nullptr*/, System::Action<> end /* = nullptr*/)
{
    this->updates[state] = static_cast<System::Func<int32_t>>(onUpdate);
    this->begins[state] = begin;
    this->ends[state] = end;
    this->coroutines[state] = static_cast<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>(coroutine);
}

void StateMachine::ReflectState(System::SharedPtr<Monocle::Entity> from, int32_t index, System::String name)
{
    this->updates[index] = static_cast<System::Func<int32_t>>(System::ExplicitCast<System::Func<int32_t>>(Calc::GetMethod<System::Func<int32_t> >(from, name + u"Update")));
    this->begins[index] = System::ExplicitCast<System::Action<>>(Calc::GetMethod<System::Action<> >(from, name + u"Begin"));
    this->ends[index] = System::ExplicitCast<System::Action<>>(Calc::GetMethod<System::Action<> >(from, name + u"End"));
    this->coroutines[index] = static_cast<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>(System::ExplicitCast<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>(Calc::GetMethod<System::Func<System::SharedPtr<System::Collections::IEnumerator>> >(from, name + u"Coroutine")));
}

void StateMachine::Update()
{
    this->ChangedStates = false;
    if (this->updates[this->state] != nullptr)
    {
        this->set_State(this->updates[this->state]());
    }
    if (this->currentCoroutine->Active)
    {
        this->currentCoroutine->Update();
        if (!this->ChangedStates && this->Log && this->currentCoroutine->get_Finished())
        {
            Calc::Log(System::MakeArray<System::SharedPtr<System::Object>>({System::ExplicitCast<System::Object>(System::String(u"Finished Coroutine ") + this->state)}));
        }
    }
}

int32_t StateMachine::to_Int32(System::SharedPtr<StateMachine> s)
{
    return s->state;
}

void StateMachine::LogAllStates()
{
    for (int32_t i = 0; i < this->updates->get_Length(); i++)
    {
        this->LogState(i);
    }
}

void StateMachine::LogState(int32_t index)
{
    Calc::Log(System::MakeArray<System::SharedPtr<System::Object>>({System::ExplicitCast<System::Object>(System::StringExtra::Concat(System::MakeArray<System::SharedPtr<System::Object>>({System::ExplicitCast<System::Object>(u"State "), System::ExplicitCast<System::Object>(index), System::ExplicitCast<System::Object>(u": "), System::ExplicitCast<System::Object>((this->updates[index] != nullptr) ? System::String(u"U") : System::String(u"")), System::ExplicitCast<System::Object>((this->begins[index] != nullptr) ? System::String(u"B") : System::String(u"")), System::ExplicitCast<System::Object>((this->ends[index] != nullptr) ? System::String(u"E") : System::String(u"")), System::ExplicitCast<System::Object>((this->coroutines[index] != nullptr) ? System::String(u"C") : System::String(u""))})))}));
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void StateMachine::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Component::GetSharedMembers(result);
    
    result.Add("Monocle::StateMachine::begins", this->begins);
    result.Add("Monocle::StateMachine::updates", this->updates);
    result.Add("Monocle::StateMachine::ends", this->ends);
    result.Add("Monocle::StateMachine::coroutines", this->coroutines);
    result.Add("Monocle::StateMachine::currentCoroutine", this->currentCoroutine);
}
#endif

} // namespace Monocle
