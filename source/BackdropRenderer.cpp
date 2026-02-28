#include "BackdropRenderer.h"

#include "Parallax.h"
#include "Monocle/Scene.h"
#include "Monocle/Draw.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2092241314u, ::Celeste::BackdropRenderer, ThisTypeBaseTypesInfo);

void BackdropRenderer::BeforeRender(System::SharedPtr<Monocle::Scene> scene)
{
    auto backdrop_enumerator = (this->Backdrops)->GetEnumerator();
    while (backdrop_enumerator->MoveNext())
    {
        auto&& backdrop = backdrop_enumerator->get_Current();
        
        backdrop->BeforeRender(scene);
    }
}

void BackdropRenderer::Update(System::SharedPtr<Monocle::Scene> scene)
{
    auto backdrop_enumerator = (this->Backdrops)->GetEnumerator();
    while (backdrop_enumerator->MoveNext())
    {
        auto&& backdrop = backdrop_enumerator->get_Current();
        
        backdrop->Update(scene);
    }
}

void BackdropRenderer::Ended(System::SharedPtr<Monocle::Scene> scene)
{
    auto backdrop_enumerator = (this->Backdrops)->GetEnumerator();
    while (backdrop_enumerator->MoveNext())
    {
        auto&& backdrop = backdrop_enumerator->get_Current();
        
        backdrop->Ended(scene);
    }
}

void BackdropRenderer::StartSpritebatch(System::SharedPtr<Microsoft::Xna::Framework::Graphics::BlendState> blendState)
{
    if (!this->usingSpritebatch)
    {
        Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, blendState, Microsoft::Xna::Framework::Graphics::SamplerState::PointClamp, Microsoft::Xna::Framework::Graphics::DepthStencilState::None, Microsoft::Xna::Framework::Graphics::RasterizerState::CullNone, nullptr, this->Matrix);
    }
    this->usingSpritebatch = true;
}

void BackdropRenderer::EndSpritebatch()
{
    if (this->usingSpritebatch)
    {
        Draw::get_SpriteBatch()->End();
    }
    this->usingSpritebatch = false;
}

void BackdropRenderer::Render(System::SharedPtr<Monocle::Scene> scene)
{
    System::SharedPtr<Microsoft::Xna::Framework::Graphics::BlendState> blendState = Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend;
    
    {
        auto backdrop_enumerator = (this->Backdrops)->GetEnumerator();
        while (backdrop_enumerator->MoveNext())
        {
            auto&& backdrop = backdrop_enumerator->get_Current();
            
            if (backdrop->Visible)
            {
                if (System::ObjectExt::Is<Parallax>(backdrop) && (System::AsCast<Celeste::Parallax>(backdrop))->BlendState != blendState)
                {
                    this->EndSpritebatch();
                    blendState = (System::AsCast<Celeste::Parallax>(backdrop))->BlendState;
                }
                if (backdrop->UseSpritebatch && !this->usingSpritebatch)
                {
                    this->StartSpritebatch(blendState);
                }
                if (!backdrop->UseSpritebatch && this->usingSpritebatch)
                {
                    this->EndSpritebatch();
                }
                backdrop->Render(scene);
            }
        }
    }
    if (this->Fade > 0.f)
    {
        Draw::Rect(-10.f, -10.f, 340.f, 200.f, this->FadeColor * this->Fade);
    }
    this->EndSpritebatch();
}

BackdropRenderer::BackdropRenderer() : Matrix(Microsoft::Xna::Framework::Matrix::get_Identity())
    , Backdrops(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Backdrop>>>()), Fade(0)
    , FadeColor(Microsoft::Xna::Framework::Color::get_Black()), usingSpritebatch(false)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void BackdropRenderer::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Renderer::GetSharedMembers(result);
    
    result.Add("Celeste::BackdropRenderer::Matrix", this->Matrix);
    result.Add("Celeste::BackdropRenderer::Backdrops", this->Backdrops);
    result.Add("Celeste::BackdropRenderer::FadeColor", this->FadeColor);
}
#endif

} // namespace Celeste
