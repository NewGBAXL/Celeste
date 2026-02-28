#include "DisperseImage.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/math.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator.h>
#include <cstdint>

#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Calc.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1192475095u, ::Celeste::DisperseImage::Particle, ThisTypeBaseTypesInfo);

DisperseImage::Particle::Particle() : Speed(0), Sin(0), Alpha(0), Percent(0), Duration(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void DisperseImage::Particle::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::DisperseImage::Particle::Position", this->Position);
    result.Add("Celeste::DisperseImage::Particle::Direction", this->Direction);
    result.Add("Celeste::DisperseImage::Particle::Image", this->Image);
}
#endif


RTTI_INFO_IMPL_HASH(2887534737u, ::Celeste::DisperseImage, ThisTypeBaseTypesInfo);

DisperseImage::DisperseImage(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 direction, Microsoft::Xna::Framework::Vector2 origin, Microsoft::Xna::Framework::Vector2 scale, System::SharedPtr<Monocle::MTexture> texture)
    : particles(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<DisperseImage::Particle>>>())
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Position = position;
    this->scale = Microsoft::Xna::Framework::Vector2(System::Math::Abs(scale.X), System::Math::Abs(scale.Y));
    float num = Calc::Angle(direction);
    for (int32_t i = 0; i < texture->get_Width(); i++)
    {
        for (int32_t j = 0; j < texture->get_Height(); j++)
        {
            this->particles->Add([&]{ auto tmp_0 = System::MakeObject<DisperseImage::Particle>(); tmp_0->Position = position + scale * (Microsoft::Xna::Framework::Vector2((float)i, (float)j) - origin); tmp_0->Direction = Calc::AngleToVector(num + Calc::Range(Calc::Random, -0.2f, 0.2f), 1.f); tmp_0->Sin = Calc::NextFloat(Calc::Random, 6.2831855f); tmp_0->Speed = Calc::Range(Calc::Random, 0.f, 4.f); tmp_0->Alpha = 1.f; tmp_0->Percent = 0.f; tmp_0->Duration = Calc::Range(Calc::Random, 1.f, 3.f); tmp_0->Image = System::MakeObject<MTexture>(texture, i, j, 1, 1); return tmp_0; }());
        }
    }
}

void DisperseImage::Update()
{
    bool flag = false;
    
    {
        auto particle_enumerator = (this->particles)->GetEnumerator();
        while (particle_enumerator->MoveNext())
        {
            auto&& particle = particle_enumerator->get_Current();
            
            particle->Percent += Engine::get_DeltaTime() / particle->Duration;
            particle->Position += particle->Direction * particle->Speed * Engine::get_DeltaTime();
            particle->Position += (float)System::Math::Sin((double)particle->Sin) * Calc::Perpendicular(particle->Direction) * particle->Percent * 4.f * Engine::get_DeltaTime();
            particle->Speed += Engine::get_DeltaTime() * (4.f + particle->Percent * 80.f);
            particle->Sin += Engine::get_DeltaTime() * 4.f;
            if (particle->Percent < 1.f)
            {
                flag = true;
            }
        }
    }
    if (!flag)
    {
        Monocle::Entity::RemoveSelf();
    }
}

void DisperseImage::Render()
{
    auto particle_enumerator = (this->particles)->GetEnumerator();
    while (particle_enumerator->MoveNext())
    {
        auto&& particle = particle_enumerator->get_Current();
        
        particle->Image->Draw(particle->Position, Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Color::get_White() * (1.f - particle->Percent), this->scale);
    }
}

DisperseImage::~DisperseImage()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void DisperseImage::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::DisperseImage::particles", this->particles);
    result.Add("Celeste::DisperseImage::scale", this->scale);
}
#endif

} // namespace Celeste
