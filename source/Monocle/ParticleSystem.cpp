#include "Monocle/ParticleSystem.h"

#include <system/scope_guard.h>
#include <system/random.h>

#include "Monocle/ParticleType.h"
#include "Monocle/Calc.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(220154222u, ::Monocle::ParticleSystem, ThisTypeBaseTypesInfo);

ParticleSystem::ParticleSystem(int32_t depth, int32_t maxParticles) : nextSlot(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->particles = System::MakeArray<Monocle::Particle>(maxParticles);
    Monocle::Entity::set_Depth(depth);
}

void ParticleSystem::Clear()
{
    for (int32_t i = 0; i < this->particles->get_Length(); i++)
    {
        this->particles[i].Active = false;
    }
}

void ParticleSystem::ClearRect(Microsoft::Xna::Framework::Rectangle rect, bool inside)
{
    for (int32_t i = 0; i < this->particles->get_Length(); i++)
    {
        Microsoft::Xna::Framework::Vector2 position = this->particles[i].Position;
        if ((position.X > (float)rect.get_Left() && position.Y > (float)rect.get_Top() && position.X < (float)rect.get_Right() && position.Y < (float)rect.get_Bottom()) == inside)
        {
            this->particles[i].Active = false;
        }
    }
}

void ParticleSystem::Update()
{
    for (int32_t i = 0; i < this->particles->get_Length(); i++)
    {
        if (this->particles[i].Active)
        {
            this->particles[i].Update(nullptr);
        }
    }
}

void ParticleSystem::Render()
{
    for (Particle particle : this->particles)
    {
        if (particle.Active)
        {
            particle.Render();
        }
    }
    
}

void ParticleSystem::Render(float alpha)
{
    for (Particle particle : this->particles)
    {
        if (particle.Active)
        {
            particle.Render(alpha);
        }
    }
    
}

void ParticleSystem::Simulate(float duration, float interval, System::Action<System::SharedPtr<ParticleSystem>> emitter)
{
    float num = 0.016f;
    for (float num2 = 0.f; num2 < duration; num2 += num)
    {
        if ((int32_t)((num2 - num) / interval) < (int32_t)(num2 / interval))
        {
            emitter(System::MakeSharedPtr(this));
        }
        for (int32_t i = 0; i < this->particles->get_Length(); i++)
        {
            if (this->particles[i].Active)
            {
                this->particles[i].Update(System::Nullable<float>(num));
            }
        }
    }
}

void ParticleSystem::Add(Particle particle)
{
    this->particles[this->nextSlot] = particle;
    this->nextSlot = (this->nextSlot + 1) % this->particles->get_Length();
}

void ParticleSystem::Emit(System::SharedPtr<ParticleType> type, Microsoft::Xna::Framework::Vector2 position)
{
    type->Create(System::Ref(this->particles[this->nextSlot]), position);
    this->nextSlot = (this->nextSlot + 1) % this->particles->get_Length();
}

void ParticleSystem::Emit(System::SharedPtr<ParticleType> type, Microsoft::Xna::Framework::Vector2 position, float direction)
{
    type->Create(System::Ref(this->particles[this->nextSlot]), position, direction);
    this->nextSlot = (this->nextSlot + 1) % this->particles->get_Length();
}

void ParticleSystem::Emit(System::SharedPtr<ParticleType> type, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color)
{
    type->Create(System::Ref(this->particles[this->nextSlot]), position, color);
    this->nextSlot = (this->nextSlot + 1) % this->particles->get_Length();
}

void ParticleSystem::Emit(System::SharedPtr<ParticleType> type, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, float direction)
{
    type->Create(System::Ref(this->particles[this->nextSlot]), position, color, direction);
    this->nextSlot = (this->nextSlot + 1) % this->particles->get_Length();
}

void ParticleSystem::Emit(System::SharedPtr<ParticleType> type, int32_t amount, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 positionRange)
{
    for (int32_t i = 0; i < amount; i++)
    {
        this->Emit(type, Calc::Range(Calc::Random, position - positionRange, position + positionRange));
    }
}

void ParticleSystem::Emit(System::SharedPtr<ParticleType> type, int32_t amount, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 positionRange, float direction)
{
    for (int32_t i = 0; i < amount; i++)
    {
        this->Emit(type, Calc::Range(Calc::Random, position - positionRange, position + positionRange), direction);
    }
}

void ParticleSystem::Emit(System::SharedPtr<ParticleType> type, int32_t amount, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 positionRange, Microsoft::Xna::Framework::Color color)
{
    for (int32_t i = 0; i < amount; i++)
    {
        this->Emit(type, Calc::Range(Calc::Random, position - positionRange, position + positionRange), color);
    }
}

void ParticleSystem::Emit(System::SharedPtr<ParticleType> type, int32_t amount, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 positionRange, Microsoft::Xna::Framework::Color color, float direction)
{
    for (int32_t i = 0; i < amount; i++)
    {
        this->Emit(type, Calc::Range(Calc::Random, position - positionRange, position + positionRange), color, direction);
    }
}

void ParticleSystem::Emit(System::SharedPtr<ParticleType> type, System::SharedPtr<Entity> track, int32_t amount, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 positionRange, float direction)
{
    for (int32_t i = 0; i < amount; i++)
    {
        type->Create(System::Ref(this->particles[this->nextSlot]), track, Calc::Range(Calc::Random, position - positionRange, position + positionRange), direction, type->Color);
        this->nextSlot = (this->nextSlot + 1) % this->particles->get_Length();
    }
}

ParticleSystem::~ParticleSystem()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void ParticleSystem::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Entity::GetSharedMembers(result);
    
    result.Add("Monocle::ParticleSystem::particles", this->particles);
}
#endif

} // namespace Monocle
