#include "AngledWipe.h"

#include <system/math.h>

#include "Monocle/Scene.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3443678337u, ::Celeste::AngledWipe, ThisTypeBaseTypesInfo);

const int32_t AngledWipe::rows = 6;
const float AngledWipe::angleSize = 64.f;

AngledWipe::AngledWipe(System::SharedPtr<Monocle::Scene> scene, bool wipeIn, System::Action<> onComplete /* = nullptr*/)
    : ScreenWipe(scene, wipeIn, onComplete)
{
    this->vertexBuffer = System::MakeArray<Microsoft::Xna::Framework::Graphics::VertexPositionColor>(36);
    
    for (int32_t i = 0; i < this->vertexBuffer->get_Length(); i++)
    {
        this->vertexBuffer[i].Color = ScreenWipe::WipeColor;
    }
}

void AngledWipe::Render(System::SharedPtr<Monocle::Scene> scene)
{
    float num = 183.33333f;
    float num2 = -64.f;
    float num3 = 1984.f;
    for (int32_t i = 0; i < 6; i++)
    {
        int32_t num4 = i * 6;
        float num5 = num2;
        float num6 = -10.f + (float)i * num;
        float num7 = 0.f;
        float num8 = (float)i / 6.f;
        float num9 = (this->WipeIn ? (1.f - num8) : num8) * 0.3f;
        if (this->Percent > num9)
        {
            num7 = System::Math::Min(1.f, (this->Percent - num9) / 0.7f);
        }
        if (this->WipeIn)
        {
            num7 = 1.f - num7;
        }
        float num10 = num3 * num7;
        this->vertexBuffer[num4].Position = Microsoft::Xna::Framework::Vector3(num5, num6, 0.f);
        this->vertexBuffer[num4 + 1].Position = Microsoft::Xna::Framework::Vector3(num5 + num10, num6, 0.f);
        this->vertexBuffer[num4 + 2].Position = Microsoft::Xna::Framework::Vector3(num5, num6 + num, 0.f);
        this->vertexBuffer[num4 + 3].Position = Microsoft::Xna::Framework::Vector3(num5 + num10, num6, 0.f);
        this->vertexBuffer[num4 + 4].Position = Microsoft::Xna::Framework::Vector3(num5 + num10 + 64.f, num6 + num, 0.f);
        this->vertexBuffer[num4 + 5].Position = Microsoft::Xna::Framework::Vector3(num5, num6 + num, 0.f);
    }
    if (this->WipeIn)
    {
        for (int32_t j = 0; j < this->vertexBuffer->get_Length(); j++)
        {
            this->vertexBuffer[j].Position.X = 1920.f - this->vertexBuffer[j].Position.X;
            this->vertexBuffer[j].Position.Y = 1080.f - this->vertexBuffer[j].Position.Y;
        }
    }
    ScreenWipe::DrawPrimitives(this->vertexBuffer);
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void AngledWipe::GetSharedMembers(System::Object::shared_members_type& result) const
{
    ScreenWipe::GetSharedMembers(result);
    
    result.Add("Celeste::AngledWipe::vertexBuffer", this->vertexBuffer);
}
#endif

} // namespace Celeste
