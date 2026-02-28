#include "Monocle/Renderer.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(320827356u, ::Monocle::Renderer, ThisTypeBaseTypesInfo);

void Renderer::Update(System::SharedPtr<Scene> scene)
{
}

void Renderer::BeforeRender(System::SharedPtr<Scene> scene)
{
}

void Renderer::Render(System::SharedPtr<Scene> scene)
{
}

void Renderer::AfterRender(System::SharedPtr<Scene> scene)
{
}

Renderer::Renderer() : Visible(true)
{
}

} // namespace Monocle
