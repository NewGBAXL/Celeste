#include "BreathingRumbler.h"

#include "Monocle/Engine.h"
#include "Monocle/Calc.h"
#include "Input.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2926368680u, ::Celeste::BreathingRumbler, ThisTypeBaseTypesInfo);

const float BreathingRumbler::MaxRumble = 0.25f;

BreathingRumbler::BreathingRumbler() : Strength(0.2f), currentRumble(0)
{
    this->currentRumble = this->Strength;
}

void BreathingRumbler::Update()
{
    Monocle::Entity::Update();
    this->currentRumble = Calc::Approach(this->currentRumble, this->Strength, 2.f * Engine::get_DeltaTime());
    if (this->currentRumble > 0.f)
    {
        Input::RumbleSpecific(this->currentRumble * 0.25f, 0.05f);
    }
}

BreathingRumbler::~BreathingRumbler()
{
}

} // namespace Celeste
