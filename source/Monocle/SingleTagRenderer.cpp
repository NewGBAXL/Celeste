#include "Monocle/SingleTagRenderer.h"

#include <system/object.h>

#include "Monocle/Scene.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Commands_.h"
#include "Monocle/Camera.h"
#include "Monocle/BitTag.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(3090316156u, ::Monocle::SingleTagRenderer, ThisTypeBaseTypesInfo);

SingleTagRenderer::SingleTagRenderer(System::SharedPtr<BitTag> tag)
{
    this->Tag = tag;
    this->BlendState = Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend;
    this->SamplerState = Microsoft::Xna::Framework::Graphics::SamplerState::LinearClamp;
    this->Camera = System::MakeObject<Monocle::Camera>();
}

void SingleTagRenderer::BeforeRender(System::SharedPtr<Scene> scene)
{
}

void SingleTagRenderer::Render(System::SharedPtr<Scene> scene)
{
    Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, this->BlendState, this->SamplerState, Microsoft::Xna::Framework::Graphics::DepthStencilState::None, Microsoft::Xna::Framework::Graphics::RasterizerState::CullNone, this->Effect, this->Camera->get_Matrix() * Engine::ScreenMatrix);
    
    {
        auto entity_enumerator = (scene->idx_get(this->Tag))->GetEnumerator();
        while (entity_enumerator->MoveNext())
        {
            auto&& entity = entity_enumerator->get_Current();
            
            if (entity->Visible)
            {
                entity->Render();
            }
        }
    }
    if (Engine::get_Commands()->Open)
    {
        auto entity2_enumerator = (scene->idx_get(this->Tag))->GetEnumerator();
        while (entity2_enumerator->MoveNext())
        {
            auto&& entity2 = entity2_enumerator->get_Current();
            
            entity2->DebugRender(this->Camera);
        }
    }
    Draw::get_SpriteBatch()->End();
}

void SingleTagRenderer::AfterRender(System::SharedPtr<Scene> scene)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void SingleTagRenderer::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Renderer::GetSharedMembers(result);
    
    result.Add("Monocle::SingleTagRenderer::Tag", this->Tag);
    result.Add("Monocle::SingleTagRenderer::BlendState", this->BlendState);
    result.Add("Monocle::SingleTagRenderer::SamplerState", this->SamplerState);
    result.Add("Monocle::SingleTagRenderer::Effect", this->Effect);
    result.Add("Monocle::SingleTagRenderer::Camera", this->Camera);
}
#endif

} // namespace Monocle
