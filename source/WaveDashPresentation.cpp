#include "WaveDashPresentation.h"

#include <system/threading/thread.h>
#include <system/scope_guard.h>
#include <system/io/path.h>
#include <system/collections/ienumerator_ng.h>

#include "WaveDashPage06.h"
#include "WaveDashPage05.h"
#include "WaveDashPage04.h"
#include "WaveDashPage03.h"
#include "WaveDashPage02.h"
#include "WaveDashPage01.h"
#include "WaveDashPage00.h"
#include "WaveDashPage.h"
#include "Tags.h"
#include "RunThread.h"
#include "Monocle/VirtualRenderTarget.h"
#include "Monocle/VirtualContent.h"
#include "Monocle/VirtualButton.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "Input.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "FMOD/RESULT.h"
#include "Celeste.h"
#include "BeforeRenderHook.h"
#include "Audio.h"


using namespace FMOD::Studio;
using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(408228910u, ::Celeste::WaveDashPresentation, ThisTypeBaseTypesInfo);

bool WaveDashPresentation::get_Viewing()
{
    return pr_Viewing;
}

void WaveDashPresentation::set_Viewing(bool value)
{
    pr_Viewing = value;
}

System::SharedPtr<Monocle::Atlas> WaveDashPresentation::get_Gfx()
{
    return pr_Gfx;
}

void WaveDashPresentation::set_Gfx(System::SharedPtr<Monocle::Atlas> value)
{
    pr_Gfx = value;
}

bool WaveDashPresentation::get_ShowInput()
{
    return this->waitingForPageTurn || (this->get_CurrPage() != nullptr && this->get_CurrPage()->WaitingForInput);
}

System::SharedPtr<WaveDashPage> WaveDashPresentation::get_PrevPage()
{
    if (this->pageIndex <= 0)
    {
        return nullptr;
    }
    return this->pages->idx_get(this->pageIndex - 1);
}

System::SharedPtr<WaveDashPage> WaveDashPresentation::get_CurrPage()
{
    if (this->pageIndex >= this->pages->get_Count())
    {
        return nullptr;
    }
    return this->pages->idx_get(this->pageIndex);
}

WaveDashPresentation::WaveDashPresentation(System::SharedPtr<FMOD::Studio::EventInstance> usingSfx /* = nullptr*/)
    : pr_Viewing(false), ScaleInPoint(Microsoft::Xna::Framework::Vector2(1920.f, 1080.f) / 2.f), ScreenWidth(1920)
    , ScreenHeight(1080), ease(0), loading(false), waitingForInputTime(0), pageIndex(0)
    , pages(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<WaveDashPage>>>()), pageEase(0)
    , pageTurning(false), pageUpdating(false), waitingForPageTurn(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->verts = System::MakeArray<Microsoft::Xna::Framework::Graphics::VertexPositionColorTexture>(6);
    
    Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::HUD));
    this->set_Viewing(true);
    this->loading = true;
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Routine(), true));
    this->usingSfx = usingSfx;
    RunThread::Start(static_cast<System::Action<>>(System::Delegate<void()>(&WaveDashPresentation::LoadingThread, this)), u"Wave Dash Presentation Loading", true);
}

void WaveDashPresentation::LoadingThread()
{
    this->set_Gfx(Atlas::FromAtlas(System::IO::Path::Combine(u"Graphics", u"Atlases", u"WaveDashing"), Monocle::Atlas::AtlasDataFormat::Packer));
    this->loading = false;
}

System::SharedPtr<System::Collections::IEnumerator> WaveDashPresentation::Routine()
{
    while (this->loading)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->pages->Add(System::MakeObject<WaveDashPage00>());
    this->pages->Add(System::MakeObject<WaveDashPage01>());
    this->pages->Add(System::MakeObject<WaveDashPage02>());
    this->pages->Add(System::MakeObject<WaveDashPage03>());
    this->pages->Add(System::MakeObject<WaveDashPage04>());
    this->pages->Add(System::MakeObject<WaveDashPage05>());
    this->pages->Add(System::MakeObject<WaveDashPage06>());
    
    {
        auto waveDashPage_enumerator = (this->pages)->GetEnumerator();
        while (waveDashPage_enumerator->MoveNext())
        {
            auto&& waveDashPage = waveDashPage_enumerator->get_Current();
            
            waveDashPage->Added(System::MakeSharedPtr(this));
        }
    }
    Monocle::Entity::Add(System::MakeObject<BeforeRenderHook>(static_cast<System::Action<>>(System::Delegate<void()>(&WaveDashPresentation::BeforeRender, this))));
    while (this->ease < 1.f)
    {
        this->ease = Calc::Approach(this->ease, 1.f, Engine::get_DeltaTime() * 2.f);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    while (this->pageIndex < this->pages->get_Count())
    {
        this->pageUpdating = true;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.CurrPage.Routine ();
        
        if (!this->get_CurrPage()->AutoProgress)
        {
            this->waitingForPageTurn = true;
            while (!Input::MenuConfirm->get_Pressed())
            {
                // CSPORTCPP: Unsupported statement type YieldReturnStatement
                //yield return null;
                
            }
            this->waitingForPageTurn = false;
            Audio::Play(u"event:/new_content/game/10_farewell/ppt_mouseclick");
        }
        this->pageUpdating = false;
        this->pageIndex++;
        if (this->pageIndex < this->pages->get_Count())
        {
            float num = 0.5f;
            if (this->get_CurrPage()->Transition == Celeste::WaveDashPage::Transitions::Rotate3D)
            {
                num = 1.5f;
            }
            else if (this->get_CurrPage()->Transition == Celeste::WaveDashPage::Transitions::Blocky)
            {
                num = 1.f;
            }
            this->pageTurning = true;
            this->pageEase = 0.f;
            Monocle::Entity::Add(System::MakeObject<Coroutine>(this->TurnPage(num), true));
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return num * 0.8f;
            
        }
    }
    if (this->usingSfx != nullptr)
    {
        Audio::SetParameter(this->usingSfx, u"end", 1.f);
        this->usingSfx->release();
    }
    Audio::Play(u"event:/new_content/game/10_farewell/cafe_computer_off");
    while (this->ease > 0.f)
    {
        this->ease = Calc::Approach(this->ease, 0.f, Engine::get_DeltaTime() * 2.f);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->set_Viewing(false);
    Monocle::Entity::RemoveSelf();
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> WaveDashPresentation::TurnPage(float duration)
{
    if (this->get_CurrPage()->Transition != Celeste::WaveDashPage::Transitions::ScaleIn && this->get_CurrPage()->Transition != Celeste::WaveDashPage::Transitions::FadeIn)
    {
        if (this->get_CurrPage()->Transition == Celeste::WaveDashPage::Transitions::Rotate3D)
        {
            Audio::Play(u"event:/new_content/game/10_farewell/ppt_cube_transition");
        }
        else if (this->get_CurrPage()->Transition == Celeste::WaveDashPage::Transitions::Blocky)
        {
            Audio::Play(u"event:/new_content/game/10_farewell/ppt_dissolve_transition");
        }
        else if (this->get_CurrPage()->Transition == Celeste::WaveDashPage::Transitions::Spiral)
        {
            Audio::Play(u"event:/new_content/game/10_farewell/ppt_spinning_transition");
        }
    }
    while (this->pageEase < 1.f)
    {
        this->pageEase += Engine::get_DeltaTime() / duration;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->pageTurning = false;
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void WaveDashPresentation::BeforeRender()
{
    if (this->loading)
    {
        return;
    }
    if (this->screenBuffer == nullptr || this->screenBuffer->get_IsDisposed())
    {
        this->screenBuffer = VirtualContent::CreateRenderTarget(u"WaveDash-Buffer", this->ScreenWidth, this->ScreenHeight, true, true, 0);
    }
    if (this->prevPageBuffer == nullptr || this->prevPageBuffer->get_IsDisposed())
    {
        this->prevPageBuffer = VirtualContent::CreateRenderTarget(u"WaveDash-Screen1", this->ScreenWidth, this->ScreenHeight, false, true, 0);
    }
    if (this->currPageBuffer == nullptr || this->currPageBuffer->get_IsDisposed())
    {
        this->currPageBuffer = VirtualContent::CreateRenderTarget(u"WaveDash-Screen2", this->ScreenWidth, this->ScreenHeight, false, true, 0);
    }
    if (this->pageTurning && this->get_PrevPage() != nullptr)
    {
        Engine::get_Graphics()->get_GraphicsDevice()->SetRenderTarget(VirtualRenderTarget::to_RenderTarget2D(this->prevPageBuffer));
        Engine::get_Graphics()->get_GraphicsDevice()->Clear(this->get_PrevPage()->ClearColor);
        Draw::get_SpriteBatch()->Begin();
        this->get_PrevPage()->Render();
        Draw::get_SpriteBatch()->End();
    }
    if (this->get_CurrPage() != nullptr)
    {
        Engine::get_Graphics()->get_GraphicsDevice()->SetRenderTarget(VirtualRenderTarget::to_RenderTarget2D(this->currPageBuffer));
        Engine::get_Graphics()->get_GraphicsDevice()->Clear(this->get_CurrPage()->ClearColor);
        Draw::get_SpriteBatch()->Begin();
        this->get_CurrPage()->Render();
        Draw::get_SpriteBatch()->End();
    }
    Engine::get_Graphics()->get_GraphicsDevice()->SetRenderTarget(VirtualRenderTarget::to_RenderTarget2D(this->screenBuffer));
    Engine::get_Graphics()->get_GraphicsDevice()->Clear(Microsoft::Xna::Framework::Color::get_Black());
    if (this->pageTurning)
    {
        if (this->get_CurrPage()->Transition == Celeste::WaveDashPage::Transitions::ScaleIn)
        {
            Draw::get_SpriteBatch()->Begin();
            Draw::get_SpriteBatch()->Draw(System::ExplicitCast<Microsoft::Xna::Framework::Graphics::Texture2D>(VirtualRenderTarget::to_RenderTarget2D(this->prevPageBuffer)), Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Color::get_White());
            Microsoft::Xna::Framework::Vector2 scale = Microsoft::Xna::Framework::Vector2::get_One() * this->pageEase;
            Draw::get_SpriteBatch()->Draw(System::ExplicitCast<Microsoft::Xna::Framework::Graphics::Texture2D>(VirtualRenderTarget::to_RenderTarget2D(this->currPageBuffer)), this->ScaleInPoint, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->currPageBuffer->get_Bounds()), Microsoft::Xna::Framework::Color::get_White(), 0.f, this->ScaleInPoint, scale, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
            Draw::get_SpriteBatch()->End();
            return;
        }
        if (this->get_CurrPage()->Transition == Celeste::WaveDashPage::Transitions::FadeIn)
        {
            Draw::get_SpriteBatch()->Begin();
            Draw::get_SpriteBatch()->Draw(System::ExplicitCast<Microsoft::Xna::Framework::Graphics::Texture2D>(VirtualRenderTarget::to_RenderTarget2D(this->prevPageBuffer)), Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Color::get_White());
            Draw::get_SpriteBatch()->Draw(System::ExplicitCast<Microsoft::Xna::Framework::Graphics::Texture2D>(VirtualRenderTarget::to_RenderTarget2D(this->currPageBuffer)), Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Color::get_White() * this->pageEase);
            Draw::get_SpriteBatch()->End();
            return;
        }
        if (this->get_CurrPage()->Transition == Celeste::WaveDashPage::Transitions::Rotate3D)
        {
            float num = -1.5707964f * this->pageEase;
            this->RenderQuad(System::ExplicitCast<Microsoft::Xna::Framework::Graphics::Texture>(VirtualRenderTarget::to_RenderTarget2D(this->prevPageBuffer)), this->pageEase, num);
            this->RenderQuad(System::ExplicitCast<Microsoft::Xna::Framework::Graphics::Texture>(VirtualRenderTarget::to_RenderTarget2D(this->currPageBuffer)), this->pageEase, 1.5707964f + num);
            return;
        }
        if (this->get_CurrPage()->Transition == Celeste::WaveDashPage::Transitions::Blocky)
        {
            Draw::get_SpriteBatch()->Begin();
            Draw::get_SpriteBatch()->Draw(System::ExplicitCast<Microsoft::Xna::Framework::Graphics::Texture2D>(VirtualRenderTarget::to_RenderTarget2D(this->prevPageBuffer)), Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Color::get_White());
            uint32_t num2 = 1U;
            int32_t num3 = this->ScreenWidth / 60;
            for (int32_t i = 0; i < this->ScreenWidth; i += num3)
            {
                for (int32_t j = 0; j < this->ScreenHeight; j += num3)
                {
                    if (WaveDashPresentation::PseudoRandRange(System::Ref(num2), 0.f, 1.f) <= this->pageEase)
                    {
                        Draw::get_SpriteBatch()->Draw(System::ExplicitCast<Microsoft::Xna::Framework::Graphics::Texture2D>(VirtualRenderTarget::to_RenderTarget2D(this->currPageBuffer)), Microsoft::Xna::Framework::Rectangle(i, j, num3, num3), System::Nullable<Microsoft::Xna::Framework::Rectangle>(Microsoft::Xna::Framework::Rectangle(i, j, num3, num3)), Microsoft::Xna::Framework::Color::get_White());
                    }
                }
            }
            Draw::get_SpriteBatch()->End();
            return;
        }
        if (this->get_CurrPage()->Transition == Celeste::WaveDashPage::Transitions::Spiral)
        {
            Draw::get_SpriteBatch()->Begin();
            Draw::get_SpriteBatch()->Draw(System::ExplicitCast<Microsoft::Xna::Framework::Graphics::Texture2D>(VirtualRenderTarget::to_RenderTarget2D(this->prevPageBuffer)), Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Color::get_White());
            Microsoft::Xna::Framework::Vector2 scale2 = Microsoft::Xna::Framework::Vector2::get_One() * this->pageEase;
            float rotation = (1.f - this->pageEase) * 12.f;
            Draw::get_SpriteBatch()->Draw(System::ExplicitCast<Microsoft::Xna::Framework::Graphics::Texture2D>(VirtualRenderTarget::to_RenderTarget2D(this->currPageBuffer)), Celeste::Celeste::get_TargetCenter(), System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->currPageBuffer->get_Bounds()), Microsoft::Xna::Framework::Color::get_White(), rotation, Celeste::Celeste::get_TargetCenter(), scale2, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
            Draw::get_SpriteBatch()->End();
            return;
        }
    }
    else
    {
        Draw::get_SpriteBatch()->Begin();
        Draw::get_SpriteBatch()->Draw(System::ExplicitCast<Microsoft::Xna::Framework::Graphics::Texture2D>(VirtualRenderTarget::to_RenderTarget2D(this->currPageBuffer)), Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Color::get_White());
        Draw::get_SpriteBatch()->End();
    }
}

void WaveDashPresentation::RenderQuad(System::SharedPtr<Microsoft::Xna::Framework::Graphics::Texture> texture, float ease, float rotation)
{
    float num = (float)this->screenBuffer->get_Width() / (float)this->screenBuffer->get_Height();
    float num2 = num;
    float num3 = 1.f;
    Microsoft::Xna::Framework::Vector3 position(-num2, num3, 0.f);
    Microsoft::Xna::Framework::Vector3 position2(num2, num3, 0.f);
    Microsoft::Xna::Framework::Vector3 position3(num2, -num3, 0.f);
    Microsoft::Xna::Framework::Vector3 position4(-num2, -num3, 0.f);
    this->verts[0].Position = position;
    this->verts[0].TextureCoordinate = Microsoft::Xna::Framework::Vector2(0.f, 0.f);
    this->verts[0].Color = Microsoft::Xna::Framework::Color::get_White();
    this->verts[1].Position = position2;
    this->verts[1].TextureCoordinate = Microsoft::Xna::Framework::Vector2(1.f, 0.f);
    this->verts[1].Color = Microsoft::Xna::Framework::Color::get_White();
    this->verts[2].Position = position3;
    this->verts[2].TextureCoordinate = Microsoft::Xna::Framework::Vector2(1.f, 1.f);
    this->verts[2].Color = Microsoft::Xna::Framework::Color::get_White();
    this->verts[3].Position = position;
    this->verts[3].TextureCoordinate = Microsoft::Xna::Framework::Vector2(0.f, 0.f);
    this->verts[3].Color = Microsoft::Xna::Framework::Color::get_White();
    this->verts[4].Position = position3;
    this->verts[4].TextureCoordinate = Microsoft::Xna::Framework::Vector2(1.f, 1.f);
    this->verts[4].Color = Microsoft::Xna::Framework::Color::get_White();
    this->verts[5].Position = position4;
    this->verts[5].TextureCoordinate = Microsoft::Xna::Framework::Vector2(0.f, 1.f);
    this->verts[5].Color = Microsoft::Xna::Framework::Color::get_White();
    float num4 = 4.15f + Calc::YoYo(ease) * 1.7f;
    Microsoft::Xna::Framework::Matrix value = Microsoft::Xna::Framework::Matrix::CreateTranslation(0.f, 0.f, num) * Microsoft::Xna::Framework::Matrix::CreateRotationY(rotation) * Microsoft::Xna::Framework::Matrix::CreateTranslation(0.f, 0.f, -num4) * Microsoft::Xna::Framework::Matrix::CreatePerspectiveFieldOfView(0.7853982f, num, 1.f, 10.f);
    Engine::get_Instance()->get_GraphicsDevice()->set_RasterizerState(Microsoft::Xna::Framework::Graphics::RasterizerState::CullNone);
    Engine::get_Instance()->get_GraphicsDevice()->set_BlendState(Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend);
    Engine::get_Instance()->get_GraphicsDevice()->set_DepthStencilState(Microsoft::Xna::Framework::Graphics::DepthStencilState::Default);
    Engine::get_Instance()->get_GraphicsDevice()->get_Textures()->idx_set(0, texture);
    GFX::FxTexture->get_Parameters()->idx_get(u"World")->SetValue(value);
    
    {
        auto effectPass_enumerator = (GFX::FxTexture->get_CurrentTechnique()->get_Passes())->GetEnumerator();
        while (effectPass_enumerator->MoveNext())
        {
            auto&& effectPass = effectPass_enumerator->get_Current();
            
            effectPass->Apply();
            Engine::get_Instance()->get_GraphicsDevice()->DrawUserPrimitives<Microsoft::Xna::Framework::Graphics::VertexPositionColorTexture>(Microsoft::Xna::Framework::Graphics::PrimitiveType::TriangleList, this->verts, 0, this->verts->get_Length() / 3);
        }
    }
}

void WaveDashPresentation::Update()
{
    Monocle::Entity::Update();
    if (this->get_ShowInput())
    {
        this->waitingForInputTime += Engine::get_DeltaTime();
    }
    else
    {
        this->waitingForInputTime = 0.f;
    }
    if (!this->loading && this->get_CurrPage() != nullptr && this->pageUpdating)
    {
        this->get_CurrPage()->Update();
    }
}

void WaveDashPresentation::Render()
{
    if (!this->loading && this->screenBuffer != nullptr && !this->screenBuffer->get_IsDisposed())
    {
        float num = (float)this->ScreenWidth * Ease::CubeOut(Calc::ClampedMap(this->ease, 0.f, 0.5f, 0.f, 1.f));
        float num2 = (float)this->ScreenHeight * Ease::CubeInOut(Calc::ClampedMap(this->ease, 0.5f, 1.f, 0.2f, 1.f));
        Microsoft::Xna::Framework::Rectangle rectangle((int32_t)((1920.f - num) / 2.f), (int32_t)((1080.f - num2) / 2.f), (int32_t)num, (int32_t)num2);
        Draw::get_SpriteBatch()->Draw(System::ExplicitCast<Microsoft::Xna::Framework::Graphics::Texture2D>(VirtualRenderTarget::to_RenderTarget2D(this->screenBuffer)), rectangle, Microsoft::Xna::Framework::Color::get_White());
        if (this->get_ShowInput() && this->waitingForInputTime > 0.2f)
        {
            GFX::Gui->idx_get(u"textboxbutton")->DrawCentered(Microsoft::Xna::Framework::Vector2(1856.f, (float)(1016 + ((System::Math::Modulus(Monocle::Entity::get_Scene()->TimeActive,1.f) < 0.25f) ? 6 : 0))), Microsoft::Xna::Framework::Color::get_Black());
        }
        if ((System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Paused)
        {
            Draw::Rect(rectangle, Microsoft::Xna::Framework::Color::get_Black() * 0.7f);
        }
    }
}

void WaveDashPresentation::Removed(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Removed(scene);
    this->Dispose();
}

void WaveDashPresentation::SceneEnd(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::SceneEnd(scene);
    this->Dispose();
}

void WaveDashPresentation::Dispose()
{
    while (this->loading)
    {
        System::Threading::Thread::Sleep(1);
    }
    if (this->screenBuffer != nullptr)
    {
        this->screenBuffer->Dispose();
    }
    this->screenBuffer.reset();
    if (this->prevPageBuffer != nullptr)
    {
        this->prevPageBuffer->Dispose();
    }
    this->prevPageBuffer.reset();
    if (this->currPageBuffer != nullptr)
    {
        this->currPageBuffer->Dispose();
    }
    this->currPageBuffer.reset();
    this->get_Gfx()->Dispose();
    this->set_Gfx(nullptr);
}

uint32_t WaveDashPresentation::PseudoRand(uint32_t& seed)
{
    uint32_t num = seed;
    num ^= static_cast<uint32_t>(num << 13);
    num ^= static_cast<uint32_t>(num >> 17);
    num ^= static_cast<uint32_t>(num << 5);
    seed = num;
    return num;
}

float WaveDashPresentation::PseudoRandRange(uint32_t& seed, float min, float max)
{
    return min + WaveDashPresentation::PseudoRand(System::Ref(seed)) % 1000U / 1000.f * (max - min);
}

WaveDashPresentation::~WaveDashPresentation()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void WaveDashPresentation::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::WaveDashPresentation::ScaleInPoint", this->ScaleInPoint);
    result.Add("Celeste::WaveDashPresentation::pr_Gfx", this->pr_Gfx);
    result.Add("Celeste::WaveDashPresentation::screenBuffer", this->screenBuffer);
    result.Add("Celeste::WaveDashPresentation::prevPageBuffer", this->prevPageBuffer);
    result.Add("Celeste::WaveDashPresentation::currPageBuffer", this->currPageBuffer);
    result.Add("Celeste::WaveDashPresentation::pages", this->pages);
    result.Add("Celeste::WaveDashPresentation::verts", this->verts);
    result.Add("Celeste::WaveDashPresentation::usingSfx", this->usingSfx);
}
#endif

} // namespace Celeste
