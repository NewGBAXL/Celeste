#include "LightingRenderer.h"

#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/details/dispose_guard.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator.h>

#include "VertexLight.h"
#include "Solid.h"
#include "Monocle/VirtualRenderTarget.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Component.h"
#include "Monocle/Camera.h"
#include "Monocle/Calc.h"
#include "LightOcclude.h"
#include "Level.h"
#include "GFX.h"
#include "GaussianBlur.h"
#include "GameplayBuffers.h"
#include "EffectCutout.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(178261553u, ::Celeste::LightingRenderer::VertexPositionColorMaskTexture, ThisTypeBaseTypesInfo);

System::SharedPtr<Microsoft::Xna::Framework::Graphics::VertexDeclaration> LightingRenderer::VertexPositionColorMaskTexture::VertexDeclaration;

LightingRenderer::VertexPositionColorMaskTexture::__StaticConstructor__ LightingRenderer::VertexPositionColorMaskTexture::s_constructor__;

System::SharedPtr<Microsoft::Xna::Framework::Graphics::VertexDeclaration> LightingRenderer::VertexPositionColorMaskTexture::get_VertexDeclaration()
{
    return LightingRenderer::VertexPositionColorMaskTexture::VertexDeclaration;
}

LightingRenderer::VertexPositionColorMaskTexture::__StaticConstructor__::__StaticConstructor__()
{
    VertexDeclaration = System::MakeObject<Microsoft::Xna::Framework::Graphics::VertexDeclaration>(System::MakeArray<Microsoft::Xna::Framework::Graphics::VertexElement>({Microsoft::Xna::Framework::Graphics::VertexElement(0, Microsoft::Xna::Framework::Graphics::VertexElementFormat::Vector3, Microsoft::Xna::Framework::Graphics::VertexElementUsage::Position, 0), Microsoft::Xna::Framework::Graphics::VertexElement(12, Microsoft::Xna::Framework::Graphics::VertexElementFormat::Color, Microsoft::Xna::Framework::Graphics::VertexElementUsage::Color, 0), Microsoft::Xna::Framework::Graphics::VertexElement(16, Microsoft::Xna::Framework::Graphics::VertexElementFormat::Color, Microsoft::Xna::Framework::Graphics::VertexElementUsage::Color, 1), Microsoft::Xna::Framework::Graphics::VertexElement(20, Microsoft::Xna::Framework::Graphics::VertexElementFormat::Vector2, Microsoft::Xna::Framework::Graphics::VertexElementUsage::TextureCoordinate, 0)}));
}

LightingRenderer::VertexPositionColorMaskTexture::VertexPositionColorMaskTexture()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void LightingRenderer::VertexPositionColorMaskTexture::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::LightingRenderer::VertexPositionColorMaskTexture::Position", this->Position);
    result.Add("Celeste::LightingRenderer::VertexPositionColorMaskTexture::Color", this->Color);
    result.Add("Celeste::LightingRenderer::VertexPositionColorMaskTexture::Mask", this->Mask);
    result.Add("Celeste::LightingRenderer::VertexPositionColorMaskTexture::Texcoord", this->Texcoord);
}
#endif


RTTI_INFO_IMPL_HASH(149074744u, ::Celeste::LightingRenderer, ThisTypeBaseTypesInfo);

System::SharedPtr<Microsoft::Xna::Framework::Graphics::BlendState> LightingRenderer::GradientBlendState;
System::SharedPtr<Microsoft::Xna::Framework::Graphics::BlendState> LightingRenderer::OccludeBlendState;
const int32_t LightingRenderer::TextureSize = 1024;
const int32_t LightingRenderer::TextureSplit = 4;
const int32_t LightingRenderer::Channels = 4;
const int32_t LightingRenderer::Padding = 8;
const int32_t LightingRenderer::CircleSegments = 20;
const int32_t LightingRenderer::Cells = 16;
const int32_t LightingRenderer::MaxLights = 64;
const int32_t LightingRenderer::Radius = 128;
const int32_t LightingRenderer::LightRadius = 120;

LightingRenderer::__StaticConstructor__ LightingRenderer::s_constructor__;

LightingRenderer::LightingRenderer() : BaseColor(Microsoft::Xna::Framework::Color::get_Black()), Alpha(0.1f)
    , vertexCount(0), indexCount(0), inSpotlight(false), nonSpotlightAlphaMultiplier(1.f)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->verts = System::MakeArray<Microsoft::Xna::Framework::Graphics::VertexPositionColor>(11520);
    this->resultVerts = System::MakeArray<Celeste::LightingRenderer::VertexPositionColorMaskTexture>(384);
    this->indices = System::MakeArray<int32_t>(11520, 0);
    this->angles = System::MakeArray<Microsoft::Xna::Framework::Vector3>(20);
    
    this->lights = System::MakeArray<System::SharedPtr<Celeste::VertexLight>>(64);
    for (int32_t i = 0; i < 20; i++)
    {
        this->angles[i] = Microsoft::Xna::Framework::Vector3(Calc::AngleToVector((float)i / 20.f * 6.2831855f, 1.f), 0.f);
    }
}

System::SharedPtr<VertexLight> LightingRenderer::SetSpotlight(System::SharedPtr<VertexLight> light)
{
    this->spotlight = light;
    this->inSpotlight = true;
    return light;
}

void LightingRenderer::UnsetSpotlight()
{
    this->inSpotlight = false;
}

void LightingRenderer::Update(System::SharedPtr<Monocle::Scene> scene)
{
    this->nonSpotlightAlphaMultiplier = Calc::Approach(this->nonSpotlightAlphaMultiplier, this->inSpotlight ? 0.f : 1.f, Engine::get_DeltaTime() * 2.f);
    Monocle::Renderer::Update(scene);
}

// Using statement is translated using System::Details::DisposeGuard class which may store exception and then throw from destructor.
// We block the warnings related as these are false alarms (the exception, if caught, will be re-thrown from the destructor).
#if defined(__MSVC__)
#pragma warning( push )
#pragma warning(disable : 4715)
#pragma warning(disable : 4700)
#pragma warning(disable : 4701)
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wreturn-type"
#endif
void LightingRenderer::BeforeRender(System::SharedPtr<Monocle::Scene> scene)
{
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(scene);
    System::SharedPtr<Camera> camera = level->Camera;
    for (int32_t i = 0; i < 64; i++)
    {
        if (this->lights[i] != nullptr && this->lights[i]->get_Entity()->get_Scene() != scene)
        {
            this->lights[i]->Index = -1;
            this->lights[i] = nullptr;
        }
    }
    
    {
        auto component_enumerator = (scene->get_Tracker()->GetComponents<System::SharedPtr<VertexLight> >())->GetEnumerator();
        while (component_enumerator->MoveNext())
        {
            auto&& component = component_enumerator->get_Current();
            
            System::SharedPtr<VertexLight> vertexLight = System::ExplicitCast<Celeste::VertexLight>(component);
            if (vertexLight->get_Entity() != nullptr && vertexLight->get_Entity()->Visible && vertexLight->Visible && vertexLight->Alpha > 0.f && vertexLight->Color.get_A() > 0 && vertexLight->get_Center().X + vertexLight->get_EndRadius() > camera->get_X() && vertexLight->get_Center().Y + vertexLight->get_EndRadius() > camera->get_Y() && vertexLight->get_Center().X - vertexLight->get_EndRadius() < camera->get_X() + 320.f && vertexLight->get_Center().Y - vertexLight->get_EndRadius() < camera->get_Y() + 180.f)
            {
                if (vertexLight->Index < 0)
                {
                    vertexLight->Dirty = true;
                    for (int32_t j = 0; j < 64; j++)
                    {
                        if (this->lights[j] == nullptr)
                        {
                            this->lights[j] = vertexLight;
                            vertexLight->Index = j;
                            break;
                        }
                    }
                }
                if (vertexLight->LastPosition != vertexLight->get_Position() || vertexLight->LastEntityPosition != vertexLight->get_Entity()->Position || vertexLight->Dirty)
                {
                    vertexLight->LastPosition = vertexLight->get_Position();
                    vertexLight->InSolid = false;
                    {
                        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Solid>>::Enumerator> enumerator2 = System::ExplicitCast<System::Collections::Generic::List<System::SharedPtr<Solid>>::Enumerator>(scene->CollideAll<System::SharedPtr<Solid> >(vertexLight->get_Center())->GetEnumerator());
                        // Clearing resources under 'using' statement
                        System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator2});
                        // ------------------------------------------
                        
                        try
                        {
                            while (enumerator2->MoveNext())
                            {
                                if (enumerator2->get_Current()->DisableLightsInside)
                                {
                                    vertexLight->InSolid = true;
                                    break;
                                }
                            }
                        }
                        catch(...)
                        {
                            __dispose_guard_0.SetCurrentException(std::current_exception());
                        }
                    }
                    if (!vertexLight->InSolid)
                    {
                        vertexLight->LastNonSolidPosition = vertexLight->get_Center();
                    }
                    if (vertexLight->InSolid && !vertexLight->Started)
                    {
                        vertexLight->InSolidAlphaMultiplier = 0.f;
                    }
                }
                if (vertexLight->get_Entity()->Position != vertexLight->LastEntityPosition)
                {
                    vertexLight->Dirty = true;
                    vertexLight->LastEntityPosition = vertexLight->get_Entity()->Position;
                }
                vertexLight->Started = true;
            }
            else if (vertexLight->Index >= 0)
            {
                this->lights[vertexLight->Index] = nullptr;
                vertexLight->Index = -1;
                vertexLight->Started = false;
            }
        }
    }
    Engine::get_Graphics()->get_GraphicsDevice()->SetRenderTarget(VirtualRenderTarget::to_RenderTarget2D(GameplayBuffers::LightBuffer));
    Engine::get_Instance()->get_GraphicsDevice()->set_RasterizerState(Microsoft::Xna::Framework::Graphics::RasterizerState::CullNone);
    Microsoft::Xna::Framework::Matrix matrix = Microsoft::Xna::Framework::Matrix::CreateScale(0.0009765625f) * Microsoft::Xna::Framework::Matrix::CreateScale(2.f, -2.f, 1.f) * Microsoft::Xna::Framework::Matrix::CreateTranslation(-1.f, 1.f, 0.f);
    this->ClearDirtyLights(matrix);
    this->DrawLightGradients(matrix);
    this->DrawLightOccluders(matrix, level);
    Engine::get_Graphics()->get_GraphicsDevice()->SetRenderTarget(VirtualRenderTarget::to_RenderTarget2D(GameplayBuffers::Light));
    Engine::get_Graphics()->get_GraphicsDevice()->Clear(this->BaseColor);
    Engine::get_Graphics()->get_GraphicsDevice()->get_Textures()->idx_set(0, System::ExplicitCast<Microsoft::Xna::Framework::Graphics::Texture>(VirtualRenderTarget::to_RenderTarget2D(GameplayBuffers::LightBuffer)));
    this->StartDrawingPrimitives();
    for (int32_t k = 0; k < 64; k++)
    {
        System::SharedPtr<VertexLight> vertexLight2 = this->lights[k];
        if (vertexLight2 != nullptr)
        {
            vertexLight2->Dirty = false;
            float num = vertexLight2->Alpha * vertexLight2->InSolidAlphaMultiplier;
            if (this->nonSpotlightAlphaMultiplier < 1.f && vertexLight2 != this->spotlight)
            {
                num *= this->nonSpotlightAlphaMultiplier;
            }
            if (num > 0.f && vertexLight2->Color.get_A() > 0 && vertexLight2->get_EndRadius() >= 2.f)
            {
                int32_t num2 = 128;
                while (vertexLight2->get_EndRadius() <= (float)(num2 / 2))
                {
                    num2 /= 2;
                }
                this->DrawLight(k, vertexLight2->InSolid ? vertexLight2->LastNonSolidPosition : vertexLight2->get_Center(), vertexLight2->Color * num, (float)num2);
            }
        }
    }
    if (this->vertexCount > 0)
    {
        GFX::DrawIndexedVertices<LightingRenderer::VertexPositionColorMaskTexture>(camera->get_Matrix(), this->resultVerts, this->vertexCount, this->indices, this->indexCount / 3, GFX::FxLighting, Microsoft::Xna::Framework::Graphics::BlendState::Additive);
    }
    GaussianBlur::Blur(System::ExplicitCast<Microsoft::Xna::Framework::Graphics::Texture2D>(VirtualRenderTarget::to_RenderTarget2D(GameplayBuffers::Light)), GameplayBuffers::TempA, GameplayBuffers::Light, 0.f, true, Celeste::GaussianBlur::Samples::Nine, 1.f, Celeste::GaussianBlur::Direction::Both, 1.f);
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

void LightingRenderer::ClearDirtyLights(Microsoft::Xna::Framework::Matrix matrix)
{
    this->StartDrawingPrimitives();
    for (int32_t i = 0; i < 64; i++)
    {
        System::SharedPtr<VertexLight> vertexLight = this->lights[i];
        if (vertexLight != nullptr && vertexLight->Dirty)
        {
            this->SetClear(i);
        }
    }
    if (this->vertexCount > 0)
    {
        Engine::get_Instance()->get_GraphicsDevice()->set_BlendState(LightingRenderer::OccludeBlendState);
        GFX::FxPrimitive->get_Parameters()->idx_get(u"World")->SetValue(matrix);
        
        {
            auto effectPass_enumerator = (GFX::FxPrimitive->get_CurrentTechnique()->get_Passes())->GetEnumerator();
            while (effectPass_enumerator->MoveNext())
            {
                auto&& effectPass = effectPass_enumerator->get_Current();
                
                effectPass->Apply();
                Engine::get_Instance()->get_GraphicsDevice()->DrawUserIndexedPrimitives<Microsoft::Xna::Framework::Graphics::VertexPositionColor>(Microsoft::Xna::Framework::Graphics::PrimitiveType::TriangleList, this->verts, 0, this->vertexCount, this->indices, 0, this->indexCount / 3);
            }
        }
    }
}

void LightingRenderer::DrawLightGradients(Microsoft::Xna::Framework::Matrix matrix)
{
    this->StartDrawingPrimitives();
    int32_t num = 0;
    for (int32_t i = 0; i < 64; i++)
    {
        System::SharedPtr<VertexLight> vertexLight = this->lights[i];
        if (vertexLight != nullptr && vertexLight->Dirty)
        {
            num++;
            this->SetGradient(i, Calc::Clamp(vertexLight->get_StartRadius(), 0.f, 120.f), Calc::Clamp(vertexLight->get_EndRadius(), 0.f, 120.f));
        }
    }
    if (this->vertexCount > 0)
    {
        Engine::get_Instance()->get_GraphicsDevice()->set_BlendState(LightingRenderer::GradientBlendState);
        GFX::FxPrimitive->get_Parameters()->idx_get(u"World")->SetValue(matrix);
        
        {
            auto effectPass_enumerator = (GFX::FxPrimitive->get_CurrentTechnique()->get_Passes())->GetEnumerator();
            while (effectPass_enumerator->MoveNext())
            {
                auto&& effectPass = effectPass_enumerator->get_Current();
                
                effectPass->Apply();
                Engine::get_Instance()->get_GraphicsDevice()->DrawUserIndexedPrimitives<Microsoft::Xna::Framework::Graphics::VertexPositionColor>(Microsoft::Xna::Framework::Graphics::PrimitiveType::TriangleList, this->verts, 0, this->vertexCount, this->indices, 0, this->indexCount / 3);
            }
        }
    }
}

void LightingRenderer::DrawLightOccluders(Microsoft::Xna::Framework::Matrix matrix, System::SharedPtr<Level> level)
{
    this->StartDrawingPrimitives();
    Microsoft::Xna::Framework::Rectangle tileBounds = level->Session->MapData->TileBounds;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>> components = level->get_Tracker()->GetComponents<System::SharedPtr<LightOcclude> >();
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>> components2 = level->get_Tracker()->GetComponents<System::SharedPtr<EffectCutout> >();
    
    {
        auto component_enumerator = (components)->GetEnumerator();
        while (component_enumerator->MoveNext())
        {
            auto&& component = component_enumerator->get_Current();
            
            System::SharedPtr<LightOcclude> lightOcclude = System::ExplicitCast<Celeste::LightOcclude>(component);
            if (lightOcclude->Visible && lightOcclude->get_Entity()->Visible)
            {
                lightOcclude->RenderBounds = Microsoft::Xna::Framework::Rectangle(lightOcclude->get_Left(), lightOcclude->get_Top(), lightOcclude->get_Width(), lightOcclude->get_Height());
            }
        }
    }
    for (int32_t i = 0; i < 64; i++)
    {
        System::SharedPtr<VertexLight> vertexLight = this->lights[i];
        if (vertexLight != nullptr && vertexLight->Dirty)
        {
            Microsoft::Xna::Framework::Vector2 vector = vertexLight->InSolid ? vertexLight->LastNonSolidPosition : vertexLight->get_Center();
            Microsoft::Xna::Framework::Rectangle rectangle((int32_t)(vector.X - vertexLight->get_EndRadius()), (int32_t)(vector.Y - vertexLight->get_EndRadius()), (int32_t)vertexLight->get_EndRadius() * 2, (int32_t)vertexLight->get_EndRadius() * 2);
            Microsoft::Xna::Framework::Vector3 center = this->GetCenter(i);
            Microsoft::Xna::Framework::Color mask = this->GetMask(i, 0.f, 1.f);
            
            {
                auto component2_enumerator = (components)->GetEnumerator();
                while (component2_enumerator->MoveNext())
                {
                    auto&& component2 = component2_enumerator->get_Current();
                    
                    System::SharedPtr<LightOcclude> lightOcclude2 = System::ExplicitCast<Celeste::LightOcclude>(component2);
                    if (lightOcclude2->Visible && lightOcclude2->get_Entity()->Visible && lightOcclude2->Alpha > 0.f)
                    {
                        Microsoft::Xna::Framework::Rectangle rect = lightOcclude2->RenderBounds;
                        if (rect.Intersects(rectangle))
                        {
                            rect = Calc::ClampTo(rect, rectangle);
                            Microsoft::Xna::Framework::Color mask2 = this->GetMask(i, 1.f - lightOcclude2->Alpha, 1.f);
                            if (rect.get_Bottom() > rectangle.get_Top() && rect.get_Bottom() < rectangle.get_Center().Y)
                            {
                                this->SetOccluder(center, mask2, vector, Microsoft::Xna::Framework::Vector2((float)rect.get_Left(), (float)rect.get_Bottom()), Microsoft::Xna::Framework::Vector2((float)rect.get_Right(), (float)rect.get_Bottom()));
                            }
                            if (rect.get_Top() < rectangle.get_Bottom() && rect.get_Top() > rectangle.get_Center().Y)
                            {
                                this->SetOccluder(center, mask2, vector, Microsoft::Xna::Framework::Vector2((float)rect.get_Left(), (float)rect.get_Top()), Microsoft::Xna::Framework::Vector2((float)rect.get_Right(), (float)rect.get_Top()));
                            }
                            if (rect.get_Right() > rectangle.get_Left() && rect.get_Right() < rectangle.get_Center().X)
                            {
                                this->SetOccluder(center, mask2, vector, Microsoft::Xna::Framework::Vector2((float)rect.get_Right(), (float)rect.get_Top()), Microsoft::Xna::Framework::Vector2((float)rect.get_Right(), (float)rect.get_Bottom()));
                            }
                            if (rect.get_Left() < rectangle.get_Right() && rect.get_Left() > rectangle.get_Center().X)
                            {
                                this->SetOccluder(center, mask2, vector, Microsoft::Xna::Framework::Vector2((float)rect.get_Left(), (float)rect.get_Top()), Microsoft::Xna::Framework::Vector2((float)rect.get_Left(), (float)rect.get_Bottom()));
                            }
                        }
                    }
                }
            }
            int32_t num = rectangle.get_Left() / 8 - tileBounds.get_Left();
            int32_t num2 = rectangle.get_Top() / 8 - tileBounds.get_Top();
            int32_t num3 = rectangle.Height / 8;
            int32_t num4 = rectangle.Width / 8;
            int32_t num5 = num + num4;
            int32_t num6 = num2 + num3;
            for (int32_t j = num2; j < num2 + num3 / 2; j++)
            {
                for (int32_t k = num; k < num5; k++)
                {
                    if (level->SolidsData->SafeCheck(k, j) != u'0' && level->SolidsData->SafeCheck(k, j + 1) == u'0')
                    {
                        int32_t num7 = k;
                        do
                        {
                            k++;
                        } while (k < num5 && level->SolidsData->SafeCheck(k, j) != u'0' && level->SolidsData->SafeCheck(k, j + 1) == u'0');
                        this->SetOccluder(center, mask, vector, Microsoft::Xna::Framework::Vector2((float)(tileBounds.X + num7), (float)(tileBounds.Y + j + 1)) * 8.f, Microsoft::Xna::Framework::Vector2((float)(tileBounds.X + k), (float)(tileBounds.Y + j + 1)) * 8.f);
                    }
                }
            }
            for (int32_t l = num; l < num + num4 / 2; l++)
            {
                for (int32_t m = num2; m < num6; m++)
                {
                    if (level->SolidsData->SafeCheck(l, m) != u'0' && level->SolidsData->SafeCheck(l + 1, m) == u'0')
                    {
                        int32_t num8 = m;
                        do
                        {
                            m++;
                        } while (m < num6 && level->SolidsData->SafeCheck(l, m) != u'0' && level->SolidsData->SafeCheck(l + 1, m) == u'0');
                        this->SetOccluder(center, mask, vector, Microsoft::Xna::Framework::Vector2((float)(tileBounds.X + l + 1), (float)(tileBounds.Y + num8)) * 8.f, Microsoft::Xna::Framework::Vector2((float)(tileBounds.X + l + 1), (float)(tileBounds.Y + m)) * 8.f);
                    }
                }
            }
            for (int32_t n = num2 + num3 / 2; n < num6; n++)
            {
                for (int32_t num9 = num; num9 < num5; num9++)
                {
                    if (level->SolidsData->SafeCheck(num9, n) != u'0' && level->SolidsData->SafeCheck(num9, n - 1) == u'0')
                    {
                        int32_t num10 = num9;
                        do
                        {
                            num9++;
                        } while (num9 < num5 && level->SolidsData->SafeCheck(num9, n) != u'0' && level->SolidsData->SafeCheck(num9, n - 1) == u'0');
                        this->SetOccluder(center, mask, vector, Microsoft::Xna::Framework::Vector2((float)(tileBounds.X + num10), (float)(tileBounds.Y + n)) * 8.f, Microsoft::Xna::Framework::Vector2((float)(tileBounds.X + num9), (float)(tileBounds.Y + n)) * 8.f);
                    }
                }
            }
            for (int32_t num11 = num + num4 / 2; num11 < num5; num11++)
            {
                for (int32_t num12 = num2; num12 < num6; num12++)
                {
                    if (level->SolidsData->SafeCheck(num11, num12) != u'0' && level->SolidsData->SafeCheck(num11 - 1, num12) == u'0')
                    {
                        int32_t num13 = num12;
                        do
                        {
                            num12++;
                        } while (num12 < num6 && level->SolidsData->SafeCheck(num11, num12) != u'0' && level->SolidsData->SafeCheck(num11 - 1, num12) == u'0');
                        this->SetOccluder(center, mask, vector, Microsoft::Xna::Framework::Vector2((float)(tileBounds.X + num11), (float)(tileBounds.Y + num13)) * 8.f, Microsoft::Xna::Framework::Vector2((float)(tileBounds.X + num11), (float)(tileBounds.Y + num12)) * 8.f);
                    }
                }
            }
            
            {
                auto component3_enumerator = (components2)->GetEnumerator();
                while (component3_enumerator->MoveNext())
                {
                    auto&& component3 = component3_enumerator->get_Current();
                    
                    System::SharedPtr<EffectCutout> effectCutout = System::ExplicitCast<Celeste::EffectCutout>(component3);
                    if (effectCutout->Visible && effectCutout->get_Entity()->Visible && effectCutout->Alpha > 0.f)
                    {
                        Microsoft::Xna::Framework::Rectangle rectangle2 = effectCutout->get_Bounds();
                        if (rectangle2.Intersects(rectangle))
                        {
                            rectangle2 = Calc::ClampTo(rectangle2, rectangle);
                            Microsoft::Xna::Framework::Color mask3 = this->GetMask(i, 1.f - effectCutout->Alpha, 1.f);
                            this->SetCutout(center, mask3, vector, (float)rectangle2.X, (float)rectangle2.Y, (float)rectangle2.Width, (float)rectangle2.Height);
                        }
                    }
                }
            }
            for (int32_t num14 = num; num14 < num5; num14++)
            {
                for (int32_t num15 = num2; num15 < num6; num15++)
                {
                    if (level->FgTilesLightMask->Tiles->SafeCheck(num14, num15) != nullptr)
                    {
                        this->SetCutout(center, mask, vector, (float)((tileBounds.X + num14) * 8), (float)((tileBounds.Y + num15) * 8), 8.f, 8.f);
                    }
                }
            }
        }
    }
    if (this->vertexCount > 0)
    {
        Engine::get_Instance()->get_GraphicsDevice()->set_BlendState(LightingRenderer::OccludeBlendState);
        GFX::FxPrimitive->get_Parameters()->idx_get(u"World")->SetValue(matrix);
        
        {
            auto effectPass_enumerator = (GFX::FxPrimitive->get_CurrentTechnique()->get_Passes())->GetEnumerator();
            while (effectPass_enumerator->MoveNext())
            {
                auto&& effectPass = effectPass_enumerator->get_Current();
                
                effectPass->Apply();
                Engine::get_Instance()->get_GraphicsDevice()->DrawUserIndexedPrimitives<Microsoft::Xna::Framework::Graphics::VertexPositionColor>(Microsoft::Xna::Framework::Graphics::PrimitiveType::TriangleList, this->verts, 0, this->vertexCount, this->indices, 0, this->indexCount / 3);
            }
        }
    }
}

Microsoft::Xna::Framework::Color LightingRenderer::GetMask(int32_t index, float maskOn, float maskOff)
{
    int32_t num = index / 16;
    return Microsoft::Xna::Framework::Color((num == 0) ? maskOn : maskOff, (num == 1) ? maskOn : maskOff, (num == 2) ? maskOn : maskOff, (num == 3) ? maskOn : maskOff);
}

Microsoft::Xna::Framework::Vector3 LightingRenderer::GetCenter(int32_t index)
{
    int32_t num = index % 16;
    return Microsoft::Xna::Framework::Vector3(128.f * ((float)(num % 4) + 0.5f) * 2.f, 128.f * ((float)(num / 4) + 0.5f) * 2.f, 0.f);
}

void LightingRenderer::StartDrawingPrimitives()
{
    this->vertexCount = 0;
    this->indexCount = 0;
}

void LightingRenderer::SetClear(int32_t index)
{
    Microsoft::Xna::Framework::Vector3 center = this->GetCenter(index);
    Microsoft::Xna::Framework::Color mask = this->GetMask(index, 0.f, 1.f);
    System::ArrayPtr<int32_t> array = this->indices;
    int32_t num = this->indexCount;
    this->indexCount = num + 1;
    array[num] = this->vertexCount;
    System::ArrayPtr<int32_t> array2 = this->indices;
    num = this->indexCount;
    this->indexCount = num + 1;
    array2[num] = this->vertexCount + 1;
    System::ArrayPtr<int32_t> array3 = this->indices;
    num = this->indexCount;
    this->indexCount = num + 1;
    array3[num] = this->vertexCount + 2;
    System::ArrayPtr<int32_t> array4 = this->indices;
    num = this->indexCount;
    this->indexCount = num + 1;
    array4[num] = this->vertexCount;
    System::ArrayPtr<int32_t> array5 = this->indices;
    num = this->indexCount;
    this->indexCount = num + 1;
    array5[num] = this->vertexCount + 2;
    System::ArrayPtr<int32_t> array6 = this->indices;
    num = this->indexCount;
    this->indexCount = num + 1;
    array6[num] = this->vertexCount + 3;
    this->verts[this->vertexCount].Position = center + Microsoft::Xna::Framework::Vector3(-128.f, -128.f, 0.f);
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> array7 = this->verts;
    num = this->vertexCount;
    this->vertexCount = num + 1;
    array7[num].Color = mask;
    this->verts[this->vertexCount].Position = center + Microsoft::Xna::Framework::Vector3(128.f, -128.f, 0.f);
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> array8 = this->verts;
    num = this->vertexCount;
    this->vertexCount = num + 1;
    array8[num].Color = mask;
    this->verts[this->vertexCount].Position = center + Microsoft::Xna::Framework::Vector3(128.f, 128.f, 0.f);
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> array9 = this->verts;
    num = this->vertexCount;
    this->vertexCount = num + 1;
    array9[num].Color = mask;
    this->verts[this->vertexCount].Position = center + Microsoft::Xna::Framework::Vector3(-128.f, 128.f, 0.f);
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> array10 = this->verts;
    num = this->vertexCount;
    this->vertexCount = num + 1;
    array10[num].Color = mask;
}

void LightingRenderer::SetGradient(int32_t index, float startFade, float endFade)
{
    Microsoft::Xna::Framework::Vector3 center = this->GetCenter(index);
    Microsoft::Xna::Framework::Color mask = this->GetMask(index, 1.f, 0.f);
    int32_t num = this->vertexCount;
    this->verts[this->vertexCount].Position = center;
    this->verts[this->vertexCount].Color = mask;
    this->vertexCount++;
    for (int32_t i = 0; i < 20; i++)
    {
        this->verts[this->vertexCount].Position = center + this->angles[i] * startFade;
        this->verts[this->vertexCount].Color = mask;
        this->vertexCount++;
        this->verts[this->vertexCount].Position = center + this->angles[i] * endFade;
        this->verts[this->vertexCount].Color = Microsoft::Xna::Framework::Color::get_Transparent();
        this->vertexCount++;
        int32_t num2 = i;
        int32_t num3 = (i + 1) % 20;
        System::ArrayPtr<int32_t> array = this->indices;
        int32_t num4 = this->indexCount;
        this->indexCount = num4 + 1;
        array[num4] = num;
        System::ArrayPtr<int32_t> array2 = this->indices;
        num4 = this->indexCount;
        this->indexCount = num4 + 1;
        array2[num4] = num + 1 + num2 * 2;
        System::ArrayPtr<int32_t> array3 = this->indices;
        num4 = this->indexCount;
        this->indexCount = num4 + 1;
        array3[num4] = num + 1 + num3 * 2;
        System::ArrayPtr<int32_t> array4 = this->indices;
        num4 = this->indexCount;
        this->indexCount = num4 + 1;
        array4[num4] = num + 1 + num2 * 2;
        System::ArrayPtr<int32_t> array5 = this->indices;
        num4 = this->indexCount;
        this->indexCount = num4 + 1;
        array5[num4] = num + 2 + num2 * 2;
        System::ArrayPtr<int32_t> array6 = this->indices;
        num4 = this->indexCount;
        this->indexCount = num4 + 1;
        array6[num4] = num + 2 + num3 * 2;
        System::ArrayPtr<int32_t> array7 = this->indices;
        num4 = this->indexCount;
        this->indexCount = num4 + 1;
        array7[num4] = num + 1 + num2 * 2;
        System::ArrayPtr<int32_t> array8 = this->indices;
        num4 = this->indexCount;
        this->indexCount = num4 + 1;
        array8[num4] = num + 2 + num3 * 2;
        System::ArrayPtr<int32_t> array9 = this->indices;
        num4 = this->indexCount;
        this->indexCount = num4 + 1;
        array9[num4] = num + 1 + num3 * 2;
    }
}

void LightingRenderer::SetOccluder(Microsoft::Xna::Framework::Vector3 center, Microsoft::Xna::Framework::Color mask, Microsoft::Xna::Framework::Vector2 light, Microsoft::Xna::Framework::Vector2 edgeA, Microsoft::Xna::Framework::Vector2 edgeB)
{
    Microsoft::Xna::Framework::Vector2 vector = Calc::Floor((edgeA - light));
    Microsoft::Xna::Framework::Vector2 vector2 = Calc::Floor((edgeB - light));
    float num = Calc::Angle(vector);
    float num2 = Calc::Angle(vector2);
    int32_t num3 = this->vertexCount;
    this->verts[this->vertexCount].Position = center + Microsoft::Xna::Framework::Vector3(vector, 0.f);
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> array = this->verts;
    int32_t num4 = this->vertexCount;
    this->vertexCount = num4 + 1;
    array[num4].Color = mask;
    this->verts[this->vertexCount].Position = center + Microsoft::Xna::Framework::Vector3(vector2, 0.f);
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> array2 = this->verts;
    num4 = this->vertexCount;
    this->vertexCount = num4 + 1;
    array2[num4].Color = mask;
    while (num != num2)
    {
        this->verts[this->vertexCount].Position = center + Microsoft::Xna::Framework::Vector3(Calc::AngleToVector(num, 128.f), 0.f);
        this->verts[this->vertexCount].Color = mask;
        System::ArrayPtr<int32_t> array3 = this->indices;
        num4 = this->indexCount;
        this->indexCount = num4 + 1;
        array3[num4] = num3;
        System::ArrayPtr<int32_t> array4 = this->indices;
        num4 = this->indexCount;
        this->indexCount = num4 + 1;
        array4[num4] = this->vertexCount;
        System::ArrayPtr<int32_t> array5 = this->indices;
        num4 = this->indexCount;
        this->indexCount = num4 + 1;
        array5[num4] = this->vertexCount + 1;
        this->vertexCount++;
        num = Calc::AngleApproach(num, num2, 0.7853982f);
    }
    this->verts[this->vertexCount].Position = center + Microsoft::Xna::Framework::Vector3(Calc::AngleToVector(num, 128.f), 0.f);
    this->verts[this->vertexCount].Color = mask;
    System::ArrayPtr<int32_t> array6 = this->indices;
    num4 = this->indexCount;
    this->indexCount = num4 + 1;
    array6[num4] = num3;
    System::ArrayPtr<int32_t> array7 = this->indices;
    num4 = this->indexCount;
    this->indexCount = num4 + 1;
    array7[num4] = this->vertexCount;
    System::ArrayPtr<int32_t> array8 = this->indices;
    num4 = this->indexCount;
    this->indexCount = num4 + 1;
    array8[num4] = num3 + 1;
    this->vertexCount++;
}

void LightingRenderer::SetCutout(Microsoft::Xna::Framework::Vector3 center, Microsoft::Xna::Framework::Color mask, Microsoft::Xna::Framework::Vector2 light, float x, float y, float width, float height)
{
    System::ArrayPtr<int32_t> array = this->indices;
    int32_t num = this->indexCount;
    this->indexCount = num + 1;
    array[num] = this->vertexCount;
    System::ArrayPtr<int32_t> array2 = this->indices;
    num = this->indexCount;
    this->indexCount = num + 1;
    array2[num] = this->vertexCount + 1;
    System::ArrayPtr<int32_t> array3 = this->indices;
    num = this->indexCount;
    this->indexCount = num + 1;
    array3[num] = this->vertexCount + 2;
    System::ArrayPtr<int32_t> array4 = this->indices;
    num = this->indexCount;
    this->indexCount = num + 1;
    array4[num] = this->vertexCount;
    System::ArrayPtr<int32_t> array5 = this->indices;
    num = this->indexCount;
    this->indexCount = num + 1;
    array5[num] = this->vertexCount + 2;
    System::ArrayPtr<int32_t> array6 = this->indices;
    num = this->indexCount;
    this->indexCount = num + 1;
    array6[num] = this->vertexCount + 3;
    this->verts[this->vertexCount].Position = center + Microsoft::Xna::Framework::Vector3(x - light.X, y - light.Y, 0.f);
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> array7 = this->verts;
    num = this->vertexCount;
    this->vertexCount = num + 1;
    array7[num].Color = mask;
    this->verts[this->vertexCount].Position = center + Microsoft::Xna::Framework::Vector3(x + width - light.X, y - light.Y, 0.f);
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> array8 = this->verts;
    num = this->vertexCount;
    this->vertexCount = num + 1;
    array8[num].Color = mask;
    this->verts[this->vertexCount].Position = center + Microsoft::Xna::Framework::Vector3(x + width - light.X, y + height - light.Y, 0.f);
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> array9 = this->verts;
    num = this->vertexCount;
    this->vertexCount = num + 1;
    array9[num].Color = mask;
    this->verts[this->vertexCount].Position = center + Microsoft::Xna::Framework::Vector3(x - light.X, y + height - light.Y, 0.f);
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> array10 = this->verts;
    num = this->vertexCount;
    this->vertexCount = num + 1;
    array10[num].Color = mask;
}

void LightingRenderer::DrawLight(int32_t index, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, float radius)
{
    Microsoft::Xna::Framework::Vector3 center = this->GetCenter(index);
    Microsoft::Xna::Framework::Color mask = this->GetMask(index, 1.f, 0.f);
    System::ArrayPtr<int32_t> array = this->indices;
    int32_t num = this->indexCount;
    this->indexCount = num + 1;
    array[num] = this->vertexCount;
    System::ArrayPtr<int32_t> array2 = this->indices;
    num = this->indexCount;
    this->indexCount = num + 1;
    array2[num] = this->vertexCount + 1;
    System::ArrayPtr<int32_t> array3 = this->indices;
    num = this->indexCount;
    this->indexCount = num + 1;
    array3[num] = this->vertexCount + 2;
    System::ArrayPtr<int32_t> array4 = this->indices;
    num = this->indexCount;
    this->indexCount = num + 1;
    array4[num] = this->vertexCount;
    System::ArrayPtr<int32_t> array5 = this->indices;
    num = this->indexCount;
    this->indexCount = num + 1;
    array5[num] = this->vertexCount + 2;
    System::ArrayPtr<int32_t> array6 = this->indices;
    num = this->indexCount;
    this->indexCount = num + 1;
    array6[num] = this->vertexCount + 3;
    this->resultVerts[this->vertexCount].Position = Microsoft::Xna::Framework::Vector3(position + Microsoft::Xna::Framework::Vector2(-radius, -radius), 0.f);
    this->resultVerts[this->vertexCount].Color = color;
    this->resultVerts[this->vertexCount].Mask = mask;
    System::ArrayPtr<LightingRenderer::VertexPositionColorMaskTexture> array7 = this->resultVerts;
    num = this->vertexCount;
    this->vertexCount = num + 1;
    array7[num].Texcoord = Microsoft::Xna::Framework::Vector2(center.X - radius, center.Y - radius) / 1024.f;
    this->resultVerts[this->vertexCount].Position = Microsoft::Xna::Framework::Vector3(position + Microsoft::Xna::Framework::Vector2(radius, -radius), 0.f);
    this->resultVerts[this->vertexCount].Color = color;
    this->resultVerts[this->vertexCount].Mask = mask;
    System::ArrayPtr<LightingRenderer::VertexPositionColorMaskTexture> array8 = this->resultVerts;
    num = this->vertexCount;
    this->vertexCount = num + 1;
    array8[num].Texcoord = Microsoft::Xna::Framework::Vector2(center.X + radius, center.Y - radius) / 1024.f;
    this->resultVerts[this->vertexCount].Position = Microsoft::Xna::Framework::Vector3(position + Microsoft::Xna::Framework::Vector2(radius, radius), 0.f);
    this->resultVerts[this->vertexCount].Color = color;
    this->resultVerts[this->vertexCount].Mask = mask;
    System::ArrayPtr<LightingRenderer::VertexPositionColorMaskTexture> array9 = this->resultVerts;
    num = this->vertexCount;
    this->vertexCount = num + 1;
    array9[num].Texcoord = Microsoft::Xna::Framework::Vector2(center.X + radius, center.Y + radius) / 1024.f;
    this->resultVerts[this->vertexCount].Position = Microsoft::Xna::Framework::Vector3(position + Microsoft::Xna::Framework::Vector2(-radius, radius), 0.f);
    this->resultVerts[this->vertexCount].Color = color;
    this->resultVerts[this->vertexCount].Mask = mask;
    System::ArrayPtr<LightingRenderer::VertexPositionColorMaskTexture> array10 = this->resultVerts;
    num = this->vertexCount;
    this->vertexCount = num + 1;
    array10[num].Texcoord = Microsoft::Xna::Framework::Vector2(center.X - radius, center.Y + radius) / 1024.f;
}

void LightingRenderer::Render(System::SharedPtr<Monocle::Scene> scene)
{
    GFX::FxDither->set_CurrentTechnique(GFX::FxDither->get_Techniques()->idx_get(u"InvertDither"));
    GFX::FxDither->get_Parameters()->idx_get(u"size")->SetValue(Microsoft::Xna::Framework::Vector2((float)GameplayBuffers::Light->get_Width(), (float)GameplayBuffers::Light->get_Height()));
    Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, GFX::DestinationTransparencySubtract, Microsoft::Xna::Framework::Graphics::SamplerState::PointClamp, Microsoft::Xna::Framework::Graphics::DepthStencilState::None, Microsoft::Xna::Framework::Graphics::RasterizerState::CullNone, GFX::FxDither, Microsoft::Xna::Framework::Matrix::get_Identity());
    Draw::get_SpriteBatch()->Draw(System::ExplicitCast<Microsoft::Xna::Framework::Graphics::Texture2D>(VirtualRenderTarget::to_RenderTarget2D(GameplayBuffers::Light)), Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Color::get_White() * Microsoft::Xna::Framework::MathHelper::Clamp(this->Alpha, 0.f, 1.f));
    Draw::get_SpriteBatch()->End();
}

LightingRenderer::__StaticConstructor__::__StaticConstructor__()
{
    GradientBlendState = [&]{ auto tmp_0 = System::MakeObject<Microsoft::Xna::Framework::Graphics::BlendState>(); tmp_0->set_AlphaBlendFunction(Microsoft::Xna::Framework::Graphics::BlendFunction::Max); tmp_0->set_ColorBlendFunction(Microsoft::Xna::Framework::Graphics::BlendFunction::Max); tmp_0->set_ColorSourceBlend(Microsoft::Xna::Framework::Graphics::Blend::One); tmp_0->set_ColorDestinationBlend(Microsoft::Xna::Framework::Graphics::Blend::One); tmp_0->set_AlphaSourceBlend(Microsoft::Xna::Framework::Graphics::Blend::One); tmp_0->set_AlphaDestinationBlend(Microsoft::Xna::Framework::Graphics::Blend::One); return tmp_0; }();
    OccludeBlendState = [&]{ auto tmp_1 = System::MakeObject<Microsoft::Xna::Framework::Graphics::BlendState>(); tmp_1->set_AlphaBlendFunction(Microsoft::Xna::Framework::Graphics::BlendFunction::Min); tmp_1->set_ColorBlendFunction(Microsoft::Xna::Framework::Graphics::BlendFunction::Min); tmp_1->set_ColorSourceBlend(Microsoft::Xna::Framework::Graphics::Blend::One); tmp_1->set_ColorDestinationBlend(Microsoft::Xna::Framework::Graphics::Blend::One); tmp_1->set_AlphaSourceBlend(Microsoft::Xna::Framework::Graphics::Blend::One); tmp_1->set_AlphaDestinationBlend(Microsoft::Xna::Framework::Graphics::Blend::One); return tmp_1; }();
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void LightingRenderer::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Renderer::GetSharedMembers(result);
    
    result.Add("Celeste::LightingRenderer::BaseColor", this->BaseColor);
    result.Add("Celeste::LightingRenderer::verts", this->verts);
    result.Add("Celeste::LightingRenderer::resultVerts", this->resultVerts);
    result.Add("Celeste::LightingRenderer::indices", this->indices);
    result.Add("Celeste::LightingRenderer::lights", this->lights);
    result.Add("Celeste::LightingRenderer::spotlight", this->spotlight);
    result.Add("Celeste::LightingRenderer::angles", this->angles);
}
#endif

} // namespace Celeste
