#include "CurtainWipe.h"

#include <system/math.h>
#include <cstdint>

#include "Monocle/SimpleCurve.h"
#include "Monocle/Scene.h"
#include "Monocle/Ease.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2560361712u, ::Celeste::CurtainWipe, ThisTypeBaseTypesInfo);

CurtainWipe::CurtainWipe(System::SharedPtr<Monocle::Scene> scene, bool wipeIn, System::Action<> onComplete /* = nullptr*/)
    : ScreenWipe(scene, wipeIn, onComplete)
{
    this->vertexBufferLeft = System::MakeArray<Microsoft::Xna::Framework::Graphics::VertexPositionColor>(192);
    this->vertexBufferRight = System::MakeArray<Microsoft::Xna::Framework::Graphics::VertexPositionColor>(192);
    
    for (int32_t i = 0; i < this->vertexBufferLeft->get_Length(); i++)
    {
        this->vertexBufferLeft[i].Color = ScreenWipe::WipeColor;
    }
}

void CurtainWipe::Render(System::SharedPtr<Monocle::Scene> scene)
{
    float num = (this->WipeIn ? Ease::CubeInOut : Ease::CubeInOut)(this->WipeIn ? (1.f - this->Percent) : this->Percent);
    float num2 = System::Math::Min(1.f, num / 0.3f);
    float num3 = System::Math::Max(0.f, System::Math::Min(1.f, (num - 0.1f) / 0.9f / 0.9f));
    Microsoft::Xna::Framework::Vector2 vector(0.f, 540.f * num2);
    Microsoft::Xna::Framework::Vector2 vector2 = Microsoft::Xna::Framework::Vector2(1920.f, 1592.f) / 2.f;
    Microsoft::Xna::Framework::Vector2 control = (vector + vector2) / 2.f + Microsoft::Xna::Framework::Vector2::get_UnitY() * 1080.f * 0.25f;
    Microsoft::Xna::Framework::Vector2 vector3(896.f + 200.f * num, -350.f + 256.f * num2);
    Microsoft::Xna::Framework::Vector2 point = SimpleCurve(vector, vector2, control).GetPoint(num3);
    Microsoft::Xna::Framework::Vector2 vector4(point.X + 64.f * num, 1080.f);
    int32_t i = 0;
    this->vertexBufferLeft[i++].Position = Microsoft::Xna::Framework::Vector3(-10.f, -10.f, 0.f);
    this->vertexBufferLeft[i++].Position = Microsoft::Xna::Framework::Vector3(vector3.X, -10.f, 0.f);
    this->vertexBufferLeft[i++].Position = Microsoft::Xna::Framework::Vector3(vector3.X, vector3.Y, 0.f);
    this->vertexBufferLeft[i++].Position = Microsoft::Xna::Framework::Vector3(-10.f, -10.f, 0.f);
    this->vertexBufferLeft[i++].Position = Microsoft::Xna::Framework::Vector3(-10.f, point.Y, 0.f);
    this->vertexBufferLeft[i++].Position = Microsoft::Xna::Framework::Vector3(point.X, point.Y, 0.f);
    this->vertexBufferLeft[i++].Position = Microsoft::Xna::Framework::Vector3(point.X, point.Y, 0.f);
    this->vertexBufferLeft[i++].Position = Microsoft::Xna::Framework::Vector3(-10.f, point.Y, 0.f);
    this->vertexBufferLeft[i++].Position = Microsoft::Xna::Framework::Vector3(-10.f, 1090.f, 0.f);
    this->vertexBufferLeft[i++].Position = Microsoft::Xna::Framework::Vector3(point.X, point.Y, 0.f);
    this->vertexBufferLeft[i++].Position = Microsoft::Xna::Framework::Vector3(-10.f, 1090.f, 0.f);
    this->vertexBufferLeft[i++].Position = Microsoft::Xna::Framework::Vector3(vector4.X, vector4.Y + 10.f, 0.f);
    int32_t num4 = i;
    Microsoft::Xna::Framework::Vector2 value = vector3;
    while (i < this->vertexBufferLeft->get_Length())
    {
        Microsoft::Xna::Framework::Vector2 point2 = SimpleCurve(vector3, point, (vector3 + point) / 2.f + Microsoft::Xna::Framework::Vector2(0.f, 384.f * num3)).GetPoint((float)(i - num4) / (float)(this->vertexBufferLeft->get_Length() - num4 - 3));
        this->vertexBufferLeft[i].Position = Microsoft::Xna::Framework::Vector3(-10.f, -10.f, 0.f);
        this->vertexBufferLeft[i + 1].Position = Microsoft::Xna::Framework::Vector3(value, 0.f);
        this->vertexBufferLeft[i + 2].Position = Microsoft::Xna::Framework::Vector3(point2, 0.f);
        value = point2;
        i += 3;
    }
    for (i = 0; i < this->vertexBufferLeft->get_Length(); i++)
    {
        this->vertexBufferRight[i] = this->vertexBufferLeft[i];
        this->vertexBufferRight[i].Position.X = 1920.f - this->vertexBufferRight[i].Position.X;
    }
    ScreenWipe::DrawPrimitives(this->vertexBufferLeft);
    ScreenWipe::DrawPrimitives(this->vertexBufferRight);
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CurtainWipe::GetSharedMembers(System::Object::shared_members_type& result) const
{
    ScreenWipe::GetSharedMembers(result);
    
    result.Add("Celeste::CurtainWipe::vertexBufferLeft", this->vertexBufferLeft);
    result.Add("Celeste::CurtainWipe::vertexBufferRight", this->vertexBufferRight);
}
#endif

} // namespace Celeste
