#include "Monocle/ParticleEmitter.h"

#include <system/random.h>

#include "Monocle/ParticleType.h"
#include "Monocle/ParticleSystem.h"
#include "Monocle/Particle.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Calc.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(601008399u, ::Monocle::ParticleEmitter, ThisTypeBaseTypesInfo);

ParticleEmitter::ParticleEmitter(System::SharedPtr<ParticleSystem> system, System::SharedPtr<ParticleType> type, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 range, int32_t amount, float interval)
    : Component(true, false), Interval(0), Amount(0), timer(0)
{
    this->System = system;
    this->Type = type;
    this->Position = position;
    this->Range = range;
    this->Amount = amount;
    this->Interval = interval;
}

ParticleEmitter::ParticleEmitter(System::SharedPtr<ParticleSystem> system, System::SharedPtr<ParticleType> type, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 range, float direction, int32_t amount, float interval)
    : ParticleEmitter(system, type, position, range, amount, interval)
{
    this->Direction = System::Nullable<float>(direction);
}

ParticleEmitter::ParticleEmitter(System::SharedPtr<ParticleSystem> system, System::SharedPtr<ParticleType> type, System::SharedPtr<Monocle::Entity> track, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 range, float direction, int32_t amount, float interval)
    : ParticleEmitter(system, type, position, range, amount, interval)
{
    this->Direction = System::Nullable<float>(direction);
    this->Track = track;
}

void ParticleEmitter::SimulateCycle()
{
    this->Simulate(this->Type->LifeMax);
}

void ParticleEmitter::Simulate(float duration)
{
    float num = duration / this->Interval;
    int32_t num2 = 0;
    while ((float)num2 < num)
    {
        for (int32_t i = 0; i < this->Amount; i++)
        {
            Particle particle = System::Default<Particle>();
            Microsoft::Xna::Framework::Vector2 position = Monocle::Component::get_Entity()->Position + this->Position + Calc::Range(Calc::Random, -this->Range, this->Range);
            if (this->Direction != nullptr)
            {
                particle = this->Type->Create(System::Ref(particle), position, this->Direction.get_Value());
            }
            else
            {
                particle = this->Type->Create(System::Ref(particle), position);
            }
            particle.Track = this->Track;
            float duration2 = duration - this->Interval * (float)num2;
            if (particle.SimulateFor(duration2))
            {
                this->System->Add(particle);
            }
        }
        num2++;
    }
}

void ParticleEmitter::Emit()
{
    if (this->Direction != nullptr)
    {
        this->System->Emit(this->Type, this->Amount, Monocle::Component::get_Entity()->Position + this->Position, this->Range, this->Direction.get_Value());
        return;
    }
    this->System->Emit(this->Type, this->Amount, Monocle::Component::get_Entity()->Position + this->Position, this->Range);
}

void ParticleEmitter::Update()
{
    this->timer -= Engine::get_DeltaTime();
    if (this->timer <= 0.f)
    {
        this->timer = this->Interval;
        this->Emit();
    }
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void ParticleEmitter::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Component::GetSharedMembers(result);
    
    result.Add("Monocle::ParticleEmitter::System", this->System);
    result.Add("Monocle::ParticleEmitter::Type", this->Type);
    result.Add("Monocle::ParticleEmitter::Track", this->Track);
    result.Add("Monocle::ParticleEmitter::Position", this->Position);
    result.Add("Monocle::ParticleEmitter::Range", this->Range);
    result.Add("Monocle::ParticleEmitter::Direction", this->Direction);
}
#endif

} // namespace Monocle
