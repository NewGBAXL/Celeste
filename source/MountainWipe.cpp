#include "MountainWipe.h"

#include "Monocle/Scene.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2612215133u, ::Celeste::MountainWipe, ThisTypeBaseTypesInfo);

MountainWipe::MountainWipe(System::SharedPtr<Monocle::Scene> scene, bool wipeIn, System::Action<> onComplete /* = nullptr*/)
    : ScreenWipe(scene, wipeIn, onComplete)
{
    this->vertexBuffer = System::MakeArray<Microsoft::Xna::Framework::Graphics::VertexPositionColor>(9);
    
    for (int32_t i = 0; i < this->vertexBuffer->get_Length(); i++)
    {
        this->vertexBuffer[i].Color = ScreenWipe::WipeColor;
    }
}

void MountainWipe::Render(System::SharedPtr<Monocle::Scene> scene)
{
    float percent = this->Percent;
    int32_t num = 1080;
    Microsoft::Xna::Framework::Vector2 vector(960.f, (float)num - (float)(num * 2) * percent);
    Microsoft::Xna::Framework::Vector2 vector2(-10.f, (float)(num * 2) * (1.f - percent));
    Microsoft::Xna::Framework::Vector2 vector3((float)Celeste::ScreenWipe::get_Right(), (float)(num * 2) * (1.f - percent));
    if (!this->WipeIn)
    {
        this->vertexBuffer[0].Position = Microsoft::Xna::Framework::Vector3(vector, 0.f);
        this->vertexBuffer[1].Position = Microsoft::Xna::Framework::Vector3(vector2, 0.f);
        this->vertexBuffer[2].Position = Microsoft::Xna::Framework::Vector3(vector3, 0.f);
        this->vertexBuffer[3].Position = Microsoft::Xna::Framework::Vector3(vector2, 0.f);
        this->vertexBuffer[4].Position = Microsoft::Xna::Framework::Vector3(vector3, 0.f);
        this->vertexBuffer[5].Position = Microsoft::Xna::Framework::Vector3(vector2.X, vector2.Y + (float)num + 10.f, 0.f);
        this->vertexBuffer[6].Position = Microsoft::Xna::Framework::Vector3(vector3, 0.f);
        this->vertexBuffer[8].Position = Microsoft::Xna::Framework::Vector3(vector3.X, vector3.Y + (float)num + 10.f, 0.f);
        this->vertexBuffer[7].Position = Microsoft::Xna::Framework::Vector3(vector2.X, vector2.Y + (float)num + 10.f, 0.f);
    }
    else
    {
        this->vertexBuffer[0].Position = Microsoft::Xna::Framework::Vector3(vector2.X, vector.Y - (float)num - 10.f, 0.f);
        this->vertexBuffer[1].Position = Microsoft::Xna::Framework::Vector3(vector3.X, vector.Y - (float)num - 10.f, 0.f);
        this->vertexBuffer[2].Position = Microsoft::Xna::Framework::Vector3(vector, 0.f);
        this->vertexBuffer[3].Position = Microsoft::Xna::Framework::Vector3(vector2.X, vector.Y - (float)num - 10.f, 0.f);
        this->vertexBuffer[4].Position = Microsoft::Xna::Framework::Vector3(vector, 0.f);
        this->vertexBuffer[5].Position = Microsoft::Xna::Framework::Vector3(vector2, 0.f);
        this->vertexBuffer[6].Position = Microsoft::Xna::Framework::Vector3(vector3.X, vector.Y - (float)num - 10.f, 0.f);
        this->vertexBuffer[7].Position = Microsoft::Xna::Framework::Vector3(vector3, 0.f);
        this->vertexBuffer[8].Position = Microsoft::Xna::Framework::Vector3(vector, 0.f);
    }
    ScreenWipe::DrawPrimitives(this->vertexBuffer);
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void MountainWipe::GetSharedMembers(System::Object::shared_members_type& result) const
{
    ScreenWipe::GetSharedMembers(result);
    
    result.Add("Celeste::MountainWipe::vertexBuffer", this->vertexBuffer);
}
#endif

} // namespace Celeste
