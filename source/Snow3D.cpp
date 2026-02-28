#include "Snow3D.h"

#include <system/scope_guard.h>
#include <system/random.h>

#include "SaveData.h"
#include "OVR.h"
#include "Overworld.h"
#include "OuiChapterSelect.h"
#include "OuiChapterPanel.h"
#include "MountainModel.h"
#include "MountainCamera.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "AreaKey.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1852763011u, ::Celeste::Snow3D::Particle, ThisTypeBaseTypesInfo);

Snow3D::Particle::Particle(System::SharedPtr<Snow3D> manager, float size)
    : Billboard(OVR::Atlas->idx_get(u"snow"), Microsoft::Xna::Framework::Vector3::get_Zero(), nullptr, nullptr, nullptr)
    , Percent(0), Duration(0), Speed(0), size(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Manager = manager;
    this->size = size;
    this->Size = Microsoft::Xna::Framework::Vector2::get_One() * size;
    this->Reset(Calc::NextFloat(Calc::Random));
    this->ResetPosition();
}

void Snow3D::Particle::ResetPosition()
{
    float range = this->Manager->Range;
    this->Position = this->Manager->Model->Camera.Position + this->Manager->Model->Forward * range * 0.5f + Microsoft::Xna::Framework::Vector3(Calc::Range(Calc::Random, -range, range), Calc::Range(Calc::Random, -range, range), Calc::Range(Calc::Random, -range, range));
}

void Snow3D::Particle::Reset(float percent /* = 0.f*/)
{
    float num = this->Manager->Range / 30.f;
    this->Speed = Calc::Range(Calc::Random, 1.f, 6.f) * num;
    this->Percent = percent;
    this->Duration = Calc::Range(Calc::Random, 1.f, 5.f);
    this->Float = Calc::SafeNormalize(Microsoft::Xna::Framework::Vector2((float)Calc::Range(Calc::Random, -1, 1), (float)Calc::Range(Calc::Random, -1, 1))) * 0.25f;
    this->Scale = Microsoft::Xna::Framework::Vector2::get_One() * 0.05f * num;
}

void Snow3D::Particle::Update()
{
    if (this->Percent > 1.f || !this->InView())
    {
        this->ResetPosition();
        int32_t num = 0;
        while (!this->InView() && num++ < 10)
        {
            this->ResetPosition();
        }
        if (num > 10)
        {
            this->Color = Microsoft::Xna::Framework::Color::get_Transparent();
            return;
        }
        this->Reset((!this->InLastView()) ? Calc::NextFloat(Calc::Random) : 0.f);
    }
    this->Percent += Engine::get_DeltaTime() / this->Duration;
    float num2 = Calc::YoYo(this->Percent);
    if (this->Manager->Model->SnowForceFloat > 0.f)
    {
        num2 *= this->Manager->Model->SnowForceFloat;
    }
    else if (this->Manager->Model->StarEase > 0.f)
    {
        num2 *= Calc::Map(this->Manager->Model->StarEase, 0.f, 1.f, 1.f, 0.f);
    }
    this->Color = Microsoft::Xna::Framework::Color::get_White() * num2;
    this->Size.Y = this->size + this->Manager->Model->SnowStretch * (1.f - this->Manager->Model->SnowForceFloat);
    this->Position.Y = this->Position.Y - (this->Speed + this->Manager->Model->SnowSpeedAddition) * (1.f - this->Manager->Model->SnowForceFloat) * Engine::get_DeltaTime();
    this->Position.X = this->Position.X + this->Float.X * Engine::get_DeltaTime();
    this->Position.Z = this->Position.Z + this->Float.Y * Engine::get_DeltaTime();
}

bool Snow3D::Particle::InView()
{
    return this->Manager->Frustum->Contains(this->Position) == Microsoft::Xna::Framework::ContainmentType::Contains && this->Position.Y > 0.f;
}

bool Snow3D::Particle::InLastView()
{
    return this->Manager->LastFrustum != nullptr && this->Manager->LastFrustum->Contains(this->Position) == Microsoft::Xna::Framework::ContainmentType::Contains;
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Snow3D::Particle::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Billboard::GetSharedMembers(result);
    
    result.Add("Celeste::Snow3D::Particle::Manager", this->Manager);
    result.Add("Celeste::Snow3D::Particle::Float", this->Float);
}
#endif


RTTI_INFO_IMPL_HASH(3224037437u, ::Celeste::Snow3D, ThisTypeBaseTypesInfo);

System::ArrayPtr<Microsoft::Xna::Framework::Color> Snow3D::alphas;

Snow3D::__StaticConstructor__ Snow3D::s_constructor__;

Snow3D::Snow3D(System::SharedPtr<MountainModel> model)
    : particles(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Snow3D::Particle>>>())
    , Frustum(System::MakeObject<Microsoft::Xna::Framework::BoundingFrustum>(Microsoft::Xna::Framework::Matrix::get_Identity()))
    , LastFrustum(System::MakeObject<Microsoft::Xna::Framework::BoundingFrustum>(Microsoft::Xna::Framework::Matrix::get_Identity()))
    , Range(30.f)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Model = model;
    for (int32_t i = 0; i < Snow3D::alphas->get_Length(); i++)
    {
        Snow3D::alphas[i] = Microsoft::Xna::Framework::Color::get_White() * ((float)i / (float)Snow3D::alphas->get_Length());
    }
    for (int32_t j = 0; j < 400; j++)
    {
        System::SharedPtr<Snow3D::Particle> particle = System::MakeObject<Snow3D::Particle>(System::MakeSharedPtr(this), 1.f);
        this->particles->Add(particle);
        Monocle::Entity::Add(particle);
    }
}

void Snow3D::Update()
{
    System::SharedPtr<Overworld> overworld = System::AsCast<Celeste::Overworld>(Monocle::Entity::get_Scene());
    this->Range = 20.f;
    if (SaveData::Instance != nullptr && overworld != nullptr && (overworld->IsCurrent<System::SharedPtr<OuiChapterPanel> >() || overworld->IsCurrent<System::SharedPtr<OuiChapterSelect> >()))
    {
        int32_t id = SaveData::Instance->LastArea.ID;
        if (id == 0 || id == 2 || id == 8)
        {
            this->Range = 3.f;
        }
        else if (id == 1)
        {
            this->Range = 12.f;
        }
    }
    Microsoft::Xna::Framework::Matrix matrix = Microsoft::Xna::Framework::Matrix::CreatePerspectiveFieldOfView(0.98174775f, (float)Engine::get_Width() / (float)Engine::get_Height(), 0.1f, this->Range);
    Microsoft::Xna::Framework::Matrix matrix2 = Microsoft::Xna::Framework::Matrix::CreateTranslation(-this->Model->Camera.Position) * Microsoft::Xna::Framework::Matrix::CreateFromQuaternion(this->Model->Camera.Rotation) * matrix;
    if (Monocle::Entity::get_Scene()->OnInterval(0.05f))
    {
        this->LastFrustum->set_Matrix(matrix2);
    }
    this->Frustum->set_Matrix(matrix2);
    Monocle::Entity::Update();
}

Snow3D::__StaticConstructor__::__StaticConstructor__()
{
    alphas = System::MakeArray<Microsoft::Xna::Framework::Color>(32);
}

Snow3D::~Snow3D()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Snow3D::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::Snow3D::particles", this->particles);
    result.Add("Celeste::Snow3D::Frustum", this->Frustum);
    result.Add("Celeste::Snow3D::LastFrustum", this->LastFrustum);
    result.Add("Celeste::Snow3D::Model", this->Model);
}
#endif

} // namespace Celeste
