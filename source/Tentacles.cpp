#include "Tentacles.h"

#include <system/scope_guard.h>
#include <system/random.h>

#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/Engine.h"
#include "Monocle/Camera.h"
#include "Monocle/Calc.h"
#include "Level.h"
#include "GFX.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3967140970u, ::Celeste::Tentacles::Tentacle, ThisTypeBaseTypesInfo);

Tentacles::Tentacle::Tentacle() : Length(0), Offset(0), Step(0), Position(0), Approach(0), Width(0)
{
}


RTTI_INFO_IMPL_HASH(3452780184u, ::Celeste::Tentacles, ThisTypeBaseTypesInfo);

const int32_t Tentacles::NodesPerTentacle = 10;

Tentacles::Tentacles(Tentacles::Side side, Microsoft::Xna::Framework::Color color, float outwardsOffset)
    : side(((Celeste::Tentacles::Side)0)), width(0), outwardsOffset(0), vertexCount(0), tentacleCount(0)
    , hideTimer(5.f)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->side = side;
    this->outwardsOffset = outwardsOffset;
    this->UseSpritebatch = false;
    switch (side)
    {
        case Celeste::Tentacles::Side::Right:
            this->outwards = Microsoft::Xna::Framework::Vector2(-1.f, 0.f);
            this->width = 180.f;
            this->origin = Microsoft::Xna::Framework::Vector2(320.f, 90.f);
            break;
        
        case Celeste::Tentacles::Side::Left:
            this->outwards = Microsoft::Xna::Framework::Vector2(1.f, 0.f);
            this->width = 180.f;
            this->origin = Microsoft::Xna::Framework::Vector2(0.f, 90.f);
            break;
        
        case Celeste::Tentacles::Side::Top:
            this->outwards = Microsoft::Xna::Framework::Vector2(0.f, 1.f);
            this->width = 320.f;
            this->origin = Microsoft::Xna::Framework::Vector2(160.f, 0.f);
            break;
        
        case Celeste::Tentacles::Side::Bottom:
            this->outwards = Microsoft::Xna::Framework::Vector2(0.f, -1.f);
            this->width = 320.f;
            this->origin = Microsoft::Xna::Framework::Vector2(160.f, 180.f);
            break;
        
    }
    float num = 0.f;
    this->tentacles = System::MakeArray<Celeste::Tentacles::Tentacle>(100);
    int32_t num2 = 0;
    while (num2 < this->tentacles->get_Length() && num < this->width + 40.f)
    {
        this->tentacles[num2].Length = Calc::NextFloat(Calc::Random);
        this->tentacles[num2].Offset = Calc::NextFloat(Calc::Random);
        this->tentacles[num2].Step = Calc::NextFloat(Calc::Random);
        this->tentacles[num2].Position = -200.f;
        this->tentacles[num2].Approach = Calc::NextFloat(Calc::Random);
        num += (this->tentacles[num2].Width = 6.f + Calc::NextFloat(Calc::Random, 20.f));
        this->tentacleCount++;
        num2++;
    }
    this->vertices = System::MakeArray<Microsoft::Xna::Framework::Graphics::VertexPositionColor>(this->tentacleCount * 11 * 6);
    for (int32_t i = 0; i < this->vertices->get_Length(); i++)
    {
        this->vertices[i].Color = color;
    }
}

void Tentacles::Update(System::SharedPtr<Monocle::Scene> scene)
{
    bool flag = Celeste::Backdrop::IsVisible(System::AsCast<Celeste::Level>(scene));
    float num = 0.f;
    if (flag)
    {
        System::SharedPtr<Camera> camera = (System::AsCast<Celeste::Level>(scene))->Camera;
        System::SharedPtr<Player> entity = scene->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        if (entity != nullptr)
        {
            if (this->side == Celeste::Tentacles::Side::Right)
            {
                num = 320.f - (entity->get_X() - camera->get_X()) - 160.f;
            }
            else if (this->side == Celeste::Tentacles::Side::Bottom)
            {
                num = 180.f - (entity->get_Y() - camera->get_Y()) - 180.f;
            }
        }
        this->hideTimer = 0.f;
    }
    else
    {
        num = -200.f;
        this->hideTimer += Engine::get_DeltaTime();
    }
    num += this->outwardsOffset;
    this->Visible = (this->hideTimer < 5.f);
    if (this->Visible)
    {
        Microsoft::Xna::Framework::Vector2 value = -Calc::Perpendicular(this->outwards);
        int32_t num2 = 0;
        Microsoft::Xna::Framework::Vector2 vector = this->origin - value * (this->width / 2.f + 2.f);
        for (int32_t i = 0; i < this->tentacleCount; i++)
        {
            vector += value * this->tentacles[i].Width * 0.5f;
            System::ArrayPtr<Tentacles::Tentacle> array = this->tentacles;
            int32_t num3 = i;
            array[num3].Position = array[num3].Position + (num - this->tentacles[i].Position) * (1.f - (float)System::Math::Pow((double)(0.5f * (0.5f + this->tentacles[i].Approach * 0.5f)), (double)Engine::get_DeltaTime()));
            Microsoft::Xna::Framework::Vector2 value2 = (this->tentacles[i].Position + (float)System::Math::Sin((double)(scene->TimeActive + this->tentacles[i].Offset * 4.f)) * 8.f + (this->origin - vector).Length() * 0.7f) * this->outwards;
            Microsoft::Xna::Framework::Vector2 vector2 = vector + value2;
            float num4 = 2.f + this->tentacles[i].Length * 8.f;
            Microsoft::Xna::Framework::Vector2 value3 = vector2;
            Microsoft::Xna::Framework::Vector2 value4 = value * this->tentacles[i].Width * 0.5f;
            this->vertices[num2++].Position = Microsoft::Xna::Framework::Vector3(vector + value4, 0.f);
            this->vertices[num2++].Position = Microsoft::Xna::Framework::Vector3(vector - value4, 0.f);
            this->vertices[num2++].Position = Microsoft::Xna::Framework::Vector3(vector2 - value4, 0.f);
            this->vertices[num2++].Position = Microsoft::Xna::Framework::Vector3(vector2 - value4, 0.f);
            this->vertices[num2++].Position = Microsoft::Xna::Framework::Vector3(vector + value4, 0.f);
            this->vertices[num2++].Position = Microsoft::Xna::Framework::Vector3(vector2 + value4, 0.f);
            for (int32_t j = 1; j < 10; j++)
            {
                double num5 = (double)(scene->TimeActive * this->tentacles[i].Offset * (float)System::Math::Pow(1.100000023841858, (double)j) * 2.f);
                float num6 = this->tentacles[i].Offset * 3.f + (float)j * (0.1f + this->tentacles[i].Step * 0.2f) + num4 * (float)j * 0.1f;
                float scaleFactor = 2.f + 4.f * ((float)j / 10.f);
                Microsoft::Xna::Framework::Vector2 value5 = (float)System::Math::Sin(num5 + (double)num6) * value * scaleFactor;
                float scaleFactor2 = (1.f - (float)j / 10.f) * this->tentacles[i].Width * 0.5f;
                Microsoft::Xna::Framework::Vector2 vector3 = value3 + this->outwards * num4 + value5;
                Microsoft::Xna::Framework::Vector2 vector4 = Calc::Perpendicular(Calc::SafeNormalize((value3 - vector3))) * scaleFactor2;
                this->vertices[num2++].Position = Microsoft::Xna::Framework::Vector3(value3 + value4, 0.f);
                this->vertices[num2++].Position = Microsoft::Xna::Framework::Vector3(value3 - value4, 0.f);
                this->vertices[num2++].Position = Microsoft::Xna::Framework::Vector3(vector3 - vector4, 0.f);
                this->vertices[num2++].Position = Microsoft::Xna::Framework::Vector3(vector3 - vector4, 0.f);
                this->vertices[num2++].Position = Microsoft::Xna::Framework::Vector3(value3 + value4, 0.f);
                this->vertices[num2++].Position = Microsoft::Xna::Framework::Vector3(vector3 + vector4, 0.f);
                value3 = vector3;
                value4 = vector4;
            }
            vector += value * this->tentacles[i].Width * 0.5f;
        }
        this->vertexCount = num2;
    }
}

void Tentacles::Render(System::SharedPtr<Monocle::Scene> scene)
{
    if (this->vertexCount > 0)
    {
        GFX::DrawVertices<Microsoft::Xna::Framework::Graphics::VertexPositionColor>(Microsoft::Xna::Framework::Matrix::get_Identity(), this->vertices, this->vertexCount, nullptr, nullptr);
    }
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Tentacles::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Backdrop::GetSharedMembers(result);
    
    result.Add("Celeste::Tentacles::side", this->side);
    result.Add("Celeste::Tentacles::origin", this->origin);
    result.Add("Celeste::Tentacles::outwards", this->outwards);
    result.Add("Celeste::Tentacles::vertices", this->vertices);
    result.Add("Celeste::Tentacles::tentacles", this->tentacles);
}
#endif

} // namespace Celeste
