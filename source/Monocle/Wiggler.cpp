#include "Monocle/Wiggler.h"

#include <system/setters_wrap.h>
#include <system/object.h>
#include <system/collections/stack.h>

#include "Monocle/Entity.h"
#include "Monocle/Engine.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(3171386926u, ::Monocle::Wiggler, ThisTypeBaseTypesInfo);

System::SharedPtr<System::Collections::Generic::Stack<System::SharedPtr<Wiggler>>> Wiggler::cache = System::MakeObject<System::Collections::Generic::Stack<System::SharedPtr<Wiggler>>>();

float Wiggler::get_Counter()
{
    return pr_Counter;
}

void Wiggler::set_Counter(float value)
{
    pr_Counter = value;
}

float Wiggler::get_Value()
{
    return pr_Value;
}

void Wiggler::set_Value(float value)
{
    pr_Value = value;
}

System::SharedPtr<Wiggler> Wiggler::Create(float duration, float frequency, System::Action<float> onChange /* = nullptr*/, bool start /* = false*/, bool removeSelfOnFinish /* = false*/)
{
    System::SharedPtr<Wiggler> wiggler;
    if (Wiggler::cache->get_Count() > 0)
    {
        wiggler = Wiggler::cache->Pop();
    }
    else
    {
        wiggler = Wiggler::MakeObject();
    }
    wiggler->Init(duration, frequency, onChange, start, removeSelfOnFinish);
    return wiggler;
}

Wiggler::Wiggler() : Component(false, false), pr_Counter(0), pr_Value(0), StartZero(false), UseRawDeltaTime(false)
    , sineCounter(0), increment(0), sineAdd(0), removeSelfOnFinish(false)
{
}

MEMBER_FUNCTION_MAKE_OBJECT_DEFINITION(Wiggler, CODEPORTING_ARGS(), CODEPORTING_ARGS());

void Wiggler::Init(float duration, float frequency, System::Action<float> onChange, bool start, bool removeSelfOnFinish)
{
    this->set_Counter((this->sineCounter = 0.f));
    this->UseRawDeltaTime = false;
    this->increment = 1.f / duration;
    this->sineAdd = 6.2831855f * frequency;
    this->onChange = onChange;
    this->removeSelfOnFinish = removeSelfOnFinish;
    if (start)
    {
        this->Start();
        return;
    }
    this->Active = false;
}

void Wiggler::Removed(System::SharedPtr<Monocle::Entity> entity)
{
    Monocle::Component::Removed(entity);
    Wiggler::cache->Push(System::MakeSharedPtr(this));
}

void Wiggler::Start()
{
    this->set_Counter(1.f);
    if (this->StartZero)
    {
        this->sineCounter = 1.5707964f;
        this->set_Value(0.f);
        if (this->onChange != nullptr)
        {
            this->onChange(0.f);
        }
    }
    else
    {
        this->sineCounter = 0.f;
        this->set_Value(1.f);
        if (this->onChange != nullptr)
        {
            this->onChange(1.f);
        }
    }
    this->Active = true;
}

void Wiggler::Start(float duration, float frequency)
{
    this->increment = 1.f / duration;
    this->sineAdd = 6.2831855f * frequency;
    this->Start();
}

void Wiggler::Stop()
{
    this->Active = false;
}

void Wiggler::StopAndClear()
{
    this->Stop();
    this->set_Value(0.f);
}

void Wiggler::Update()
{
    if (this->UseRawDeltaTime)
    {
        this->sineCounter += this->sineAdd * Engine::get_RawDeltaTime();
        System::setter_sub_wrap(static_cast<Wiggler*>(this), &Wiggler::get_Counter, &Wiggler::set_Counter, this->increment * Engine::get_RawDeltaTime());
    }
    else
    {
        this->sineCounter += this->sineAdd * Engine::get_DeltaTime();
        System::setter_sub_wrap(static_cast<Wiggler*>(this), &Wiggler::get_Counter, &Wiggler::set_Counter, this->increment * Engine::get_DeltaTime());
    }
    if (this->get_Counter() <= 0.f)
    {
        this->set_Counter(0.f);
        this->Active = false;
        if (this->removeSelfOnFinish)
        {
            Monocle::Component::RemoveSelf();
        }
    }
    this->set_Value((float)System::Math::Cos((double)this->sineCounter) * this->get_Counter());
    if (this->onChange != nullptr)
    {
        this->onChange(this->get_Value());
    }
}

Wiggler::~Wiggler()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Wiggler::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Component::GetSharedMembers(result);
    
    result.Add("Monocle::Wiggler::onChange", this->onChange);
}
#endif

} // namespace Monocle
