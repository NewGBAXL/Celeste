#include "Monocle/EverythingRenderer.h"

#include <system/object.h>

#include "Monocle/Scene.h"
#include "Monocle/EntityList.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Commands_.h"
#include "Monocle/Camera.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(1907497167u, ::Monocle::EverythingRenderer, ThisTypeBaseTypesInfo);

EverythingRenderer::EverythingRenderer()
{
    this->BlendState = Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend;
    this->SamplerState = Microsoft::Xna::Framework::Graphics::SamplerState::LinearClamp;
    this->Camera = System::MakeObject<Monocle::Camera>();
}

void EverythingRenderer::BeforeRender(System::SharedPtr<Scene> scene)
{
}

void EverythingRenderer::Render(System::SharedPtr<Scene> scene)
{
    Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, this->BlendState, this->SamplerState, Microsoft::Xna::Framework::Graphics::DepthStencilState::None, Microsoft::Xna::Framework::Graphics::RasterizerState::CullNone, this->Effect, this->Camera->get_Matrix() * Engine::ScreenMatrix);
    scene->get_Entities()->Render();
    if (Engine::get_Commands()->Open)
    {
        scene->get_Entities()->DebugRender(this->Camera);
    }
    Draw::get_SpriteBatch()->End();
}

void EverythingRenderer::AfterRender(System::SharedPtr<Scene> scene)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void EverythingRenderer::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Renderer::GetSharedMembers(result);
    
    result.Add("Monocle::EverythingRenderer::BlendState", this->BlendState);
    result.Add("Monocle::EverythingRenderer::SamplerState", this->SamplerState);
    result.Add("Monocle::EverythingRenderer::Effect", this->Effect);
    result.Add("Monocle::EverythingRenderer::Camera", this->Camera);
}
#endif

} // namespace Monocle
