#include "Monocle/SineWave.h"

#include <system/setters_wrap.h>
#include <system/scope_guard.h>
#include <system/random.h>
#include <system/object.h>

#include "Monocle/Engine.h"
#include "Monocle/Calc.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(3206270143u, ::Monocle::SineWave, ThisTypeBaseTypesInfo);

float SineWave::get_Value()
{
    return pr_Value;
}

void SineWave::set_Value(float value)
{
    pr_Value = value;
}

float SineWave::get_ValueOverTwo()
{
    return pr_ValueOverTwo;
}

void SineWave::set_ValueOverTwo(float value)
{
    pr_ValueOverTwo = value;
}

float SineWave::get_TwoValue()
{
    return pr_TwoValue;
}

void SineWave::set_TwoValue(float value)
{
    pr_TwoValue = value;
}

float SineWave::get_Counter()
{
    return this->counter;
}

void SineWave::set_Counter(float value)
{
    this->counter = System::Math::Modulus((value + 25.132742f),25.132742f);
    this->set_Value((float)System::Math::Sin((double)this->counter));
    this->set_ValueOverTwo((float)System::Math::Sin((double)(this->counter / 2.f)));
    this->set_TwoValue((float)System::Math::Sin((double)(this->counter * 2.f)));
}

SineWave::SineWave() : Component(true, false), pr_Value(0), pr_ValueOverTwo(0), pr_TwoValue(0), Frequency(1.f)
    , Rate(1.f), UseRawDeltaTime(false), counter(0)
{
}

SineWave::SineWave(float frequency, float offset /* = 0.f*/) : SineWave()
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Frequency = frequency;
    this->set_Counter(offset);
}

void SineWave::Update()
{
    System::setter_add_wrap(static_cast<SineWave*>(this), &SineWave::get_Counter, &SineWave::set_Counter, 6.2831855f * this->Frequency * this->Rate * (this->UseRawDeltaTime ? Engine::get_RawDeltaTime() : Engine::get_DeltaTime()));
    if (this->OnUpdate != nullptr)
    {
        this->OnUpdate(this->get_Value());
    }
}

float SineWave::ValueOffset(float offset)
{
    return (float)System::Math::Sin((double)(this->counter + offset));
}

System::SharedPtr<SineWave> SineWave::Randomize()
{
    this->set_Counter(Calc::NextFloat(Calc::Random) * 6.2831855f * 2.f);
    return System::MakeSharedPtr(this);
}

void SineWave::Reset()
{
    this->set_Counter(0.f);
}

void SineWave::StartUp()
{
    this->set_Counter(1.5707964f);
}

void SineWave::StartDown()
{
    this->set_Counter(4.712389f);
}

SineWave::~SineWave()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void SineWave::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Component::GetSharedMembers(result);
    
    result.Add("Monocle::SineWave::OnUpdate", this->OnUpdate);
}
#endif

} // namespace Monocle
