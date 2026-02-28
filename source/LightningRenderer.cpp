#include "LightningRenderer.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/object_ext.h>
#include <system/math.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator_ng.h>
#include <system/collections/ienumerator.h>

#include "Tags.h"
#include "SoundSource.h"
#include "Settings.h"
#include "Monocle/VirtualRenderTarget.h"
#include "Monocle/VirtualMap.h"
#include "Monocle/SimpleCurve.h"
#include "Monocle/Scene.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Camera.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Lightning.h"
#include "Level.h"
#include "GFX.h"
#include "GameplayRenderer.h"
#include "GameplayBuffers.h"
#include "CustomBloom.h"
#include "BeforeRenderHook.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2694537049u, ::Celeste::LightningRenderer::Bolt, ThisTypeBaseTypesInfo);

LightningRenderer::Bolt::Bolt(Microsoft::Xna::Framework::Color color, float scale, int32_t width, int32_t height)
    : nodes(System::MakeObject<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>>())
    , visible(false), size(0), gap(0), alpha(0), seed(0), flash(0), scale(0), width(0), height(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->color = color;
    this->width = width;
    this->height = height;
    this->scale = scale;
    this->routine = System::MakeObject<Coroutine>(this->Run(), true);
}

void LightningRenderer::Bolt::Update(System::SharedPtr<Monocle::Scene> scene)
{
    this->routine->Update();
    this->flash = Calc::Approach(this->flash, 0.f, Engine::get_DeltaTime() * 2.f);
}

System::SharedPtr<System::Collections::IEnumerator> LightningRenderer::Bolt::Run()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return Calc.Random.Range (0f, 4f);
    
    for (; ; )
    {
        System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>> list = System::MakeObject<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>>();
        for (int32_t j = 0; j < 3; j++)
        {
            Microsoft::Xna::Framework::Vector2 vector = Calc::Choose(Calc::Random, Microsoft::Xna::Framework::Vector2(0.f, (float)Calc::Range(Calc::Random, 8, this->height - 16)), Microsoft::Xna::Framework::Vector2((float)Calc::Range(Calc::Random, 8, this->width - 16), 0.f), Microsoft::Xna::Framework::Vector2((float)this->width, (float)Calc::Range(Calc::Random, 8, this->height - 16)), Microsoft::Xna::Framework::Vector2((float)Calc::Range(Calc::Random, 8, this->width - 16), (float)this->height));
            Microsoft::Xna::Framework::Vector2 item = (vector.X <= 0.f || vector.X >= (float)this->width) ? Microsoft::Xna::Framework::Vector2((float)this->width - vector.X, vector.Y) : Microsoft::Xna::Framework::Vector2(vector.X, (float)this->height - vector.Y);
            list->Add(vector);
            list->Add(item);
        }
        System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>> list2 = System::MakeObject<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>>();
        for (int32_t k = 0; k < 3; k++)
        {
            list2->Add(Microsoft::Xna::Framework::Vector2(Calc::Range(Calc::Random, 0.25f, 0.75f) * (float)this->width, Calc::Range(Calc::Random, 0.25f, 0.75f) * (float)this->height));
        }
        this->nodes->Clear();
        
        {
            auto vector2_enumerator = (list)->GetEnumerator();
            while (vector2_enumerator->MoveNext())
            {
                auto&& vector2 = vector2_enumerator->get_Current();
                
                this->nodes->Add(vector2);
                this->nodes->Add(Calc::ClosestTo(list2, vector2));
            }
        }
        Microsoft::Xna::Framework::Vector2 item2 = list2->idx_get(list2->get_Count() - 1);
        
        {
            auto vector3_enumerator = (list2)->GetEnumerator();
            while (vector3_enumerator->MoveNext())
            {
                auto&& vector3 = vector3_enumerator->get_Current();
                
                this->nodes->Add(item2);
                this->nodes->Add(vector3);
                item2 = vector3;
            }
        }
        this->flash = 1.f;
        this->visible = true;
        this->size = 5.f;
        this->gap = 0.f;
        this->alpha = 1.f;
        int32_t num;
        for (int32_t i = 0; i < 4; i = num + 1)
        {
            this->seed = (uint32_t)Calc::Random->Next();
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return 0.1f;
            
            num = i;
        }
        for (int32_t i = 0; i < 5; i = num + 1)
        {
            if (!Settings::Instance->DisableFlashes)
            {
                this->visible = false;
            }
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return 0.05f + (float)i * 0.02f;
            
            float num2 = (float)i / 5.f;
            this->visible = true;
            this->size = (1.f - num2) * 5.f;
            this->gap = num2;
            this->alpha = 1.f - num2;
            this->visible = true;
            this->seed = (uint32_t)Calc::Random->Next();
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return 0.025f;
            
            num = i;
        }
        this->visible = false;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return Calc.Random.Range (4f, 8f);
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void LightningRenderer::Bolt::Render()
{
    if (this->flash > 0.f && !Settings::Instance->DisableFlashes)
    {
        Draw::Rect(0.f, 0.f, (float)this->width, (float)this->height, Microsoft::Xna::Framework::Color::get_White() * this->flash * 0.15f * this->scale);
    }
    if (this->visible)
    {
        for (int32_t i = 0; i < this->nodes->get_Count(); i += 2)
        {
            LightningRenderer::DrawFatLightning(this->seed, this->nodes->idx_get(i), this->nodes->idx_get(i + 1), this->size * this->scale, this->gap, this->color * this->alpha);
        }
    }
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void LightningRenderer::Bolt::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::LightningRenderer::Bolt::nodes", this->nodes);
    result.Add("Celeste::LightningRenderer::Bolt::routine", this->routine);
    result.Add("Celeste::LightningRenderer::Bolt::color", this->color);
}
#endif

RTTI_INFO_IMPL_HASH(650126785u, ::Celeste::LightningRenderer::Edge, ThisTypeBaseTypesInfo);

LightningRenderer::Edge::Edge(System::SharedPtr<Lightning> parent, Microsoft::Xna::Framework::Vector2 a, Microsoft::Xna::Framework::Vector2 b)
    : Visible(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Parent = parent;
    this->Visible = true;
    this->A = a;
    this->B = b;
    this->Min = Microsoft::Xna::Framework::Vector2(System::Math::Min(a.X, b.X), System::Math::Min(a.Y, b.Y));
    this->Max = Microsoft::Xna::Framework::Vector2(System::Math::Max(a.X, b.X), System::Math::Max(a.Y, b.Y));
}

bool LightningRenderer::Edge::InView(Microsoft::Xna::Framework::Rectangle& view)
{
    return (float)view.get_Left() < this->Parent->get_X() + this->Max.X && (float)view.get_Right() > this->Parent->get_X() + this->Min.X && (float)view.get_Top() < this->Parent->get_Y() + this->Max.Y && (float)view.get_Bottom() > this->Parent->get_Y() + this->Min.Y;
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void LightningRenderer::Edge::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::LightningRenderer::Edge::Parent", this->Parent);
    result.Add("Celeste::LightningRenderer::Edge::A", this->A);
    result.Add("Celeste::LightningRenderer::Edge::B", this->B);
    result.Add("Celeste::LightningRenderer::Edge::Min", this->Min);
    result.Add("Celeste::LightningRenderer::Edge::Max", this->Max);
}
#endif


RTTI_INFO_IMPL_HASH(4018790820u, ::Celeste::LightningRenderer, ThisTypeBaseTypesInfo);

const int32_t LightningRenderer::BoltBufferSize = 160;

LightningRenderer::LightningRenderer() : Fade(0), UpdateSeeds(true), DrawEdges(true)
    , list(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Lightning>>>())
    , edges(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<LightningRenderer::Edge>>>())
    , bolts(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<LightningRenderer::Bolt>>>())
    , edgeSeed(0), leapSeed(0), dirty(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->electricityColors = System::MakeArray<Microsoft::Xna::Framework::Color>({Calc::HexToColor(u"fcf579"), Calc::HexToColor(u"8cf7e2")});
    
    Monocle::Entity::set_Tag((BitTag::to_Int32(Tags::Global) | BitTag::to_Int32(Tags::TransitionUpdate)));
    Monocle::Entity::set_Depth(-1000100);
    this->electricityColorsLerped = System::MakeArray<Microsoft::Xna::Framework::Color>(this->electricityColors->get_Length());
    Monocle::Entity::Add(System::MakeObject<CustomBloom>(static_cast<System::Action<>>(System::Delegate<void()>(&LightningRenderer::OnRenderBloom, this))));
    Monocle::Entity::Add(System::MakeObject<BeforeRenderHook>(static_cast<System::Action<>>(System::Delegate<void()>(&LightningRenderer::OnBeforeRender, this))));
    Monocle::Entity::Add(this->AmbientSfx = System::MakeObject<SoundSource>());
    this->AmbientSfx->DisposeOnTransition = false;
}

void LightningRenderer::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Awake(scene);
    for (int32_t i = 0; i < 4; i++)
    {
        this->bolts->Add(System::MakeObject<LightningRenderer::Bolt>(this->electricityColors[0], 1.f, 160, 160));
        this->bolts->Add(System::MakeObject<LightningRenderer::Bolt>(this->electricityColors[1], 0.35f, 160, 160));
    }
}

void LightningRenderer::StartAmbience()
{
    if (!this->AmbientSfx->get_Playing())
    {
        this->AmbientSfx->Play(u"event:/new_content/env/10_electricity", nullptr, 0.f);
    }
}

void LightningRenderer::StopAmbience()
{
    this->AmbientSfx->Stop(true);
}

void LightningRenderer::Reset()
{
    this->UpdateSeeds = true;
    this->Fade = 0.f;
}

void LightningRenderer::Track(System::SharedPtr<Lightning> block)
{
    this->list->Add(block);
    if (this->tiles == nullptr)
    {
        this->levelTileBounds = (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->get_TileBounds();
        this->tiles = System::MakeObject<VirtualMap<bool>>(this->levelTileBounds.Width, this->levelTileBounds.Height, false);
    }
    for (int32_t i = (int32_t)block->get_X() / 8; i < ((int32_t)block->get_X() + block->VisualWidth) / 8; i++)
    {
        for (int32_t j = (int32_t)block->get_Y() / 8; j < ((int32_t)block->get_Y() + block->VisualHeight) / 8; j++)
        {
            this->tiles->idx_set(i - this->levelTileBounds.X, j - this->levelTileBounds.Y, true);
        }
    }
    this->dirty = true;
}

void LightningRenderer::Untrack(System::SharedPtr<Lightning> block)
{
    this->list->Remove(block);
    if (this->list->get_Count() <= 0)
    {
        this->tiles.reset();
    }
    else
    {
        int32_t num = (int32_t)block->get_X() / 8;
        while ((float)num < block->get_Right() / 8.f)
        {
            int32_t num2 = (int32_t)block->get_Y() / 8;
            while ((float)num2 < block->get_Bottom() / 8.f)
            {
                this->tiles->idx_set(num - this->levelTileBounds.X, num2 - this->levelTileBounds.Y, false);
                num2++;
            }
            num++;
        }
    }
    this->dirty = true;
}

void LightningRenderer::Update()
{
    if (this->dirty)
    {
        this->RebuildEdges();
    }
    this->ToggleEdges(false);
    if (this->list->get_Count() > 0)
    {
        
        {
            auto bolt_enumerator = (this->bolts)->GetEnumerator();
            while (bolt_enumerator->MoveNext())
            {
                auto&& bolt = bolt_enumerator->get_Current();
                
                bolt->Update(Monocle::Entity::get_Scene());
            }
        }
        if (this->UpdateSeeds)
        {
            if (Monocle::Entity::get_Scene()->OnInterval(0.1f))
            {
                this->edgeSeed = (uint32_t)Calc::Random->Next();
            }
            if (Monocle::Entity::get_Scene()->OnInterval(0.7f))
            {
                this->leapSeed = (uint32_t)Calc::Random->Next();
            }
        }
    }
}

void LightningRenderer::ToggleEdges(bool immediate /* = false*/)
{
    System::SharedPtr<Camera> camera = (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Camera;
    Microsoft::Xna::Framework::Rectangle rectangle((int32_t)camera->get_Left() - 4, (int32_t)camera->get_Top() - 4, (int32_t)(camera->get_Right() - camera->get_Left()) + 8, (int32_t)(camera->get_Bottom() - camera->get_Top()) + 8);
    for (int32_t i = 0; i < this->edges->get_Count(); i++)
    {
        if (immediate)
        {
            this->edges->idx_get(i)->Visible = this->edges->idx_get(i)->InView(System::Ref(rectangle));
        }
        else if (!this->edges->idx_get(i)->Visible && Monocle::Entity::get_Scene()->OnInterval(0.05f, (float)i * 0.01f) && this->edges->idx_get(i)->InView(System::Ref(rectangle)))
        {
            this->edges->idx_get(i)->Visible = true;
        }
        else if (this->edges->idx_get(i)->Visible && Monocle::Entity::get_Scene()->OnInterval(0.25f, (float)i * 0.01f) && !this->edges->idx_get(i)->InView(System::Ref(rectangle)))
        {
            this->edges->idx_get(i)->Visible = false;
        }
    }
}

void LightningRenderer::RebuildEdges()
{
    this->dirty = false;
    this->edges->Clear();
    if (this->list->get_Count() > 0)
    {
        System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
        int32_t left = level->get_TileBounds().get_Left();
        int32_t top = level->get_TileBounds().get_Top();
        int32_t right = level->get_TileBounds().get_Right();
        int32_t bottom = level->get_TileBounds().get_Bottom();
        System::ArrayPtr<Microsoft::Xna::Framework::Point> array = System::MakeArray<Microsoft::Xna::Framework::Point>({Microsoft::Xna::Framework::Point(0, -1), Microsoft::Xna::Framework::Point(0, 1), Microsoft::Xna::Framework::Point(-1, 0), Microsoft::Xna::Framework::Point(1, 0)});
        
        {
            auto lightning_enumerator = (this->list)->GetEnumerator();
            while (lightning_enumerator->MoveNext())
            {
                auto&& lightning = lightning_enumerator->get_Current();
                
                int32_t num = (int32_t)lightning->get_X() / 8;
                while ((float)num < lightning->get_Right() / 8.f)
                {
                    int32_t num2 = (int32_t)lightning->get_Y() / 8;
                    while ((float)num2 < lightning->get_Bottom() / 8.f)
                    {
                        
                        {
                            for (Microsoft::Xna::Framework::Point point : array)
                            {
                                Microsoft::Xna::Framework::Point point2(-point.Y, point.X);
                                if (!this->Inside(num + point.X, num2 + point.Y) && (!this->Inside(num - point2.X, num2 - point2.Y) || this->Inside(num + point.X - point2.X, num2 + point.Y - point2.Y)))
                                {
                                    Microsoft::Xna::Framework::Point point3(num, num2);
                                    Microsoft::Xna::Framework::Point point4(num + point2.X, num2 + point2.Y);
                                    Microsoft::Xna::Framework::Vector2 value = Microsoft::Xna::Framework::Vector2(4.f) + Microsoft::Xna::Framework::Vector2((float)(point.X - point2.X), (float)(point.Y - point2.Y)) * 4.f;
                                    int32_t num3 = 1;
                                    while (this->Inside(point4.X, point4.Y) && !this->Inside(point4.X + point.X, point4.Y + point.Y))
                                    {
                                        point4.X += point2.X;
                                        point4.Y += point2.Y;
                                        num3++;
                                        if (num3 > 8)
                                        {
                                            Microsoft::Xna::Framework::Vector2 a = Microsoft::Xna::Framework::Vector2((float)point3.X, (float)point3.Y) * 8.f + value - lightning->Position;
                                            Microsoft::Xna::Framework::Vector2 b = Microsoft::Xna::Framework::Vector2((float)point4.X, (float)point4.Y) * 8.f + value - lightning->Position;
                                            this->edges->Add(System::MakeObject<LightningRenderer::Edge>(lightning, a, b));
                                            num3 = 0;
                                            point3 = point4;
                                        }
                                    }
                                    if (num3 > 0)
                                    {
                                        Microsoft::Xna::Framework::Vector2 a = Microsoft::Xna::Framework::Vector2((float)point3.X, (float)point3.Y) * 8.f + value - lightning->Position;
                                        Microsoft::Xna::Framework::Vector2 b = Microsoft::Xna::Framework::Vector2((float)point4.X, (float)point4.Y) * 8.f + value - lightning->Position;
                                        this->edges->Add(System::MakeObject<LightningRenderer::Edge>(lightning, a, b));
                                    }
                                }
                            }
                            
                        }
                        num2++;
                    }
                    num++;
                }
            }
        }
        if (this->edgeVerts == nullptr)
        {
            this->edgeVerts = System::MakeArray<Microsoft::Xna::Framework::Graphics::VertexPositionColor>(1024);
        }
    }
}

bool LightningRenderer::Inside(int32_t tx, int32_t ty)
{
    return this->tiles->idx_get(tx - this->levelTileBounds.X, ty - this->levelTileBounds.Y);
}

void LightningRenderer::OnRenderBloom()
{
    System::SharedPtr<Camera> camera = (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Camera;
    Microsoft::Xna::Framework::Rectangle((int32_t)camera->get_Left(), (int32_t)camera->get_Top(), (int32_t)(camera->get_Right() - camera->get_Left()), (int32_t)(camera->get_Bottom() - camera->get_Top()));
    Microsoft::Xna::Framework::Color color = Microsoft::Xna::Framework::Color::get_White() * (0.25f + this->Fade * 0.75f);
    
    {
        auto edge_enumerator = (this->edges)->GetEnumerator();
        while (edge_enumerator->MoveNext())
        {
            auto&& edge = edge_enumerator->get_Current();
            
            if (edge->Visible)
            {
                Draw::Line(edge->Parent->Position + edge->A, edge->Parent->Position + edge->B, color, 4.f);
            }
        }
    }
    
    {
        auto lightning_enumerator = (this->list)->GetEnumerator();
        while (lightning_enumerator->MoveNext())
        {
            auto&& lightning = lightning_enumerator->get_Current();
            
            if (lightning->Visible)
            {
                Draw::Rect(lightning->get_X(), lightning->get_Y(), (float)lightning->VisualWidth, (float)lightning->VisualHeight, color);
            }
        }
    }
    if (this->Fade > 0.f)
    {
        System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
        Draw::Rect(level->Camera->X, level->Camera->Y, 320.f, 180.f, Microsoft::Xna::Framework::Color::get_White() * this->Fade);
    }
}

void LightningRenderer::OnBeforeRender()
{
    if (this->list->get_Count() > 0)
    {
        Engine::get_Graphics()->get_GraphicsDevice()->SetRenderTarget(VirtualRenderTarget::to_RenderTarget2D(GameplayBuffers::Lightning));
        Engine::get_Graphics()->get_GraphicsDevice()->Clear(Microsoft::Xna::Framework::Color::Lerp(Calc::HexToColor(u"f7b262") * 0.1f, Microsoft::Xna::Framework::Color::get_White(), this->Fade));
        Draw::get_SpriteBatch()->Begin();
        
        {
            auto bolt_enumerator = (this->bolts)->GetEnumerator();
            while (bolt_enumerator->MoveNext())
            {
                auto&& bolt = bolt_enumerator->get_Current();
                
                bolt->Render();
            }
        }
        Draw::get_SpriteBatch()->End();
    }
}

void LightningRenderer::Render()
{
    if (this->list->get_Count() <= 0)
    {
        return;
    }
    System::SharedPtr<Camera> camera = (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Camera;
    Microsoft::Xna::Framework::Rectangle((int32_t)camera->get_Left(), (int32_t)camera->get_Top(), (int32_t)(camera->get_Right() - camera->get_Left()), (int32_t)(camera->get_Bottom() - camera->get_Top()));
    
    {
        auto lightning_enumerator = (this->list)->GetEnumerator();
        while (lightning_enumerator->MoveNext())
        {
            auto&& lightning = lightning_enumerator->get_Current();
            
            if (lightning->Visible)
            {
                Draw::get_SpriteBatch()->Draw(System::ExplicitCast<Microsoft::Xna::Framework::Graphics::Texture2D>(VirtualRenderTarget::to_RenderTarget2D(GameplayBuffers::Lightning)), lightning->Position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(Microsoft::Xna::Framework::Rectangle((int32_t)lightning->get_X(), (int32_t)lightning->get_Y(), lightning->VisualWidth, lightning->VisualHeight)), Microsoft::Xna::Framework::Color::get_White());
            }
        }
    }
    if (this->edges->get_Count() > 0 && this->DrawEdges)
    {
        for (int32_t i = 0; i < this->electricityColorsLerped->get_Length(); i++)
        {
            this->electricityColorsLerped[i] = Microsoft::Xna::Framework::Color::Lerp(this->electricityColors[i], Microsoft::Xna::Framework::Color::get_White(), this->Fade);
        }
        int32_t num = 0;
        uint32_t num2 = this->leapSeed;
        
        {
            auto edge_enumerator = (this->edges)->GetEnumerator();
            while (edge_enumerator->MoveNext())
            {
                auto&& edge = edge_enumerator->get_Current();
                
                if (edge->Visible)
                {
                    LightningRenderer::DrawSimpleLightning(System::Ref(num), System::Ref(this->edgeVerts), this->edgeSeed, edge->Parent->Position, edge->A, edge->B, this->electricityColorsLerped[0], 1.f + this->Fade * 3.f);
                    LightningRenderer::DrawSimpleLightning(System::Ref(num), System::Ref(this->edgeVerts), this->edgeSeed + 1U, edge->Parent->Position, edge->A, edge->B, this->electricityColorsLerped[1], 1.f + this->Fade * 3.f);
                    if (LightningRenderer::PseudoRand(System::Ref(num2)) % 30U == 0U)
                    {
                        LightningRenderer::DrawBezierLightning(System::Ref(num), System::Ref(this->edgeVerts), this->edgeSeed, edge->Parent->Position, edge->A, edge->B, 24.f, 10, this->electricityColorsLerped[1]);
                    }
                }
            }
        }
        if (num > 0)
        {
            GameplayRenderer::End();
            GFX::DrawVertices<Microsoft::Xna::Framework::Graphics::VertexPositionColor>(camera->get_Matrix(), this->edgeVerts, num, nullptr, nullptr);
            GameplayRenderer::Begin();
        }
    }
}

void LightningRenderer::DrawSimpleLightning(int32_t& index, System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor>& verts, uint32_t seed, Microsoft::Xna::Framework::Vector2 pos, Microsoft::Xna::Framework::Vector2 a, Microsoft::Xna::Framework::Vector2 b, Microsoft::Xna::Framework::Color color, float thickness /* = 1.f*/)
{
    seed += (uint32_t)(System::ObjectExt::GetHashCode(a) + System::ObjectExt::GetHashCode(b));
    a += pos;
    b += pos;
    float num = (b - a).Length();
    Microsoft::Xna::Framework::Vector2 vector = (b - a) / num;
    Microsoft::Xna::Framework::Vector2 vector2 = Calc::TurnRight(vector);
    a += vector2;
    b += vector2;
    Microsoft::Xna::Framework::Vector2 vector3 = a;
    int32_t num2 = (LightningRenderer::PseudoRand(System::Ref(seed)) % 2U == 0U) ? -1 : 1;
    float num3 = LightningRenderer::PseudoRandRange(System::Ref(seed), 0.f, 6.2831855f);
    float num4 = 0.f;
    float num5 = (float)index + ((b - a).Length() / 4.f + 1.f) * 6.f;
    while (num5 >= (float)verts->get_Length())
    {
        System::Array<Microsoft::Xna::Framework::Graphics::VertexPositionColor>::Resize(verts, verts->get_Length() * 2);
    }
    int32_t num6 = index;
    while ((float)num6 < num5)
    {
        verts[num6].Color = color;
        num6++;
    }
    do
    {
        float num7 = LightningRenderer::PseudoRandRange(System::Ref(seed), 0.f, 4.f);
        num3 += 0.1f;
        num4 += 4.f + num7;
        Microsoft::Xna::Framework::Vector2 vector4 = a + vector * num4;
        if (num4 < num)
        {
            vector4 += (float)num2 * vector2 * num7 - vector2;
        }
        else
        {
            vector4 = b;
        }
        System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> array = verts;
        int32_t num8 = index;
        index = num8 + 1;
        array[num8].Position = Microsoft::Xna::Framework::Vector3(vector3 - vector2 * thickness, 0.f);
        System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> array2 = verts;
        num8 = index;
        index = num8 + 1;
        array2[num8].Position = Microsoft::Xna::Framework::Vector3(vector4 - vector2 * thickness, 0.f);
        System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> array3 = verts;
        num8 = index;
        index = num8 + 1;
        array3[num8].Position = Microsoft::Xna::Framework::Vector3(vector4 + vector2 * thickness, 0.f);
        System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> array4 = verts;
        num8 = index;
        index = num8 + 1;
        array4[num8].Position = Microsoft::Xna::Framework::Vector3(vector3 - vector2 * thickness, 0.f);
        System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> array5 = verts;
        num8 = index;
        index = num8 + 1;
        array5[num8].Position = Microsoft::Xna::Framework::Vector3(vector4 + vector2 * thickness, 0.f);
        System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> array6 = verts;
        num8 = index;
        index = num8 + 1;
        array6[num8].Position = Microsoft::Xna::Framework::Vector3(vector3, 0.f);
        vector3 = vector4;
        num2 = -num2;
    } while (num4 < num);
}

void LightningRenderer::DrawBezierLightning(int32_t& index, System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor>& verts, uint32_t seed, Microsoft::Xna::Framework::Vector2 pos, Microsoft::Xna::Framework::Vector2 a, Microsoft::Xna::Framework::Vector2 b, float anchor, int32_t steps, Microsoft::Xna::Framework::Color color)
{
    seed += (uint32_t)(System::ObjectExt::GetHashCode(a) + System::ObjectExt::GetHashCode(b));
    a += pos;
    b += pos;
    Microsoft::Xna::Framework::Vector2 vector = Calc::TurnRight(Calc::SafeNormalize((b - a)));
    SimpleCurve simpleCurve(a, b, (b + a) / 2.f + vector * anchor);
    int32_t i = index + (steps + 2) * 6;
    while (i >= verts->get_Length())
    {
        System::Array<Microsoft::Xna::Framework::Graphics::VertexPositionColor>::Resize(verts, verts->get_Length() * 2);
    }
    Microsoft::Xna::Framework::Vector2 vector2 = simpleCurve.GetPoint(0.f);
    for (int32_t j = 0; j <= steps; j++)
    {
        Microsoft::Xna::Framework::Vector2 vector3 = simpleCurve.GetPoint((float)j / (float)steps);
        if (j != steps)
        {
            vector3 += Microsoft::Xna::Framework::Vector2(LightningRenderer::PseudoRandRange(System::Ref(seed), -2.f, 2.f), LightningRenderer::PseudoRandRange(System::Ref(seed), -2.f, 2.f));
        }
        verts[index].Position = Microsoft::Xna::Framework::Vector3(vector2 - vector, 0.f);
        System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> array = verts;
        int32_t num = index;
        index = num + 1;
        array[num].Color = color;
        verts[index].Position = Microsoft::Xna::Framework::Vector3(vector3 - vector, 0.f);
        System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> array2 = verts;
        num = index;
        index = num + 1;
        array2[num].Color = color;
        verts[index].Position = Microsoft::Xna::Framework::Vector3(vector3, 0.f);
        System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> array3 = verts;
        num = index;
        index = num + 1;
        array3[num].Color = color;
        verts[index].Position = Microsoft::Xna::Framework::Vector3(vector2 - vector, 0.f);
        System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> array4 = verts;
        num = index;
        index = num + 1;
        array4[num].Color = color;
        verts[index].Position = Microsoft::Xna::Framework::Vector3(vector3, 0.f);
        System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> array5 = verts;
        num = index;
        index = num + 1;
        array5[num].Color = color;
        verts[index].Position = Microsoft::Xna::Framework::Vector3(vector2, 0.f);
        System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> array6 = verts;
        num = index;
        index = num + 1;
        array6[num].Color = color;
        vector2 = vector3;
    }
}

void LightningRenderer::DrawFatLightning(uint32_t seed, Microsoft::Xna::Framework::Vector2 a, Microsoft::Xna::Framework::Vector2 b, float size, float gap, Microsoft::Xna::Framework::Color color)
{
    seed += (uint32_t)(System::ObjectExt::GetHashCode(a) + System::ObjectExt::GetHashCode(b));
    float num = (b - a).Length();
    Microsoft::Xna::Framework::Vector2 vector = (b - a) / num;
    Microsoft::Xna::Framework::Vector2 value = Calc::TurnRight(vector);
    Microsoft::Xna::Framework::Vector2 vector2 = a;
    int32_t num2 = 1;
    LightningRenderer::PseudoRandRange(System::Ref(seed), 0.f, 6.2831855f);
    float num3 = 0.f;
    do
    {
        num3 += LightningRenderer::PseudoRandRange(System::Ref(seed), 10.f, 14.f);
        Microsoft::Xna::Framework::Vector2 vector3 = a + vector * num3;
        if (num3 < num)
        {
            vector3 += (float)num2 * value * LightningRenderer::PseudoRandRange(System::Ref(seed), 0.f, 6.f);
        }
        else
        {
            vector3 = b;
        }
        Microsoft::Xna::Framework::Vector2 value2 = vector3;
        if (gap > 0.f)
        {
            value2 = vector2 + (vector3 - vector2) * (1.f - gap);
            Draw::Line(vector2, vector3 + vector, color, size * 0.5f);
        }
        Draw::Line(vector2, value2 + vector, color, size);
        vector2 = vector3;
        num2 = -num2;
    } while (num3 < num);
}

uint32_t LightningRenderer::PseudoRand(uint32_t& seed)
{
    seed ^= static_cast<uint32_t>(seed << 13);
    seed ^= static_cast<uint32_t>(seed >> 17);
    return seed;
}

float LightningRenderer::PseudoRandRange(uint32_t& seed, float min, float max)
{
    return min + (LightningRenderer::PseudoRand(System::Ref(seed)) & 1023U) / 1024.f * (max - min);
}

LightningRenderer::~LightningRenderer()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void LightningRenderer::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::LightningRenderer::AmbientSfx", this->AmbientSfx);
    result.Add("Celeste::LightningRenderer::list", this->list);
    result.Add("Celeste::LightningRenderer::edges", this->edges);
    result.Add("Celeste::LightningRenderer::bolts", this->bolts);
    result.Add("Celeste::LightningRenderer::edgeVerts", this->edgeVerts);
    result.Add("Celeste::LightningRenderer::tiles", this->tiles);
    result.Add("Celeste::LightningRenderer::levelTileBounds", this->levelTileBounds);
    result.Add("Celeste::LightningRenderer::electricityColors", this->electricityColors);
    result.Add("Celeste::LightningRenderer::electricityColorsLerped", this->electricityColorsLerped);
}
#endif

} // namespace Celeste
