#include "GameplayRenderer.h"

#include <system/scope_guard.h>
#include <system/object.h>
#include <cstdint>

#include "Tags.h"
#include "Monocle/Scene.h"
#include "Monocle/EntityList.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Commands_.h"
#include "Monocle/Camera.h"
#include "Monocle/BitTag.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3717932370u, ::Celeste::GameplayRenderer, ThisTypeBaseTypesInfo);

System::SharedPtr<GameplayRenderer> GameplayRenderer::instance;

GameplayRenderer::GameplayRenderer()
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    GameplayRenderer::instance = System::MakeSharedPtr(this);
    this->Camera = System::MakeObject<Monocle::Camera>(320, 180);
}

void GameplayRenderer::Begin()
{
    Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend, Microsoft::Xna::Framework::Graphics::SamplerState::PointWrap, Microsoft::Xna::Framework::Graphics::DepthStencilState::None, Microsoft::Xna::Framework::Graphics::RasterizerState::CullNone, nullptr, GameplayRenderer::instance->Camera->get_Matrix());
}

void GameplayRenderer::Render(System::SharedPtr<Monocle::Scene> scene)
{
    GameplayRenderer::Begin();
    scene->get_Entities()->RenderExcept(BitTag::to_Int32(Tags::HUD));
    if (Engine::get_Commands()->Open)
    {
        scene->get_Entities()->DebugRender(this->Camera);
    }
    GameplayRenderer::End();
}

void GameplayRenderer::End()
{
    Draw::get_SpriteBatch()->End();
}

GameplayRenderer::~GameplayRenderer()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void GameplayRenderer::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Renderer::GetSharedMembers(result);
    
    result.Add("Celeste::GameplayRenderer::Camera", this->Camera);
}
#endif

} // namespace Celeste
