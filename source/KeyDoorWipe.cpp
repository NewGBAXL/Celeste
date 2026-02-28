#include "KeyDoorWipe.h"

#include <system/math.h>
#include <cstdint>

#include "Monocle/Scene.h"
#include "Monocle/Ease.h"
#include "Monocle/Calc.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(896399819u, ::Celeste::KeyDoorWipe, ThisTypeBaseTypesInfo);

KeyDoorWipe::KeyDoorWipe(System::SharedPtr<Monocle::Scene> scene, bool wipeIn, System::Action<> onComplete /* = nullptr*/)
    : ScreenWipe(scene, wipeIn, onComplete)
{
    this->vertex = System::MakeArray<Microsoft::Xna::Framework::Graphics::VertexPositionColor>(57);
    
    for (int32_t i = 0; i < this->vertex->get_Length(); i++)
    {
        this->vertex[i].Color = ScreenWipe::WipeColor;
    }
}

void KeyDoorWipe::Render(System::SharedPtr<Monocle::Scene> scene)
{
    int32_t num = 1090;
    int32_t num2 = 540;
    float num3 = this->WipeIn ? (1.f - this->Percent) : this->Percent;
    float num4 = Ease::SineInOut(System::Math::Min(1.f, num3 / 0.5f));
    float num5 = Ease::SineInOut(1.f - Calc::Clamp((num3 - 0.5f) / 0.3f, 0.f, 1.f));
    float num6 = num4;
    float num7 = 1.f + (1.f - num4) * 0.5f;
    float num8 = 960.f * num4;
    float num9 = 128.f * num5 * num6;
    float num10 = 128.f * num5 * num7;
    float num11 = (float)num2 - (float)num2 * 0.3f * num5 * num7;
    float y = (float)num2 + (float)num2 * 0.5f * num5 * num7;
    float angleRadians = 0.f;
    int32_t i = 0;
    this->vertex[i++].Position = Microsoft::Xna::Framework::Vector3(-10.f, -10.f, 0.f);
    this->vertex[i++].Position = Microsoft::Xna::Framework::Vector3(num8, -10.f, 0.f);
    this->vertex[i++].Position = Microsoft::Xna::Framework::Vector3(num8, num11 - num10, 0.f);
    for (int32_t j = 1; j <= 8; j++)
    {
        float angleRadians2 = -1.5707964f - (float)(j - 1) / 8.f * 1.5707964f;
        angleRadians = -1.5707964f - (float)j / 8.f * 1.5707964f;
        this->vertex[i++].Position = Microsoft::Xna::Framework::Vector3(-10.f, -10.f, 0.f);
        this->vertex[i++].Position = Microsoft::Xna::Framework::Vector3(Microsoft::Xna::Framework::Vector2(num8, num11) + Calc::AngleToVector(angleRadians2, 1.f) * Microsoft::Xna::Framework::Vector2(num9, num10), 0.f);
        this->vertex[i++].Position = Microsoft::Xna::Framework::Vector3(Microsoft::Xna::Framework::Vector2(num8, num11) + Calc::AngleToVector(angleRadians, 1.f) * Microsoft::Xna::Framework::Vector2(num9, num10), 0.f);
    }
    this->vertex[i++].Position = Microsoft::Xna::Framework::Vector3(-10.f, -10.f, 0.f);
    this->vertex[i++].Position = Microsoft::Xna::Framework::Vector3(num8 - num9, num11, 0.f);
    this->vertex[i++].Position = Microsoft::Xna::Framework::Vector3(-10.f, (float)num, 0.f);
    for (int32_t k = 1; k <= 6; k++)
    {
        float angleRadians2 = 3.1415927f - (float)(k - 1) / 8.f * 1.5707964f;
        angleRadians = 3.1415927f - (float)k / 8.f * 1.5707964f;
        this->vertex[i++].Position = Microsoft::Xna::Framework::Vector3(-10.f, (float)num, 0.f);
        this->vertex[i++].Position = Microsoft::Xna::Framework::Vector3(Microsoft::Xna::Framework::Vector2(num8, num11) + Calc::AngleToVector(angleRadians2, 1.f) * Microsoft::Xna::Framework::Vector2(num9, num10), 0.f);
        this->vertex[i++].Position = Microsoft::Xna::Framework::Vector3(Microsoft::Xna::Framework::Vector2(num8, num11) + Calc::AngleToVector(angleRadians, 1.f) * Microsoft::Xna::Framework::Vector2(num9, num10), 0.f);
    }
    this->vertex[i++].Position = Microsoft::Xna::Framework::Vector3(-10.f, (float)num, 0.f);
    this->vertex[i++].Position = Microsoft::Xna::Framework::Vector3(Microsoft::Xna::Framework::Vector2(num8, num11) + Calc::AngleToVector(angleRadians, 1.f) * Microsoft::Xna::Framework::Vector2(num9, num10), 0.f);
    this->vertex[i++].Position = Microsoft::Xna::Framework::Vector3(num8 - num9 * 0.8f, y, 0.f);
    this->vertex[i++].Position = Microsoft::Xna::Framework::Vector3(-10.f, (float)num, 0.f);
    this->vertex[i++].Position = Microsoft::Xna::Framework::Vector3(num8 - num9 * 0.8f, y, 0.f);
    this->vertex[i++].Position = Microsoft::Xna::Framework::Vector3(num8, y, 0.f);
    this->vertex[i++].Position = Microsoft::Xna::Framework::Vector3(-10.f, (float)num, 0.f);
    this->vertex[i++].Position = Microsoft::Xna::Framework::Vector3(num8, y, 0.f);
    this->vertex[i++].Position = Microsoft::Xna::Framework::Vector3(num8, (float)num, 0.f);
    ScreenWipe::DrawPrimitives(this->vertex);
    for (i = 0; i < this->vertex->get_Length(); i++)
    {
        this->vertex[i].Position.X = 1920.f - this->vertex[i].Position.X;
    }
    ScreenWipe::DrawPrimitives(this->vertex);
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void KeyDoorWipe::GetSharedMembers(System::Object::shared_members_type& result) const
{
    ScreenWipe::GetSharedMembers(result);
    
    result.Add("Celeste::KeyDoorWipe::vertex", this->vertex);
}
#endif

} // namespace Celeste
