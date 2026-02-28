#include "Monocle/CoroutineHolder.h"

#include <system/scope_guard.h>
#include <system/collections/stack.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator_ng.h>
#include <system/collections/ienumerator.h>
#include <system/collections/hashset.h>

namespace Monocle {

RTTI_INFO_IMPL_HASH(536665431u, ::Monocle::CoroutineHolder::CoroutineData, ThisTypeBaseTypesInfo);

CoroutineHolder::CoroutineData::CoroutineData(int32_t id, System::SharedPtr<System::Collections::IEnumerator> functionCall)
    : ID(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->ID = id;
    this->Data = System::MakeObject<System::Collections::Generic::Stack<System::SharedPtr<System::Collections::IEnumerator>>>();
    this->Data->Push(functionCall);
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CoroutineHolder::CoroutineData::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Monocle::CoroutineHolder::CoroutineData::Data", this->Data);
}
#endif


RTTI_INFO_IMPL_HASH(2412511787u, ::Monocle::CoroutineHolder, ThisTypeBaseTypesInfo);

CoroutineHolder::CoroutineHolder() : Component(true, false), nextID(0), isRunning(false)
{
    this->coroutineList = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<CoroutineHolder::CoroutineData>>>();
    this->toRemove = System::MakeObject<System::Collections::Generic::HashSet<System::SharedPtr<CoroutineHolder::CoroutineData>>>();
}

void CoroutineHolder::Update()
{
    this->isRunning = true;
    for (int32_t i = 0; i < this->coroutineList->get_Count(); i++)
    {
        System::SharedPtr<System::Collections::IEnumerator> enumerator = this->coroutineList->idx_get(i)->Data->Peek();
        if (enumerator->MoveNext())
        {
            if (System::ObjectExt::Is<System::Collections::IEnumerator>(enumerator->get_Current()))
            {
                this->coroutineList->idx_get(i)->Data->Push(System::AsCast<System::Collections::IEnumerator>(enumerator->get_Current()));
            }
        }
        else
        {
            this->coroutineList->idx_get(i)->Data->Pop();
            if (this->coroutineList->idx_get(i)->Data->get_Count() == 0)
            {
                this->toRemove->TryAdd(this->coroutineList->idx_get(i));
            }
        }
    }
    this->isRunning = false;
    if (this->toRemove->get_Count() > 0)
    {
        
        {
            auto item_enumerator = (this->toRemove)->GetEnumerator();
            while (item_enumerator->MoveNext())
            {
                auto&& item = item_enumerator->get_Current();
                
                this->coroutineList->Remove(item);
            }
        }
        this->toRemove->Clear();
    }
}

void CoroutineHolder::EndCoroutine(int32_t id)
{
    auto coroutineData_enumerator = (this->coroutineList)->GetEnumerator();
    while (coroutineData_enumerator->MoveNext())
    {
        auto&& coroutineData = coroutineData_enumerator->get_Current();
        
        if (coroutineData->ID == id)
        {
            if (this->isRunning)
            {
                this->toRemove->TryAdd(coroutineData);
                break;
            }
            this->coroutineList->Remove(coroutineData);
            break;
        }
    }
}

int32_t CoroutineHolder::StartCoroutine(System::SharedPtr<System::Collections::IEnumerator> functionCall)
{
    int32_t num = this->nextID;
    this->nextID = num + 1;
    System::SharedPtr<CoroutineHolder::CoroutineData> coroutineData = System::MakeObject<CoroutineHolder::CoroutineData>(num, functionCall);
    this->coroutineList->Add(coroutineData);
    return coroutineData->ID;
}

System::SharedPtr<System::Collections::IEnumerator> CoroutineHolder::WaitForFrames(int32_t frames)
{
    int32_t num;
    for (int32_t i = 0; i < frames; i = num + 1)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0;
        
        num = i;
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CoroutineHolder::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Component::GetSharedMembers(result);
    
    result.Add("Monocle::CoroutineHolder::coroutineList", this->coroutineList);
    result.Add("Monocle::CoroutineHolder::toRemove", this->toRemove);
}
#endif

} // namespace Monocle
