#include "DustEdges.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/object_ext.h>
#include <system/math.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator.h>
#include <system/array.h>

#include "Tags.h"
#include "Monocle/VirtualTexture.h"
#include "Monocle/VirtualRenderTarget.h"
#include "Monocle/VirtualContent.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Component.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Level.h"
#include "GFX.h"
#include "GameplayBuffers.h"
#include "DustStyles.h"
#include "DustEdge.h"
#include "BeforeRenderHook.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3126411803u, ::Celeste::DustEdges, ThisTypeBaseTypesInfo);

int32_t DustEdges::DustGraphicEstabledCounter = 0;

DustEdges::DustEdges() : hasDust(false), noiseEase(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::AddTag(BitTag::to_Int32(Tags::Global) | BitTag::to_Int32(Tags::TransitionUpdate));
    Monocle::Entity::set_Depth(-48);
    Monocle::Entity::Add(System::MakeObject<BeforeRenderHook>(static_cast<System::Action<>>(System::Delegate<void()>(&DustEdges::BeforeRender, this))));
}

void DustEdges::CreateTextures()
{
    this->DustNoiseFrom = VirtualContent::CreateTexture(u"dust-noise-a", 128, 72, Microsoft::Xna::Framework::Color::get_White());
    this->DustNoiseTo = VirtualContent::CreateTexture(u"dust-noise-b", 128, 72, Microsoft::Xna::Framework::Color::get_White());
    System::ArrayPtr<Microsoft::Xna::Framework::Color> array = System::MakeArray<Microsoft::Xna::Framework::Color>(this->DustNoiseFrom->get_Width() * this->DustNoiseTo->get_Height());
    for (int32_t i = 0; i < array->get_Length(); i++)
    {
        array[i] = Microsoft::Xna::Framework::Color(Calc::NextFloat(Calc::Random), 0.f, 0.f, 0.f);
    }
    this->DustNoiseFrom->Texture->SetData<Microsoft::Xna::Framework::Color>(array);
    for (int32_t j = 0; j < array->get_Length(); j++)
    {
        array[j] = Microsoft::Xna::Framework::Color(Calc::NextFloat(Calc::Random), 0.f, 0.f, 0.f);
    }
    this->DustNoiseTo->Texture->SetData<Microsoft::Xna::Framework::Color>(array);
}

void DustEdges::Update()
{
    this->noiseEase = Calc::Approach(this->noiseEase, 1.f, Engine::get_DeltaTime());
    if (this->noiseEase == 1.f)
    {
        System::SharedPtr<VirtualTexture> dustNoiseFrom = this->DustNoiseFrom;
        this->DustNoiseFrom = this->DustNoiseTo;
        this->DustNoiseTo = dustNoiseFrom;
        this->noiseFromPos = this->noiseToPos;
        this->noiseToPos = Microsoft::Xna::Framework::Vector2(Calc::NextFloat(Calc::Random), Calc::NextFloat(Calc::Random));
        this->noiseEase = 0.f;
    }
    DustEdges::DustGraphicEstabledCounter = 0;
}

void DustEdges::Removed(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Removed(scene);
    this->Dispose();
}

void DustEdges::SceneEnd(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::SceneEnd(scene);
    this->Dispose();
}

void DustEdges::HandleGraphicsReset()
{
    Monocle::Entity::HandleGraphicsReset();
    this->Dispose();
}

void DustEdges::Dispose()
{
    if (this->DustNoiseFrom != nullptr)
    {
        this->DustNoiseFrom->Dispose();
    }
    if (this->DustNoiseTo != nullptr)
    {
        this->DustNoiseTo->Dispose();
    }
}

void DustEdges::BeforeRender()
{
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>> components = Monocle::Entity::get_Scene()->get_Tracker()->GetComponents<System::SharedPtr<DustEdge> >();
    this->hasDust = (components->get_Count() > 0);
    if (this->hasDust)
    {
        Engine::get_Graphics()->get_GraphicsDevice()->SetRenderTarget(VirtualRenderTarget::to_RenderTarget2D(GameplayBuffers::TempA));
        Engine::get_Graphics()->get_GraphicsDevice()->Clear(Microsoft::Xna::Framework::Color::get_Transparent());
        Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend, Microsoft::Xna::Framework::Graphics::SamplerState::PointClamp, Microsoft::Xna::Framework::Graphics::DepthStencilState::None, Microsoft::Xna::Framework::Graphics::RasterizerState::CullNone, nullptr, (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Camera->Matrix);
        
        {
            auto component_enumerator = (components)->GetEnumerator();
            while (component_enumerator->MoveNext())
            {
                auto&& component = component_enumerator->get_Current();
                
                System::SharedPtr<DustEdge> dustEdge = System::AsCast<Celeste::DustEdge>(component);
                if (dustEdge->Visible && dustEdge->get_Entity()->Visible)
                {
                    dustEdge->RenderDust();
                }
            }
        }
        Draw::get_SpriteBatch()->End();
        if (this->DustNoiseFrom == nullptr || this->DustNoiseFrom->get_IsDisposed())
        {
            this->CreateTextures();
        }
        Microsoft::Xna::Framework::Vector2 vector = this->FlooredCamera();
        Engine::get_Graphics()->get_GraphicsDevice()->SetRenderTarget(VirtualRenderTarget::to_RenderTarget2D(GameplayBuffers::ResortDust));
        Engine::get_Graphics()->get_GraphicsDevice()->Clear(Microsoft::Xna::Framework::Color::get_Transparent());
        Engine::get_Graphics()->get_GraphicsDevice()->get_Textures()->idx_set(1, this->DustNoiseFrom->Texture);
        Engine::get_Graphics()->get_GraphicsDevice()->get_Textures()->idx_set(2, this->DustNoiseTo->Texture);
        GFX::FxDust->get_Parameters()->idx_get(u"colors")->SetValue(DustStyles::Get(Monocle::Entity::get_Scene()).EdgeColors);
        GFX::FxDust->get_Parameters()->idx_get(u"noiseEase")->SetValue(this->noiseEase);
        GFX::FxDust->get_Parameters()->idx_get(u"noiseFromPos")->SetValue(this->noiseFromPos + Microsoft::Xna::Framework::Vector2(vector.X / 320.f, vector.Y / 180.f));
        GFX::FxDust->get_Parameters()->idx_get(u"noiseToPos")->SetValue(this->noiseToPos + Microsoft::Xna::Framework::Vector2(vector.X / 320.f, vector.Y / 180.f));
        GFX::FxDust->get_Parameters()->idx_get(u"pixel")->SetValue(Microsoft::Xna::Framework::Vector2(0.003125f, 0.0055555557f));
        Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend, Microsoft::Xna::Framework::Graphics::SamplerState::PointClamp, Microsoft::Xna::Framework::Graphics::DepthStencilState::None, Microsoft::Xna::Framework::Graphics::RasterizerState::CullNone, GFX::FxDust, Microsoft::Xna::Framework::Matrix::get_Identity());
        Draw::get_SpriteBatch()->Draw(System::ExplicitCast<Microsoft::Xna::Framework::Graphics::Texture2D>(VirtualRenderTarget::to_RenderTarget2D(GameplayBuffers::TempA)), Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Color::get_White());
        Draw::get_SpriteBatch()->End();
    }
}

void DustEdges::Render()
{
    if (this->hasDust)
    {
        Microsoft::Xna::Framework::Vector2 position = this->FlooredCamera();
        Draw::get_SpriteBatch()->Draw(System::ExplicitCast<Microsoft::Xna::Framework::Graphics::Texture2D>(VirtualRenderTarget::to_RenderTarget2D(GameplayBuffers::ResortDust)), position, Microsoft::Xna::Framework::Color::get_White());
    }
}

Microsoft::Xna::Framework::Vector2 DustEdges::FlooredCamera()
{
    Microsoft::Xna::Framework::Vector2 position = (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Camera->Position;
    position.X = (float)((int32_t)System::Math::Floor((double)position.X));
    position.Y = (float)((int32_t)System::Math::Floor((double)position.Y));
    return position;
}

DustEdges::~DustEdges()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void DustEdges::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::DustEdges::noiseFromPos", this->noiseFromPos);
    result.Add("Celeste::DustEdges::noiseToPos", this->noiseToPos);
    result.Add("Celeste::DustEdges::DustNoiseFrom", this->DustNoiseFrom);
    result.Add("Celeste::DustEdges::DustNoiseTo", this->DustNoiseTo);
}
#endif

} // namespace Celeste
