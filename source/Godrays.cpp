#include "Godrays.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/object_ext.h>
#include <system/math.h>

#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Calc.h"
#include "Level.h"
#include "GFX.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2373483534u, ::Celeste::Godrays::Ray, ThisTypeBaseTypesInfo);

void Godrays::Ray::Reset()
{
    (*this).Percent = 0.f;
    (*this).X = Calc::NextFloat(Calc::Random, 384.f);
    (*this).Y = Calc::NextFloat(Calc::Random, 244.f);
    (*this).Duration = 4.f + Calc::NextFloat(Calc::Random) * 8.f;
    (*this).Width = (float)Calc::Random->Next(8, 16);
    (*this).Length = (float)Calc::Random->Next(20, 40);
}

Godrays::Ray::Ray() : X(0), Y(0), Percent(0), Duration(0), Width(0), Length(0)
{
}


RTTI_INFO_IMPL_HASH(2181498908u, ::Celeste::Godrays, ThisTypeBaseTypesInfo);

const int32_t Godrays::RayCount = 6;

Godrays::Godrays() : vertexCount(0), fade(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->vertices = System::MakeArray<Microsoft::Xna::Framework::Graphics::VertexPositionColor>(36);
    this->rayColor = Calc::HexToColor(u"f52b63") * 0.5f;
    this->rays = System::MakeArray<Celeste::Godrays::Ray>(6);
    
    this->UseSpritebatch = false;
    for (int32_t i = 0; i < this->rays->get_Length(); i++)
    {
        this->rays[i].Reset();
        this->rays[i].Percent = Calc::NextFloat(Calc::Random);
    }
}

void Godrays::Update(System::SharedPtr<Monocle::Scene> scene)
{
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(scene);
    bool flag = Celeste::Backdrop::IsVisible(level);
    this->fade = Calc::Approach(this->fade, (float)(flag ? 1 : 0), Engine::get_DeltaTime());
    this->Visible = (this->fade > 0.f);
    if (!this->Visible)
    {
        return;
    }
    System::SharedPtr<Player> entity = level->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    Microsoft::Xna::Framework::Vector2 vector = Calc::AngleToVector(-1.6707964f, 1.f);
    Microsoft::Xna::Framework::Vector2 value(-vector.Y, vector.X);
    int32_t num = 0;
    for (int32_t i = 0; i < this->rays->get_Length(); i++)
    {
        if (this->rays[i].Percent >= 1.f)
        {
            this->rays[i].Reset();
        }
        System::ArrayPtr<Godrays::Ray> array = this->rays;
        int32_t num2 = i;
        array[num2].Percent = array[num2].Percent + Engine::get_DeltaTime() / this->rays[i].Duration;
        System::ArrayPtr<Godrays::Ray> array2 = this->rays;
        int32_t num3 = i;
        array2[num3].Y = array2[num3].Y + 8.f * Engine::get_DeltaTime();
        float percent = this->rays[i].Percent;
        float num4 = -32.f + this->Mod(this->rays[i].X - level->Camera->X * 0.9f, 384.f);
        float num5 = -32.f + this->Mod(this->rays[i].Y - level->Camera->Y * 0.9f, 244.f);
        float width = this->rays[i].Width;
        float length = this->rays[i].Length;
        Microsoft::Xna::Framework::Vector2 value2((float)((int32_t)num4), (float)((int32_t)num5));
        Microsoft::Xna::Framework::Color color = this->rayColor * Ease::CubeInOut(Calc::Clamp(((percent < 0.5f) ? percent : (1.f - percent)) * 2.f, 0.f, 1.f)) * this->fade;
        if (entity != nullptr)
        {
            float num6 = (value2 + level->Camera->Position - entity->Position).Length();
            if (num6 < 64.f)
            {
                color *= 0.25f + 0.75f * (num6 / 64.f);
            }
        }
        Microsoft::Xna::Framework::Graphics::VertexPositionColor vertexPositionColor(Microsoft::Xna::Framework::Vector3(value2 + value * width + vector * length, 0.f), color);
        Microsoft::Xna::Framework::Graphics::VertexPositionColor vertexPositionColor2(Microsoft::Xna::Framework::Vector3(value2 - value * width, 0.f), color);
        Microsoft::Xna::Framework::Graphics::VertexPositionColor vertexPositionColor3(Microsoft::Xna::Framework::Vector3(value2 + value * width, 0.f), color);
        Microsoft::Xna::Framework::Graphics::VertexPositionColor vertexPositionColor4(Microsoft::Xna::Framework::Vector3(value2 - value * width - vector * length, 0.f), color);
        this->vertices[num++] = vertexPositionColor;
        this->vertices[num++] = vertexPositionColor2;
        this->vertices[num++] = vertexPositionColor3;
        this->vertices[num++] = vertexPositionColor2;
        this->vertices[num++] = vertexPositionColor3;
        this->vertices[num++] = vertexPositionColor4;
    }
    this->vertexCount = num;
}

float Godrays::Mod(float x, float m)
{
    return System::Math::Modulus((System::Math::Modulus(x,m) + m),m);
}

void Godrays::Render(System::SharedPtr<Monocle::Scene> scene)
{
    if (this->vertexCount > 0 && this->fade > 0.f)
    {
        GFX::DrawVertices<Microsoft::Xna::Framework::Graphics::VertexPositionColor>(Microsoft::Xna::Framework::Matrix::get_Identity(), this->vertices, this->vertexCount, nullptr, nullptr);
    }
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Godrays::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Backdrop::GetSharedMembers(result);
    
    result.Add("Celeste::Godrays::vertices", this->vertices);
    result.Add("Celeste::Godrays::rayColor", this->rayColor);
    result.Add("Celeste::Godrays::rays", this->rays);
}
#endif

} // namespace Celeste
