#include "Monocle/Shaker.h"

#include <system/random.h>
#include <system/object.h>

#include "Monocle/Scene.h"
#include "Monocle/Engine.h"
#include "Monocle/Calc.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(1614397221u, ::Monocle::Shaker, ThisTypeBaseTypesInfo);

bool Shaker::get_On()
{
    return this->on;
}

void Shaker::set_On(bool value)
{
    this->on = value;
    if (!this->on)
    {
        this->Timer = 0.f;
        if (this->Value != Microsoft::Xna::Framework::Vector2::get_Zero())
        {
            this->Value = Microsoft::Xna::Framework::Vector2::get_Zero();
            if (this->OnShake != nullptr)
            {
                this->OnShake(Microsoft::Xna::Framework::Vector2::get_Zero());
            }
        }
    }
}

Shaker::Shaker(bool on /* = true*/, System::Action<Microsoft::Xna::Framework::Vector2> onShake /* = nullptr*/)
    : Component(true, false), Interval(0.05f), Timer(0), RemoveOnFinish(false), on(false)
{
    this->on = on;
    this->OnShake = onShake;
}

Shaker::Shaker(float time, bool removeOnFinish, System::Action<Microsoft::Xna::Framework::Vector2> onShake /* = nullptr*/)
    : Shaker(true, onShake)
{
    this->Timer = time;
    this->RemoveOnFinish = removeOnFinish;
}

System::SharedPtr<Shaker> Shaker::ShakeFor(float seconds, bool removeOnFinish)
{
    this->on = true;
    this->Timer = seconds;
    this->RemoveOnFinish = removeOnFinish;
    return System::MakeSharedPtr(this);
}

void Shaker::Update()
{
    if (this->on && this->Timer > 0.f)
    {
        this->Timer -= Engine::get_DeltaTime();
        if (this->Timer <= 0.f)
        {
            this->on = false;
            this->Value = Microsoft::Xna::Framework::Vector2::get_Zero();
            if (this->OnShake != nullptr)
            {
                this->OnShake(Microsoft::Xna::Framework::Vector2::get_Zero());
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
        this->Value = Calc::ShakeVector(Calc::Random);
        if (this->OnShake != nullptr)
        {
            this->OnShake(this->Value);
        }
    }
}

Shaker::~Shaker()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Shaker::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Component::GetSharedMembers(result);
    
    result.Add("Monocle::Shaker::Value", this->Value);
    result.Add("Monocle::Shaker::OnShake", this->OnShake);
}
#endif

} // namespace Monocle
