#include "ScreenWipe.h"

#include <system/scope_guard.h>

#include "Monocle/Scene.h"
#include "Monocle/Engine.h"
#include "Monocle/Calc.h"
#include "Level.h"
#include "GFX.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(18001564u, ::Celeste::ScreenWipe, ThisTypeBaseTypesInfo);

Microsoft::Xna::Framework::Color ScreenWipe::WipeColor = Microsoft::Xna::Framework::Color::get_Black();
const int32_t ScreenWipe::Left = -10;
const int32_t ScreenWipe::Top = -10;

int32_t ScreenWipe::get_Right()
{
    return 1930;
}

int32_t ScreenWipe::get_Bottom()
{
    return 1090;
}

ScreenWipe::ScreenWipe(System::SharedPtr<Monocle::Scene> scene, bool wipeIn, System::Action<> onComplete /* = nullptr*/)
    : WipeIn(false), Percent(0), Completed(false), Duration(0.5f), EndTimer(0), ending(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Scene = scene;
    this->WipeIn = wipeIn;
    if (System::ObjectExt::Is<Level>(this->Scene))
    {
        (System::AsCast<Celeste::Level>(this->Scene))->Wipe = System::MakeSharedPtr(this);
    }
    this->Scene->Add(System::MakeSharedPtr(this));
    this->OnComplete = onComplete;
}

System::SharedPtr<System::Collections::IEnumerator> ScreenWipe::Wait()
{
    while (this->Percent < 1.f)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void ScreenWipe::Update(System::SharedPtr<Monocle::Scene> scene)
{
    if (this->Completed)
    {
        if (!this->ending)
        {
            this->ending = true;
            scene->Remove(System::MakeSharedPtr(this));
            if (System::ObjectExt::Is<Level>(scene) && (System::AsCast<Celeste::Level>(scene))->Wipe == this)
            {
                (System::AsCast<Celeste::Level>(scene))->Wipe.reset();
            }
            if (this->OnComplete != nullptr)
            {
                this->OnComplete();
            }
        }
        return;
    }
    if (this->Percent < 1.f)
    {
        this->Percent = Calc::Approach(this->Percent, 1.f, Engine::get_RawDeltaTime() / this->Duration);
        return;
    }
    if (this->EndTimer > 0.f)
    {
        this->EndTimer -= Engine::get_RawDeltaTime();
        return;
    }
    this->Completed = true;
}

void ScreenWipe::Cancel()
{
    this->Scene->Remove(System::MakeSharedPtr(this));
    if (System::ObjectExt::Is<Level>(this->Scene))
    {
        (System::AsCast<Celeste::Level>(this->Scene))->Wipe.reset();
    }
}

void ScreenWipe::DrawPrimitives(System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> vertices)
{
    GFX::DrawVertices<Microsoft::Xna::Framework::Graphics::VertexPositionColor>(Microsoft::Xna::Framework::Matrix::CreateScale((float)Engine::get_Graphics()->get_GraphicsDevice()->get_Viewport().get_Width() / 1920.f), vertices, vertices->get_Length(), nullptr, nullptr);
}

ScreenWipe::~ScreenWipe()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void ScreenWipe::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Renderer::GetSharedMembers(result);
    
    result.Add("Celeste::ScreenWipe::Scene", this->Scene);
    result.Add("Celeste::ScreenWipe::OnComplete", this->OnComplete);
}
#endif

} // namespace Celeste
