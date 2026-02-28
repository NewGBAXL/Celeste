#include "MoonParticle3D.h"

#include <system/scope_guard.h>

#include "OVR.h"
#include "MountainModel.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(734163911u, ::Celeste::MoonParticle3D::Particle, ThisTypeBaseTypesInfo);

MoonParticle3D::Particle::Particle(System::SharedPtr<Monocle::MTexture> texture, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Vector3 center, float size, Microsoft::Xna::Framework::Matrix matrix)
    : Billboard(texture, Microsoft::Xna::Framework::Vector3::get_Zero(), nullptr, System::Nullable<Microsoft::Xna::Framework::Color>(color), nullptr)
    , Rotation(0), Distance(0), YOff(0), Spd(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Center = center;
    this->Matrix = matrix;
    this->Size = Microsoft::Xna::Framework::Vector2::get_One() * Calc::Range(Calc::Random, 0.05f, 0.15f) * size;
    this->Distance = Calc::Range(Calc::Random, 1.8f, 1.9f);
    this->Rotation = Calc::NextFloat(Calc::Random, 6.2831855f);
    this->YOff = Calc::Range(Calc::Random, -0.1f, 0.1f);
    this->Spd = Calc::Range(Calc::Random, 0.8f, 1.2f);
}

void MoonParticle3D::Particle::Update()
{
    this->Rotation += Engine::get_DeltaTime() * 0.4f * this->Spd;
    Microsoft::Xna::Framework::Vector3 position((float)System::Math::Cos((double)this->Rotation) * this->Distance, (float)System::Math::Sin((double)(this->Rotation * 3.f)) * 0.25f + this->YOff, (float)System::Math::Sin((double)this->Rotation) * this->Distance);
    this->Position = this->Center + Microsoft::Xna::Framework::Vector3::Transform(position, this->Matrix);
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void MoonParticle3D::Particle::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Billboard::GetSharedMembers(result);
    
    result.Add("Celeste::MoonParticle3D::Particle::Center", this->Center);
    result.Add("Celeste::MoonParticle3D::Particle::Matrix", this->Matrix);
}
#endif


RTTI_INFO_IMPL_HASH(3911506561u, ::Celeste::MoonParticle3D, ThisTypeBaseTypesInfo);

MoonParticle3D::MoonParticle3D(System::SharedPtr<MountainModel> model, Microsoft::Xna::Framework::Vector3 center)
    : particles(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<MoonParticle3D::Particle>>>())
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->model = model;
    this->Visible = false;
    Microsoft::Xna::Framework::Matrix matrix = Microsoft::Xna::Framework::Matrix::CreateRotationZ(0.4f);
    System::ArrayPtr<Microsoft::Xna::Framework::Color> choices = System::MakeArray<Microsoft::Xna::Framework::Color>({Calc::HexToColor(u"53f3dd"), Calc::HexToColor(u"53c9f3")});
    for (int32_t i = 0; i < 20; i++)
    {
        Monocle::Entity::Add(System::MakeObject<MoonParticle3D::Particle>(OVR::Atlas->idx_get(u"star"), Calc::Choose(Calc::Random, choices), center, 1.f, matrix));
    }
    for (int32_t j = 0; j < 30; j++)
    {
        Monocle::Entity::Add(System::MakeObject<MoonParticle3D::Particle>(OVR::Atlas->idx_get(u"snow"), Calc::Choose(Calc::Random, choices), center, 0.3f, matrix));
    }
    Microsoft::Xna::Framework::Matrix matrix2 = Microsoft::Xna::Framework::Matrix::CreateRotationZ(0.8f) * Microsoft::Xna::Framework::Matrix::CreateRotationX(0.4f);
    System::ArrayPtr<Microsoft::Xna::Framework::Color> choices2 = System::MakeArray<Microsoft::Xna::Framework::Color>({Calc::HexToColor(u"ab6ffa"), Calc::HexToColor(u"fa70ea")});
    for (int32_t k = 0; k < 20; k++)
    {
        Monocle::Entity::Add(System::MakeObject<MoonParticle3D::Particle>(OVR::Atlas->idx_get(u"star"), Calc::Choose(Calc::Random, choices2), center, 1.f, matrix2));
    }
    for (int32_t l = 0; l < 30; l++)
    {
        Monocle::Entity::Add(System::MakeObject<MoonParticle3D::Particle>(OVR::Atlas->idx_get(u"snow"), Calc::Choose(Calc::Random, choices2), center, 0.3f, matrix2));
    }
}

void MoonParticle3D::Update()
{
    Monocle::Entity::Update();
    this->Visible = (this->model->StarEase > 0.f);
}

MoonParticle3D::~MoonParticle3D()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void MoonParticle3D::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::MoonParticle3D::model", this->model);
    result.Add("Celeste::MoonParticle3D::particles", this->particles);
}
#endif

} // namespace Celeste
