#include "FadeWipe.h"

#include <cstdint>

#include "Monocle/Scene.h"
#include "Monocle/Ease.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1648578348u, ::Celeste::FadeWipe, ThisTypeBaseTypesInfo);

FadeWipe::FadeWipe(System::SharedPtr<Monocle::Scene> scene, bool wipeIn, System::Action<> onComplete /* = nullptr*/)
    : ScreenWipe(scene, wipeIn, onComplete)
{
    this->vertexBuffer = System::MakeArray<Microsoft::Xna::Framework::Graphics::VertexPositionColor>(6);
    
}

void FadeWipe::Update(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::ScreenWipe::Update(scene);
    if (this->OnUpdate != nullptr)
    {
        this->OnUpdate(this->Percent);
    }
}

void FadeWipe::Render(System::SharedPtr<Monocle::Scene> scene)
{
    Microsoft::Xna::Framework::Color color = ScreenWipe::WipeColor * (this->WipeIn ? (1.f - Ease::CubeIn(this->Percent)) : Ease::CubeOut(this->Percent));
    this->vertexBuffer[0].Color = color;
    this->vertexBuffer[0].Position = Microsoft::Xna::Framework::Vector3(-10.f, -10.f, 0.f);
    this->vertexBuffer[1].Color = color;
    this->vertexBuffer[1].Position = Microsoft::Xna::Framework::Vector3((float)Celeste::ScreenWipe::get_Right(), -10.f, 0.f);
    this->vertexBuffer[2].Color = color;
    this->vertexBuffer[2].Position = Microsoft::Xna::Framework::Vector3(-10.f, (float)Celeste::ScreenWipe::get_Bottom(), 0.f);
    this->vertexBuffer[3].Color = color;
    this->vertexBuffer[3].Position = Microsoft::Xna::Framework::Vector3((float)Celeste::ScreenWipe::get_Right(), -10.f, 0.f);
    this->vertexBuffer[4].Color = color;
    this->vertexBuffer[4].Position = Microsoft::Xna::Framework::Vector3((float)Celeste::ScreenWipe::get_Right(), (float)Celeste::ScreenWipe::get_Bottom(), 0.f);
    this->vertexBuffer[5].Color = color;
    this->vertexBuffer[5].Position = Microsoft::Xna::Framework::Vector3(-10.f, (float)Celeste::ScreenWipe::get_Bottom(), 0.f);
    ScreenWipe::DrawPrimitives(this->vertexBuffer);
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void FadeWipe::GetSharedMembers(System::Object::shared_members_type& result) const
{
    ScreenWipe::GetSharedMembers(result);
    
    result.Add("Celeste::FadeWipe::OnUpdate", this->OnUpdate);
    result.Add("Celeste::FadeWipe::vertexBuffer", this->vertexBuffer);
}
#endif

} // namespace Celeste
