#include "Overlay.h"

#include <system/scope_guard.h>

#include "Tags.h"
#include "Monocle/Scene.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/BitTag.h"
#include "IOverlayHandler.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(399779975u, ::Celeste::Overlay, ThisTypeBaseTypesInfo);

Overlay::Overlay() : Fade(0), XboxOverlay(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::HUD));
    Monocle::Entity::set_Depth(-100000);
}

void Overlay::Added(System::SharedPtr<Monocle::Scene> scene)
{
    System::SharedPtr<IOverlayHandler> overlayHandler = System::AsCast<Celeste::IOverlayHandler>(scene);
    if (overlayHandler != nullptr)
    {
        overlayHandler->set_Overlay(System::MakeSharedPtr(this));
    }
    Monocle::Entity::Added(scene);
}

void Overlay::Removed(System::SharedPtr<Monocle::Scene> scene)
{
    System::SharedPtr<IOverlayHandler> overlayHandler = System::AsCast<Celeste::IOverlayHandler>(scene);
    if (overlayHandler != nullptr && overlayHandler->get_Overlay() == this)
    {
        overlayHandler->set_Overlay(nullptr);
    }
    Monocle::Entity::Removed(scene);
}

System::SharedPtr<System::Collections::IEnumerator> Overlay::FadeIn()
{
    while (this->Fade < 1.f)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
        this->Fade += Engine::get_DeltaTime() * 4.f;
    }
    this->Fade = 1.f;
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> Overlay::FadeOut()
{
    while (this->Fade > 0.f)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
        this->Fade -= Engine::get_DeltaTime() * 4.f;
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void Overlay::RenderFade()
{
    Draw::Rect(-10.f, -10.f, 1940.f, 1100.f, Microsoft::Xna::Framework::Color::get_Black() * Ease::CubeInOut(this->Fade) * 0.95f);
}

Overlay::~Overlay()
{
}

} // namespace Celeste
