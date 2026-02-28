#include "Monocle/TagExcludeRenderer.h"

#include <system/object.h>

#include "Monocle/Scene.h"
#include "Monocle/EntityList.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Commands_.h"
#include "Monocle/Camera.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(4071295868u, ::Monocle::TagExcludeRenderer, ThisTypeBaseTypesInfo);

TagExcludeRenderer::TagExcludeRenderer(int32_t excludeTag) : ExcludeTag(0)
{
    this->ExcludeTag = excludeTag;
    this->BlendState = Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend;
    this->SamplerState = Microsoft::Xna::Framework::Graphics::SamplerState::LinearClamp;
    this->Camera = System::MakeObject<Monocle::Camera>();
}

void TagExcludeRenderer::BeforeRender(System::SharedPtr<Scene> scene)
{
}

void TagExcludeRenderer::Render(System::SharedPtr<Scene> scene)
{
    Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, this->BlendState, this->SamplerState, Microsoft::Xna::Framework::Graphics::DepthStencilState::None, Microsoft::Xna::Framework::Graphics::RasterizerState::CullNone, this->Effect, this->Camera->get_Matrix() * Engine::ScreenMatrix);
    
    {
        auto entity_enumerator = (scene->get_Entities())->GetEnumerator();
        while (entity_enumerator->MoveNext())
        {
            auto&& entity = entity_enumerator->get_Current();
            
            if (entity->Visible && (entity->get_Tag() & this->ExcludeTag) == 0)
            {
                entity->Render();
            }
        }
    }
    if (Engine::get_Commands()->Open)
    {
        auto entity2_enumerator = (scene->get_Entities())->GetEnumerator();
        while (entity2_enumerator->MoveNext())
        {
            auto&& entity2 = entity2_enumerator->get_Current();
            
            if ((entity2->get_Tag() & this->ExcludeTag) == 0)
            {
                entity2->DebugRender(this->Camera);
            }
        }
    }
    Draw::get_SpriteBatch()->End();
}

void TagExcludeRenderer::AfterRender(System::SharedPtr<Scene> scene)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void TagExcludeRenderer::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Renderer::GetSharedMembers(result);
    
    result.Add("Monocle::TagExcludeRenderer::BlendState", this->BlendState);
    result.Add("Monocle::TagExcludeRenderer::SamplerState", this->SamplerState);
    result.Add("Monocle::TagExcludeRenderer::Effect", this->Effect);
    result.Add("Monocle::TagExcludeRenderer::Camera", this->Camera);
}
#endif

} // namespace Monocle
