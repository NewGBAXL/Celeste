#include "Dust.h"

#include <system/random.h>
#include <system/object_ext.h>
#include <system/math.h>

#include "ParticleTypes.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/Engine.h"
#include "Monocle/Calc.h"
#include "Level.h"


using namespace Monocle;
namespace Celeste {

void Dust::Burst(Microsoft::Xna::Framework::Vector2 position, float direction, int32_t count /* = 1*/, System::SharedPtr<Monocle::ParticleType> particleType /* = nullptr*/)
{
    if (particleType == nullptr)
    {
        particleType = ParticleTypes::Dust;
    }
    Microsoft::Xna::Framework::Vector2 vector = Calc::AngleToVector(direction - 1.5707964f, 4.f);
    vector.X = System::Math::Abs(vector.X);
    vector.Y = System::Math::Abs(vector.Y);
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Engine::get_Scene());
    for (int32_t i = 0; i < count; i++)
    {
        level->Particles->Emit(particleType, position + Calc::Range(Calc::Random, -vector, vector), direction);
    }
}

void Dust::BurstFG(Microsoft::Xna::Framework::Vector2 position, float direction, int32_t count /* = 1*/, float range /* = 4.f*/, System::SharedPtr<Monocle::ParticleType> particleType /* = nullptr*/)
{
    if (particleType == nullptr)
    {
        particleType = ParticleTypes::Dust;
    }
    Microsoft::Xna::Framework::Vector2 vector = Calc::AngleToVector(direction - 1.5707964f, range);
    vector.X = System::Math::Abs(vector.X);
    vector.Y = System::Math::Abs(vector.Y);
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Engine::get_Scene());
    for (int32_t i = 0; i < count; i++)
    {
        level->ParticlesFG->Emit(particleType, position + Calc::Range(Calc::Random, -vector, vector), direction);
    }
}

} // namespace Celeste
