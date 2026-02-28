#include "ParticleRenderer.h"

#include <system/scope_guard.h>
#include <system/collections/list.h>

#include "Monocle/Scene.h"
#include "Monocle/ParticleSystem.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(980737586u, ::Celeste::ParticleRenderer, ThisTypeBaseTypesInfo);

ParticleRenderer::ParticleRenderer(const System::ArrayPtr<System::SharedPtr<Monocle::ParticleSystem>>& system)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Systems = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<ParticleSystem>>>();
    this->Systems->AddRange(system);
}

void ParticleRenderer::Update(System::SharedPtr<Monocle::Scene> scene)
{
    
    {
        auto particleSystem_enumerator = (this->Systems)->GetEnumerator();
        while (particleSystem_enumerator->MoveNext())
        {
            auto&& particleSystem = particleSystem_enumerator->get_Current();
            
            particleSystem->Update();
        }
    }
    Monocle::Renderer::Update(scene);
}

void ParticleRenderer::Render(System::SharedPtr<Monocle::Scene> scene)
{
    Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend, Microsoft::Xna::Framework::Graphics::SamplerState::LinearClamp, Microsoft::Xna::Framework::Graphics::DepthStencilState::None, Microsoft::Xna::Framework::Graphics::RasterizerState::CullNone, nullptr, Engine::ScreenMatrix);
    
    {
        auto particleSystem_enumerator = (this->Systems)->GetEnumerator();
        while (particleSystem_enumerator->MoveNext())
        {
            auto&& particleSystem = particleSystem_enumerator->get_Current();
            
            particleSystem->Render();
        }
    }
    Draw::get_SpriteBatch()->End();
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void ParticleRenderer::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Renderer::GetSharedMembers(result);
    
    result.Add("Celeste::ParticleRenderer::Systems", this->Systems);
}
#endif

} // namespace Celeste
