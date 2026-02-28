#include "WindWipe.h"

#include "Monocle/Scene.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2174156376u, ::Celeste::WindWipe, ThisTypeBaseTypesInfo);

WindWipe::WindWipe(System::SharedPtr<Monocle::Scene> scene, bool wipeIn, System::Action<> onComplete /* = nullptr*/)
    : ScreenWipe(scene, wipeIn, onComplete), t(0), columns(0), rows(0)
{
    this->t = 40;
    this->columns = 1920 / this->t + 1;
    this->rows = 1080 / this->t + 1;
    this->vertexBuffer = System::MakeArray<Microsoft::Xna::Framework::Graphics::VertexPositionColor>(this->columns * this->rows * 6);
    for (int32_t i = 0; i < this->vertexBuffer->get_Length(); i++)
    {
        this->vertexBuffer[i].Color = ScreenWipe::WipeColor;
    }
}

void WindWipe::Render(System::SharedPtr<Monocle::Scene> scene)
{
    float num = (float)(this->columns * this->rows);
    int32_t num2 = 0;
    for (int32_t i = 0; i < this->columns; i++)
    {
        for (int32_t j = 0; j < this->rows; j++)
        {
            int32_t num3 = this->WipeIn ? (this->columns - i - 1) : i;
            float num4 = (float)((j + num3 % 2) % 2 * (this->rows + j / 2) + (j + num3 % 2 + 1) % 2 * (j / 2) + num3 * this->rows) / num * 0.5f;
            float num5 = num4 + 300.f / num;
            float num6 = (System::Math::Max(num4, System::Math::Min(num5, this->WipeIn ? (1.f - this->Percent) : this->Percent)) - num4) / (num5 - num4);
            float num7 = ((float)i - 0.5f) * (float)this->t;
            float num8 = ((float)j - 0.5f) * (float)this->t - (float)this->t * 0.5f * num6;
            float x = num7 + (float)this->t;
            float y = num8 + (float)this->t * num6;
            this->vertexBuffer[num2].Position = Microsoft::Xna::Framework::Vector3(num7, num8, 0.f);
            this->vertexBuffer[num2 + 1].Position = Microsoft::Xna::Framework::Vector3(x, num8, 0.f);
            this->vertexBuffer[num2 + 2].Position = Microsoft::Xna::Framework::Vector3(num7, y, 0.f);
            this->vertexBuffer[num2 + 3].Position = Microsoft::Xna::Framework::Vector3(x, num8, 0.f);
            this->vertexBuffer[num2 + 4].Position = Microsoft::Xna::Framework::Vector3(x, y, 0.f);
            this->vertexBuffer[num2 + 5].Position = Microsoft::Xna::Framework::Vector3(num7, y, 0.f);
            num2 += 6;
        }
    }
    ScreenWipe::DrawPrimitives(this->vertexBuffer);
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void WindWipe::GetSharedMembers(System::Object::shared_members_type& result) const
{
    ScreenWipe::GetSharedMembers(result);
    
    result.Add("Celeste::WindWipe::vertexBuffer", this->vertexBuffer);
}
#endif

} // namespace Celeste
