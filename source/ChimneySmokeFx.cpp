#include "ChimneySmokeFx.h"

#include <system/random.h>
#include <system/object_ext.h>
#include <system/math.h>
#include <system/array.h>

#include "ParticleTypes.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/ParticleSystem.h"
#include "Monocle/Engine.h"
#include "Monocle/Calc.h"
#include "Level.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1795389233u, ::Celeste::ChimneySmokeFx, ThisTypeBaseTypesInfo);

void ChimneySmokeFx::Burst(Microsoft::Xna::Framework::Vector2 position, float direction, int32_t count, System::SharedPtr<Monocle::ParticleSystem> system /* = nullptr*/)
{
    Microsoft::Xna::Framework::Vector2 vector = Calc::AngleToVector(direction - 1.5707964f, 2.f);
    vector.X = System::Math::Abs(vector.X);
    vector.Y = System::Math::Abs(vector.Y);
    if (system == nullptr)
    {
        system = (System::AsCast<Celeste::Level>(Engine::get_Scene()))->ParticlesFG;
    }
    for (int32_t i = 0; i < count; i++)
    {
        system->Emit(Calc::Choose(Calc::Random, System::MakeArray<System::SharedPtr<Monocle::ParticleType>>({ParticleTypes::Chimney})), position + Calc::Range(Calc::Random, -vector, vector), direction);
    }
}

} // namespace Celeste
