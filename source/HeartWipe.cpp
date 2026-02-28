#include "HeartWipe.h"

#include <system/math.h>
#include <cstdint>

#include "Monocle/Scene.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Calc.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3067842500u, ::Celeste::HeartWipe, ThisTypeBaseTypesInfo);

HeartWipe::HeartWipe(System::SharedPtr<Monocle::Scene> scene, bool wipeIn, System::Action<> onComplete /* = nullptr*/)
    : ScreenWipe(scene, wipeIn, onComplete)
{
    this->vertex = System::MakeArray<Microsoft::Xna::Framework::Graphics::VertexPositionColor>(111);
    
    for (int32_t i = 0; i < this->vertex->get_Length(); i++)
    {
        this->vertex[i].Color = ScreenWipe::WipeColor;
    }
}

void HeartWipe::Render(System::SharedPtr<Monocle::Scene> scene)
{
    float num = ((this->WipeIn ? this->Percent : (1.f - this->Percent)) - 0.2f) / 0.8f;
    if (num <= 0.f)
    {
        Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend, Microsoft::Xna::Framework::Graphics::SamplerState::LinearClamp, nullptr, nullptr, nullptr, Engine::ScreenMatrix);
        Draw::Rect(-1.f, -1.f, (float)(Engine::get_Width() + 2), (float)(Engine::get_Height() + 2), ScreenWipe::WipeColor);
        Draw::get_SpriteBatch()->End();
        return;
    }
    Microsoft::Xna::Framework::Vector2 vector = Microsoft::Xna::Framework::Vector2((float)Engine::get_Width(), (float)Engine::get_Height()) / 2.f;
    float num2 = (float)Engine::get_Width() * 0.75f * num;
    float num3 = (float)Engine::get_Width() * num;
    float num4 = -0.25f;
    float num5 = -1.5707964f;
    Microsoft::Xna::Framework::Vector2 vector2 = vector + Microsoft::Xna::Framework::Vector2(-(float)System::Math::Cos((double)num4) * num2, -num2 / 2.f);
    int32_t i = 0;
    for (int32_t j = 1; j <= 16; j++)
    {
        float angleRadians = num4 + (num5 - num4) * ((float)(j - 1) / 16.f);
        float angleRadians2 = num4 + (num5 - num4) * ((float)j / 16.f);
        this->vertex[i++].Position = Microsoft::Xna::Framework::Vector3(vector.X, -num3, 0.f);
        this->vertex[i++].Position = Microsoft::Xna::Framework::Vector3(vector2 + Calc::AngleToVector(angleRadians, num2), 0.f);
        this->vertex[i++].Position = Microsoft::Xna::Framework::Vector3(vector2 + Calc::AngleToVector(angleRadians2, num2), 0.f);
    }
    this->vertex[i++].Position = Microsoft::Xna::Framework::Vector3(vector.X, -num3, 0.f);
    this->vertex[i++].Position = Microsoft::Xna::Framework::Vector3(vector2 + Microsoft::Xna::Framework::Vector2(0.f, -num2), 0.f);
    this->vertex[i++].Position = Microsoft::Xna::Framework::Vector3(-num3, -num3, 0.f);
    this->vertex[i++].Position = Microsoft::Xna::Framework::Vector3(-num3, -num3, 0.f);
    this->vertex[i++].Position = Microsoft::Xna::Framework::Vector3(vector2 + Microsoft::Xna::Framework::Vector2(0.f, -num2), 0.f);
    this->vertex[i++].Position = Microsoft::Xna::Framework::Vector3(-num3, vector2.Y, 0.f);
    float num6 = 2.3561945f;
    for (int32_t k = 1; k <= 16; k++)
    {
        float angleRadians3 = -1.5707964f - (float)(k - 1) / 16.f * num6;
        float angleRadians4 = -1.5707964f - (float)k / 16.f * num6;
        this->vertex[i++].Position = Microsoft::Xna::Framework::Vector3(-num3, vector2.Y, 0.f);
        this->vertex[i++].Position = Microsoft::Xna::Framework::Vector3(vector2 + Calc::AngleToVector(angleRadians3, num2), 0.f);
        this->vertex[i++].Position = Microsoft::Xna::Framework::Vector3(vector2 + Calc::AngleToVector(angleRadians4, num2), 0.f);
    }
    Microsoft::Xna::Framework::Vector2 value = vector2 + Calc::AngleToVector(-1.5707964f - num6, num2);
    Microsoft::Xna::Framework::Vector2 value2 = vector + Microsoft::Xna::Framework::Vector2(0.f, num2 * 1.8f);
    this->vertex[i++].Position = Microsoft::Xna::Framework::Vector3(-num3, vector2.Y, 0.f);
    this->vertex[i++].Position = Microsoft::Xna::Framework::Vector3(value, 0.f);
    this->vertex[i++].Position = Microsoft::Xna::Framework::Vector3(-num3, (float)Engine::get_Height() + num3, 0.f);
    this->vertex[i++].Position = Microsoft::Xna::Framework::Vector3(-num3, (float)Engine::get_Height() + num3, 0.f);
    this->vertex[i++].Position = Microsoft::Xna::Framework::Vector3(value, 0.f);
    this->vertex[i++].Position = Microsoft::Xna::Framework::Vector3(value2, 0.f);
    this->vertex[i++].Position = Microsoft::Xna::Framework::Vector3(-num3, (float)Engine::get_Height() + num3, 0.f);
    this->vertex[i++].Position = Microsoft::Xna::Framework::Vector3(value2, 0.f);
    this->vertex[i++].Position = Microsoft::Xna::Framework::Vector3(vector.X, (float)Engine::get_Height() + num3, 0.f);
    ScreenWipe::DrawPrimitives(this->vertex);
    for (i = 0; i < this->vertex->get_Length(); i++)
    {
        this->vertex[i].Position.X = 1920.f - this->vertex[i].Position.X;
    }
    ScreenWipe::DrawPrimitives(this->vertex);
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void HeartWipe::GetSharedMembers(System::Object::shared_members_type& result) const
{
    ScreenWipe::GetSharedMembers(result);
    
    result.Add("Celeste::HeartWipe::vertex", this->vertex);
}
#endif

} // namespace Celeste
