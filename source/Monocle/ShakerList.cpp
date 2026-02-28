#include "Monocle/ShakerList.h"

#include <system/random.h>

#include "Monocle/Scene.h"
#include "Monocle/Engine.h"
#include "Monocle/Calc.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(3077696387u, ::Monocle::ShakerList, ThisTypeBaseTypesInfo);

bool ShakerList::get_On()
{
    return this->on;
}

void ShakerList::set_On(bool value)
{
    this->on = value;
    if (!this->on)
    {
        this->Timer = 0.f;
        if (this->Values[0] != Microsoft::Xna::Framework::Vector2::get_Zero())
        {
            for (int32_t i = 0; i < this->Values->get_Length(); i++)
            {
                this->Values[i] = Microsoft::Xna::Framework::Vector2::get_Zero();
            }
            if (this->OnShake != nullptr)
            {
                this->OnShake(this->Values);
            }
        }
    }
}

ShakerList::ShakerList(int32_t length, bool on /* = true*/, System::Action<System::ArrayPtr<Microsoft::Xna::Framework::Vector2>> onShake /* = nullptr*/)
    : Component(true, false), Interval(0.05f), Timer(0), RemoveOnFinish(false), on(false)
{
    this->Values = System::MakeArray<Microsoft::Xna::Framework::Vector2>(length);
    this->on = on;
    this->OnShake = onShake;
}

ShakerList::ShakerList(int32_t length, float time, bool removeOnFinish, System::Action<System::ArrayPtr<Microsoft::Xna::Framework::Vector2>> onShake /* = nullptr*/)
    : ShakerList(length, true, onShake)
{
    this->Timer = time;
    this->RemoveOnFinish = removeOnFinish;
}

System::SharedPtr<ShakerList> ShakerList::ShakeFor(float seconds, bool removeOnFinish)
{
    this->on = true;
    this->Timer = seconds;
    this->RemoveOnFinish = removeOnFinish;
    return System::MakeSharedPtr(this);
}

void ShakerList::Update()
{
    if (this->on && this->Timer > 0.f)
    {
        this->Timer -= Engine::get_DeltaTime();
        if (this->Timer <= 0.f)
        {
            this->on = false;
            for (int32_t i = 0; i < this->Values->get_Length(); i++)
            {
                this->Values[i] = Microsoft::Xna::Framework::Vector2::get_Zero();
            }
            if (this->OnShake != nullptr)
            {
                this->OnShake(this->Values);
            }
            if (this->RemoveOnFinish)
            {
                Monocle::Component::RemoveSelf();
            }
            return;
        }
    }
    if (this->on && Monocle::Component::get_Scene()->OnInterval(this->Interval))
    {
        for (int32_t j = 0; j < this->Values->get_Length(); j++)
        {
            this->Values[j] = Calc::ShakeVector(Calc::Random);
        }
        if (this->OnShake != nullptr)
        {
            this->OnShake(this->Values);
        }
    }
}

ShakerList::~ShakerList()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void ShakerList::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Component::GetSharedMembers(result);
    
    result.Add("Monocle::ShakerList::Values", this->Values);
    result.Add("Monocle::ShakerList::OnShake", this->OnShake);
}
#endif

} // namespace Monocle
