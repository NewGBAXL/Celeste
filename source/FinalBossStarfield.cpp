#include "FinalBossStarfield.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/object_ext.h>
#include <system/math.h>

#include "Monocle/Scene.h"
#include "Monocle/Engine.h"
#include "Monocle/Calc.h"
#include "Level.h"
#include "GFX.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2981295732u, ::Celeste::FinalBossStarfield::Particle, ThisTypeBaseTypesInfo);

FinalBossStarfield::Particle::Particle() : Speed(0), DirectionApproach(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void FinalBossStarfield::Particle::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::FinalBossStarfield::Particle::Position", this->Position);
    result.Add("Celeste::FinalBossStarfield::Particle::Direction", this->Direction);
    result.Add("Celeste::FinalBossStarfield::Particle::Color", this->Color);
}
#endif


RTTI_INFO_IMPL_HASH(3682647470u, ::Celeste::FinalBossStarfield, ThisTypeBaseTypesInfo);

const int32_t FinalBossStarfield::particleCount = 200;
System::ArrayPtr<Microsoft::Xna::Framework::Color> FinalBossStarfield::colors;

FinalBossStarfield::__StaticConstructor__ FinalBossStarfield::s_constructor__;

FinalBossStarfield::FinalBossStarfield() : Alpha(1.f)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->particles = System::MakeArray<Celeste::FinalBossStarfield::Particle>(200);
    this->verts = System::MakeArray<Microsoft::Xna::Framework::Graphics::VertexPositionColor>(1206);
    
    this->UseSpritebatch = false;
    for (int32_t i = 0; i < 200; i++)
    {
        this->particles[i].Speed = Calc::Range(Calc::Random, 500.f, 1200.f);
        this->particles[i].Direction = Microsoft::Xna::Framework::Vector2(-1.f, 0.f);
        this->particles[i].DirectionApproach = Calc::Range(Calc::Random, 0.25f, 4.f);
        this->particles[i].Position.X = (float)Calc::Range(Calc::Random, 0, 384);
        this->particles[i].Position.Y = (float)Calc::Range(Calc::Random, 0, 244);
        this->particles[i].Color = Calc::Choose(Calc::Random, FinalBossStarfield::colors);
    }
}

void FinalBossStarfield::Update(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::Backdrop::Update(scene);
    if (this->Visible && this->Alpha > 0.f)
    {
        Microsoft::Xna::Framework::Vector2 vector(-1.f, 0.f);
        System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(scene);
        if (level->get_Bounds().Height > level->get_Bounds().Width)
        {
            vector = Microsoft::Xna::Framework::Vector2(0.f, -1.f);
        }
        float target = Calc::Angle(vector);
        for (int32_t i = 0; i < 200; i++)
        {
            System::ArrayPtr<FinalBossStarfield::Particle> array = this->particles;
            int32_t num = i;
            array[num].Position = array[num].Position + this->particles[i].Direction * this->particles[i].Speed * Engine::get_DeltaTime();
            float num2 = Calc::Angle(this->particles[i].Direction);
            num2 = Calc::AngleApproach(num2, target, this->particles[i].DirectionApproach * Engine::get_DeltaTime());
            this->particles[i].Direction = Calc::AngleToVector(num2, 1.f);
        }
    }
}

void FinalBossStarfield::Render(System::SharedPtr<Monocle::Scene> scene)
{
    Microsoft::Xna::Framework::Vector2 position = (System::AsCast<Celeste::Level>(scene))->Camera->Position;
    Microsoft::Xna::Framework::Color color = Microsoft::Xna::Framework::Color::get_Black() * this->Alpha;
    this->verts[0].Color = color;
    this->verts[0].Position = Microsoft::Xna::Framework::Vector3(-10.f, -10.f, 0.f);
    this->verts[1].Color = color;
    this->verts[1].Position = Microsoft::Xna::Framework::Vector3(330.f, -10.f, 0.f);
    this->verts[2].Color = color;
    this->verts[2].Position = Microsoft::Xna::Framework::Vector3(330.f, 190.f, 0.f);
    this->verts[3].Color = color;
    this->verts[3].Position = Microsoft::Xna::Framework::Vector3(-10.f, -10.f, 0.f);
    this->verts[4].Color = color;
    this->verts[4].Position = Microsoft::Xna::Framework::Vector3(330.f, 190.f, 0.f);
    this->verts[5].Color = color;
    this->verts[5].Position = Microsoft::Xna::Framework::Vector3(-10.f, 190.f, 0.f);
    for (int32_t i = 0; i < 200; i++)
    {
        int32_t num = (i + 1) * 6;
        float scaleFactor = Calc::ClampedMap(this->particles[i].Speed, 0.f, 1200.f, 1.f, 64.f);
        float scaleFactor2 = Calc::ClampedMap(this->particles[i].Speed, 0.f, 1200.f, 3.f, 0.6f);
        Microsoft::Xna::Framework::Vector2 direction = this->particles[i].Direction;
        Microsoft::Xna::Framework::Vector2 value = Calc::Perpendicular(direction);
        Microsoft::Xna::Framework::Vector2 position2 = this->particles[i].Position;
        position2.X = -32.f + this->Mod(position2.X - position.X * 0.9f, 384.f);
        position2.Y = -32.f + this->Mod(position2.Y - position.Y * 0.9f, 244.f);
        Microsoft::Xna::Framework::Vector2 value2 = position2 - direction * scaleFactor * 0.5f - value * scaleFactor2;
        Microsoft::Xna::Framework::Vector2 value3 = position2 + direction * scaleFactor * 1.f - value * scaleFactor2;
        Microsoft::Xna::Framework::Vector2 value4 = position2 + direction * scaleFactor * 0.5f + value * scaleFactor2;
        Microsoft::Xna::Framework::Vector2 value5 = position2 - direction * scaleFactor * 1.f + value * scaleFactor2;
        Microsoft::Xna::Framework::Color color2 = this->particles[i].Color * this->Alpha;
        this->verts[num].Color = color2;
        this->verts[num].Position = Microsoft::Xna::Framework::Vector3(value2, 0.f);
        this->verts[num + 1].Color = color2;
        this->verts[num + 1].Position = Microsoft::Xna::Framework::Vector3(value3, 0.f);
        this->verts[num + 2].Color = color2;
        this->verts[num + 2].Position = Microsoft::Xna::Framework::Vector3(value4, 0.f);
        this->verts[num + 3].Color = color2;
        this->verts[num + 3].Position = Microsoft::Xna::Framework::Vector3(value2, 0.f);
        this->verts[num + 4].Color = color2;
        this->verts[num + 4].Position = Microsoft::Xna::Framework::Vector3(value4, 0.f);
        this->verts[num + 5].Color = color2;
        this->verts[num + 5].Position = Microsoft::Xna::Framework::Vector3(value5, 0.f);
    }
    GFX::DrawVertices<Microsoft::Xna::Framework::Graphics::VertexPositionColor>(Microsoft::Xna::Framework::Matrix::get_Identity(), this->verts, this->verts->get_Length(), nullptr, nullptr);
}

float FinalBossStarfield::Mod(float x, float m)
{
    return System::Math::Modulus((System::Math::Modulus(x,m) + m),m);
}

FinalBossStarfield::__StaticConstructor__::__StaticConstructor__()
{
    colors = System::MakeArray<Microsoft::Xna::Framework::Color>({Calc::HexToColor(u"030c1b"), Calc::HexToColor(u"0b031b"), Calc::HexToColor(u"1b0319"), Calc::HexToColor(u"0f0301")});
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void FinalBossStarfield::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Backdrop::GetSharedMembers(result);
    
    result.Add("Celeste::FinalBossStarfield::particles", this->particles);
    result.Add("Celeste::FinalBossStarfield::verts", this->verts);
}
#endif

} // namespace Celeste
