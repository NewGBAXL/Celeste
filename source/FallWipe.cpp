#include "FallWipe.h"

#include <cstdint>

#include "Monocle/Scene.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(4011651627u, ::Celeste::FallWipe, ThisTypeBaseTypesInfo);

FallWipe::FallWipe(System::SharedPtr<Monocle::Scene> scene, bool wipeIn, System::Action<> onComplete /* = nullptr*/)
    : ScreenWipe(scene, wipeIn, onComplete)
{
    this->vertexBuffer = System::MakeArray<Microsoft::Xna::Framework::Graphics::VertexPositionColor>(9);
    
    for (int32_t i = 0; i < this->vertexBuffer->get_Length(); i++)
    {
        this->vertexBuffer[i].Color = ScreenWipe::WipeColor;
    }
}

void FallWipe::Render(System::SharedPtr<Monocle::Scene> scene)
{
    float percent = this->Percent;
    Microsoft::Xna::Framework::Vector2 vector(960.f, 1080.f - 2160.f * percent);
    Microsoft::Xna::Framework::Vector2 vector2(-10.f, 2160.f * (1.f - percent));
    Microsoft::Xna::Framework::Vector2 vector3((float)Celeste::ScreenWipe::get_Right(), 2160.f * (1.f - percent));
    if (!this->WipeIn)
    {
        this->vertexBuffer[0].Position = Microsoft::Xna::Framework::Vector3(vector, 0.f);
        this->vertexBuffer[1].Position = Microsoft::Xna::Framework::Vector3(vector2, 0.f);
        this->vertexBuffer[2].Position = Microsoft::Xna::Framework::Vector3(vector3, 0.f);
        this->vertexBuffer[3].Position = Microsoft::Xna::Framework::Vector3(vector2, 0.f);
        this->vertexBuffer[4].Position = Microsoft::Xna::Framework::Vector3(vector3, 0.f);
        this->vertexBuffer[5].Position = Microsoft::Xna::Framework::Vector3(vector2.X, vector2.Y + 1080.f + 10.f, 0.f);
        this->vertexBuffer[6].Position = Microsoft::Xna::Framework::Vector3(vector3, 0.f);
        this->vertexBuffer[8].Position = Microsoft::Xna::Framework::Vector3(vector3.X, vector3.Y + 1080.f + 10.f, 0.f);
        this->vertexBuffer[7].Position = Microsoft::Xna::Framework::Vector3(vector2.X, vector2.Y + 1080.f + 10.f, 0.f);
    }
    else
    {
        this->vertexBuffer[0].Position = Microsoft::Xna::Framework::Vector3(vector2.X, vector.Y - 1080.f - 10.f, 0.f);
        this->vertexBuffer[1].Position = Microsoft::Xna::Framework::Vector3(vector3.X, vector.Y - 1080.f - 10.f, 0.f);
        this->vertexBuffer[2].Position = Microsoft::Xna::Framework::Vector3(vector, 0.f);
        this->vertexBuffer[3].Position = Microsoft::Xna::Framework::Vector3(vector2.X, vector.Y - 1080.f - 10.f, 0.f);
        this->vertexBuffer[4].Position = Microsoft::Xna::Framework::Vector3(vector, 0.f);
        this->vertexBuffer[5].Position = Microsoft::Xna::Framework::Vector3(vector2, 0.f);
        this->vertexBuffer[6].Position = Microsoft::Xna::Framework::Vector3(vector3.X, vector.Y - 1080.f - 10.f, 0.f);
        this->vertexBuffer[7].Position = Microsoft::Xna::Framework::Vector3(vector3, 0.f);
        this->vertexBuffer[8].Position = Microsoft::Xna::Framework::Vector3(vector, 0.f);
    }
    for (int32_t i = 0; i < this->vertexBuffer->get_Length(); i++)
    {
        this->vertexBuffer[i].Position.Y = 1080.f - this->vertexBuffer[i].Position.Y;
    }
    ScreenWipe::DrawPrimitives(this->vertexBuffer);
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void FallWipe::GetSharedMembers(System::Object::shared_members_type& result) const
{
    ScreenWipe::GetSharedMembers(result);
    
    result.Add("Celeste::FallWipe::vertexBuffer", this->vertexBuffer);
}
#endif

} // namespace Celeste
