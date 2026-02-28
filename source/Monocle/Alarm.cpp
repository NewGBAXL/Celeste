#include "Monocle/Alarm.h"

#include <system/setters_wrap.h>
#include <system/object.h>
#include <system/collections/stack.h>
#include <cstdint>

#include "Monocle/Entity.h"
#include "Monocle/Engine.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(3538942776u, ::Monocle::Alarm, ThisTypeBaseTypesInfo);

System::SharedPtr<System::Collections::Generic::Stack<System::SharedPtr<Alarm>>> Alarm::cached = System::MakeObject<System::Collections::Generic::Stack<System::SharedPtr<Alarm>>>();

Alarm::AlarmMode Alarm::get_Mode()
{
    return pr_Mode;
}

void Alarm::set_Mode(Alarm::AlarmMode value)
{
    pr_Mode = value;
}

float Alarm::get_Duration()
{
    return pr_Duration;
}

void Alarm::set_Duration(float value)
{
    pr_Duration = value;
}

float Alarm::get_TimeLeft()
{
    return pr_TimeLeft;
}

void Alarm::set_TimeLeft(float value)
{
    pr_TimeLeft = value;
}

System::SharedPtr<Alarm> Alarm::Create(Alarm::AlarmMode mode, System::Action<> onComplete, float duration /* = 1.f*/, bool start /* = false*/)
{
    System::SharedPtr<Alarm> alarm;
    if (Alarm::cached->get_Count() == 0)
    {
        alarm = Alarm::MakeObject();
    }
    else
    {
        alarm = Alarm::cached->Pop();
    }
    alarm->Init(mode, onComplete, duration, start);
    return alarm;
}

System::SharedPtr<Alarm> Alarm::Set(System::SharedPtr<Monocle::Entity> entity, float duration, System::Action<> onComplete, Alarm::AlarmMode alarmMode /* = Monocle::Alarm::AlarmMode::Oneshot*/)
{
    System::SharedPtr<Alarm> alarm = Alarm::Create(alarmMode, onComplete, duration, true);
    entity->Add(alarm);
    return alarm;
}

Alarm::Alarm() : Component(false, false), pr_Mode(((Monocle::Alarm::AlarmMode)0)), pr_Duration(0), pr_TimeLeft(0)
{
}

MEMBER_FUNCTION_MAKE_OBJECT_DEFINITION(Alarm, CODEPORTING_ARGS(), CODEPORTING_ARGS());

void Alarm::Init(Alarm::AlarmMode mode, System::Action<> onComplete, float duration /* = 1.f*/, bool start /* = false*/)
{
    this->set_Mode(mode);
    this->set_Duration(duration);
    this->OnComplete = onComplete;
    this->Active = false;
    this->set_TimeLeft(0.f);
    if (start)
    {
        this->Start();
    }
}

void Alarm::Update()
{
    System::setter_sub_wrap(static_cast<Alarm*>(this), &Alarm::get_TimeLeft, &Alarm::set_TimeLeft, Engine::get_DeltaTime());
    if (this->get_TimeLeft() <= 0.f)
    {
        this->set_TimeLeft(0.f);
        if (this->OnComplete != nullptr)
        {
            this->OnComplete();
        }
        if (this->get_Mode() == Monocle::Alarm::AlarmMode::Looping)
        {
            this->Start();
            return;
        }
        if (this->get_Mode() == Monocle::Alarm::AlarmMode::Oneshot)
        {
            Monocle::Component::RemoveSelf();
            return;
        }
        if (this->get_TimeLeft() <= 0.f)
        {
            this->Active = false;
        }
    }
}

void Alarm::Removed(System::SharedPtr<Monocle::Entity> entity)
{
    Monocle::Component::Removed(entity);
    Alarm::cached->Push(System::MakeSharedPtr(this));
}

void Alarm::Start()
{
    this->Active = true;
    this->set_TimeLeft(this->get_Duration());
}

void Alarm::Start(float duration)
{
    this->set_Duration(duration);
    this->Start();
}

void Alarm::Stop()
{
    this->Active = false;
}

Alarm::~Alarm()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Alarm::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Component::GetSharedMembers(result);
    
    result.Add("Monocle::Alarm::OnComplete", this->OnComplete);
    result.Add("Monocle::Alarm::pr_Mode", this->pr_Mode);
}
#endif

} // namespace Monocle
