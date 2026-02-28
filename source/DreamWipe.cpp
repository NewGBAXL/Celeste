#include "DreamWipe.h"

#include <system/scope_guard.h>
#include <system/random.h>

#include "Monocle/Scene.h"
#include "Monocle/Engine.h"
#include "Monocle/Calc.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1368674449u, ::Celeste::DreamWipe::Circle, ThisTypeBaseTypesInfo);

DreamWipe::Circle::Circle() : Radius(0), Delay(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void DreamWipe::Circle::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::DreamWipe::Circle::Position", this->Position);
}
#endif


RTTI_INFO_IMPL_HASH(3063761473u, ::Celeste::DreamWipe, ThisTypeBaseTypesInfo);

const int32_t DreamWipe::circleSegments = 32;
const float DreamWipe::circleFillSpeed = 400.f;
System::ArrayPtr<DreamWipe::Circle> DreamWipe::circles;
System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> DreamWipe::vertexBuffer;

DreamWipe::DreamWipe(System::SharedPtr<Monocle::Scene> scene, bool wipeIn, System::Action<> onComplete /* = nullptr*/)
    : ScreenWipe(scene, wipeIn, onComplete), circleColumns(15), circleRows(8)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    if (DreamWipe::vertexBuffer == nullptr)
    {
        DreamWipe::vertexBuffer = System::MakeArray<Microsoft::Xna::Framework::Graphics::VertexPositionColor>((this->circleColumns + 2) * (this->circleRows + 2) * 32 * 3);
    }
    if (DreamWipe::circles == nullptr)
    {
        DreamWipe::circles = System::MakeArray<Celeste::DreamWipe::Circle>((this->circleColumns + 2) * (this->circleRows + 2));
    }
    for (int32_t i = 0; i < DreamWipe::vertexBuffer->get_Length(); i++)
    {
        DreamWipe::vertexBuffer[i].Color = ScreenWipe::WipeColor;
    }
    int32_t num = 1920 / this->circleColumns;
    int32_t num2 = 1080 / this->circleRows;
    int32_t j = 0;
    int32_t num3 = 0;
    while (j < this->circleColumns + 2)
    {
        for (int32_t k = 0; k < this->circleRows + 2; k++)
        {
            DreamWipe::circles[num3].Position = Microsoft::Xna::Framework::Vector2(((float)(j - 1) + 0.2f + Calc::NextFloat(Calc::Random, 0.6f)) * (float)num, ((float)(k - 1) + 0.2f + Calc::NextFloat(Calc::Random, 0.6f)) * (float)num2);
            DreamWipe::circles[num3].Delay = Calc::NextFloat(Calc::Random, 0.05f) + (float)(this->WipeIn ? (this->circleColumns - j) : j) * 0.018f;
            DreamWipe::circles[num3].Radius = (this->WipeIn ? (400.f * (this->Duration - DreamWipe::circles[num3].Delay)) : 0.f);
            num3++;
        }
        j++;
    }
}

void DreamWipe::Update(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::ScreenWipe::Update(scene);
    for (int32_t i = 0; i < DreamWipe::circles->get_Length(); i++)
    {
        if (!this->WipeIn)
        {
            System::ArrayPtr<DreamWipe::Circle> array = DreamWipe::circles;
            int32_t num = i;
            array[num].Delay = array[num].Delay - Engine::get_DeltaTime();
            if (DreamWipe::circles[i].Delay <= 0.f)
            {
                System::ArrayPtr<DreamWipe::Circle> array2 = DreamWipe::circles;
                int32_t num2 = i;
                array2[num2].Radius = array2[num2].Radius + Engine::get_DeltaTime() * 400.f;
            }
        }
        else if (DreamWipe::circles[i].Radius > 0.f)
        {
            System::ArrayPtr<DreamWipe::Circle> array3 = DreamWipe::circles;
            int32_t num3 = i;
            array3[num3].Radius = array3[num3].Radius - Engine::get_DeltaTime() * 400.f;
        }
        else
        {
            DreamWipe::circles[i].Radius = 0.f;
        }
    }
}

void DreamWipe::Render(System::SharedPtr<Monocle::Scene> scene)
{
    int32_t num = 0;
    for (int32_t i = 0; i < DreamWipe::circles->get_Length(); i++)
    {
        DreamWipe::Circle circle = DreamWipe::circles[i];
        Microsoft::Xna::Framework::Vector2 value(1.f, 0.f);
        for (float num2 = 0.f; num2 < 32.f; num2 += 1.f)
        {
            Microsoft::Xna::Framework::Vector2 vector = Calc::AngleToVector((num2 + 1.f) / 32.f * 6.2831855f, 1.f);
            DreamWipe::vertexBuffer[num++].Position = Microsoft::Xna::Framework::Vector3(circle.Position, 0.f);
            DreamWipe::vertexBuffer[num++].Position = Microsoft::Xna::Framework::Vector3(circle.Position + value * circle.Radius, 0.f);
            DreamWipe::vertexBuffer[num++].Position = Microsoft::Xna::Framework::Vector3(circle.Position + vector * circle.Radius, 0.f);
            value = vector;
        }
    }
    ScreenWipe::DrawPrimitives(DreamWipe::vertexBuffer);
}

} // namespace Celeste
