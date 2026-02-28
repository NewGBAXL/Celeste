#include "Monocle/Coroutine.h"

#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/collections/stack.h>
#include <system/collections/ienumerator_ng.h>
#include <cstdint>

#include "Monocle/Engine.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(253955391u, ::Monocle::Coroutine, ThisTypeBaseTypesInfo);

bool Coroutine::get_Finished()
{
    return pr_Finished;
}

void Coroutine::set_Finished(bool value)
{
    pr_Finished = value;
}

Coroutine::Coroutine(System::SharedPtr<System::Collections::IEnumerator> functionCall, bool removeOnComplete /* = true*/)
    : Component(true, false), pr_Finished(false), RemoveOnComplete(true), UseRawDeltaTime(false), waitTimer(0)
    , ended(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->enumerators = System::MakeObject<System::Collections::Generic::Stack<System::SharedPtr<System::Collections::IEnumerator>>>();
    this->enumerators->Push(functionCall);
    this->RemoveOnComplete = removeOnComplete;
}

Coroutine::Coroutine(bool removeOnComplete /* = true*/) : Component(false, false), pr_Finished(false)
    , RemoveOnComplete(true), UseRawDeltaTime(false), waitTimer(0), ended(false)
{
    this->RemoveOnComplete = removeOnComplete;
    this->enumerators = System::MakeObject<System::Collections::Generic::Stack<System::SharedPtr<System::Collections::IEnumerator>>>();
}

void Coroutine::Update()
{
    this->ended = false;
    if (this->waitTimer > 0.f)
    {
        this->waitTimer -= (this->UseRawDeltaTime ? Engine::get_RawDeltaTime() : Engine::get_DeltaTime());
        return;
    }
    if (this->enumerators->get_Count() > 0)
    {
        System::SharedPtr<System::Collections::IEnumerator> enumerator = this->enumerators->Peek();
        if (enumerator->MoveNext() && !this->ended)
        {
            if (System::ObjectExt::Is<int32_t>(enumerator->get_Current()))
            {
                this->waitTimer = (float)(System::ExplicitCast<int32_t>(enumerator->get_Current()));
            }
            if (System::ObjectExt::Is<float>(enumerator->get_Current()))
            {
                this->waitTimer = System::ExplicitCast<float>(enumerator->get_Current());
                return;
            }
            if (System::ObjectExt::Is<System::Collections::IEnumerator>(enumerator->get_Current()))
            {
                this->enumerators->Push(System::AsCast<System::Collections::IEnumerator>(enumerator->get_Current()));
                return;
            }
        }
        else if (!this->ended)
        {
            this->enumerators->Pop();
            if (this->enumerators->get_Count() == 0)
            {
                this->set_Finished(true);
                this->Active = false;
                if (this->RemoveOnComplete)
                {
                    Monocle::Component::RemoveSelf();
                }
            }
        }
    }
}

void Coroutine::Cancel()
{
    this->Active = false;
    this->set_Finished(true);
    this->waitTimer = 0.f;
    this->enumerators->Clear();
    this->ended = true;
}

void Coroutine::Replace(System::SharedPtr<System::Collections::IEnumerator> functionCall)
{
    this->Active = true;
    this->set_Finished(false);
    this->waitTimer = 0.f;
    this->enumerators->Clear();
    this->enumerators->Push(functionCall);
    this->ended = true;
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Coroutine::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Component::GetSharedMembers(result);
    
    result.Add("Monocle::Coroutine::enumerators", this->enumerators);
}
#endif

} // namespace Monocle
