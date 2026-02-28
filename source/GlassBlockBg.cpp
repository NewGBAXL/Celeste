#include "GlassBlockBg.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/object_ext.h>
#include <system/nullable.h>
#include <system/math.h>
#include <system/collections/list.h>

#include "Tags.h"
#include "Monocle/VirtualRenderTarget.h"
#include "Monocle/VirtualContent.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Camera.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "GlassBlock.h"
#include "GFX.h"
#include "DisplacementRenderHook.h"
#include "BeforeRenderHook.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(37873201u, ::Celeste::GlassBlockBg::Star, ThisTypeBaseTypesInfo);

GlassBlockBg::Star::Star()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void GlassBlockBg::Star::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::GlassBlockBg::Star::Position", this->Position);
    result.Add("Celeste::GlassBlockBg::Star::Texture", this->Texture);
    result.Add("Celeste::GlassBlockBg::Star::Color", this->Color);
    result.Add("Celeste::GlassBlockBg::Star::Scroll", this->Scroll);
}
#endif

RTTI_INFO_IMPL_HASH(2736563819u, ::Celeste::GlassBlockBg::Ray, ThisTypeBaseTypesInfo);

GlassBlockBg::Ray::Ray() : Width(0), Length(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void GlassBlockBg::Ray::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::GlassBlockBg::Ray::Position", this->Position);
    result.Add("Celeste::GlassBlockBg::Ray::Color", this->Color);
}
#endif


RTTI_INFO_IMPL_HASH(2169092479u, ::Celeste::GlassBlockBg, ThisTypeBaseTypesInfo);

System::ArrayPtr<Microsoft::Xna::Framework::Color> GlassBlockBg::starColors;
const int32_t GlassBlockBg::StarCount = 100;
const int32_t GlassBlockBg::RayCount = 50;

GlassBlockBg::__StaticConstructor__ GlassBlockBg::s_constructor__;

GlassBlockBg::GlassBlockBg() : hasBlocks(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->stars = System::MakeArray<Celeste::GlassBlockBg::Star>(100);
    this->rays = System::MakeArray<Celeste::GlassBlockBg::Ray>(50);
    this->verts = System::MakeArray<Microsoft::Xna::Framework::Graphics::VertexPositionColor>(2700);
    this->rayNormal = Calc::SafeNormalize(Microsoft::Xna::Framework::Vector2(-5.f, -8.f));
    this->bgColor = Calc::HexToColor(u"0d2e89");
    
    Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::Global));
    Monocle::Entity::Add(System::MakeObject<BeforeRenderHook>(static_cast<System::Action<>>(System::Delegate<void()>(&GlassBlockBg::BeforeRender, this))));
    Monocle::Entity::Add(System::MakeObject<DisplacementRenderHook>(static_cast<System::Action<>>(System::Delegate<void()>(&GlassBlockBg::OnDisplacementRender, this))));
    Monocle::Entity::set_Depth(-9990);
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<MTexture>>> atlasSubtextures = GFX::Game->GetAtlasSubtextures(u"particles/stars/");
    for (int32_t i = 0; i < this->stars->get_Length(); i++)
    {
        this->stars[i].Position.X = (float)Calc::Random->Next(320);
        this->stars[i].Position.Y = (float)Calc::Random->Next(180);
        this->stars[i].Texture = Calc::Choose(Calc::Random, atlasSubtextures);
        this->stars[i].Color = Calc::Choose(Calc::Random, GlassBlockBg::starColors);
        this->stars[i].Scroll = Microsoft::Xna::Framework::Vector2::get_One() * Calc::NextFloat(Calc::Random, 0.05f);
    }
    for (int32_t j = 0; j < this->rays->get_Length(); j++)
    {
        this->rays[j].Position.X = (float)Calc::Random->Next(320);
        this->rays[j].Position.Y = (float)Calc::Random->Next(180);
        this->rays[j].Width = Calc::Range(Calc::Random, 4.f, 16.f);
        this->rays[j].Length = (float)Calc::Choose(Calc::Random, 48, 96, 128);
        this->rays[j].Color = Microsoft::Xna::Framework::Color::get_White() * Calc::Range(Calc::Random, 0.2f, 0.4f);
    }
}

void GlassBlockBg::BeforeRender()
{
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> entities = Monocle::Entity::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<GlassBlock> >();
    if (this->hasBlocks = (entities->get_Count() > 0))
    {
        System::SharedPtr<Camera> camera = (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Camera;
        int32_t num = 320;
        int32_t num2 = 180;
        if (this->starsTarget == nullptr)
        {
            this->starsTarget = VirtualContent::CreateRenderTarget(u"glass-block-surfaces", 320, 180, false, true, 0);
        }
        Engine::get_Graphics()->get_GraphicsDevice()->SetRenderTarget(VirtualRenderTarget::to_RenderTarget2D(this->starsTarget));
        Engine::get_Graphics()->get_GraphicsDevice()->Clear(Microsoft::Xna::Framework::Color::get_Transparent());
        Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend, Microsoft::Xna::Framework::Graphics::SamplerState::PointClamp, Microsoft::Xna::Framework::Graphics::DepthStencilState::None, Microsoft::Xna::Framework::Graphics::RasterizerState::CullNone, nullptr, Microsoft::Xna::Framework::Matrix::get_Identity());
        Microsoft::Xna::Framework::Vector2 vector(8.f, 8.f);
        for (int32_t i = 0; i < this->stars->get_Length(); i++)
        {
            System::SharedPtr<MTexture> texture = this->stars[i].Texture;
            Microsoft::Xna::Framework::Color color = this->stars[i].Color;
            Microsoft::Xna::Framework::Vector2 scroll = this->stars[i].Scroll;
            Microsoft::Xna::Framework::Vector2 vector2 = [&]{ Microsoft::Xna::Framework::Vector2 tmp_0; tmp_0.X = this->Mod(this->stars[i].Position.X - camera->get_X() * (1.f - scroll.X), (float)num); tmp_0.Y = this->Mod(this->stars[i].Position.Y - camera->get_Y() * (1.f - scroll.Y), (float)num2); return tmp_0; }();
            texture->Draw(vector2, vector, color);
            if (vector2.X < vector.X)
            {
                texture->Draw(vector2 + Microsoft::Xna::Framework::Vector2((float)num, 0.f), vector, color);
            }
            else if (vector2.X > (float)num - vector.X)
            {
                texture->Draw(vector2 - Microsoft::Xna::Framework::Vector2((float)num, 0.f), vector, color);
            }
            if (vector2.Y < vector.Y)
            {
                texture->Draw(vector2 + Microsoft::Xna::Framework::Vector2(0.f, (float)num2), vector, color);
            }
            else if (vector2.Y > (float)num2 - vector.Y)
            {
                texture->Draw(vector2 - Microsoft::Xna::Framework::Vector2(0.f, (float)num2), vector, color);
            }
        }
        Draw::get_SpriteBatch()->End();
        int32_t vertexCount = 0;
        for (int32_t j = 0; j < this->rays->get_Length(); j++)
        {
            Microsoft::Xna::Framework::Vector2 vector3 = [&]{ Microsoft::Xna::Framework::Vector2 tmp_1; tmp_1.X = this->Mod(this->rays[j].Position.X - camera->get_X() * 0.9f, (float)num); tmp_1.Y = this->Mod(this->rays[j].Position.Y - camera->get_Y() * 0.9f, (float)num2); return tmp_1; }();
            this->DrawRay(vector3, System::Ref(vertexCount), System::Ref(this->rays[j]));
            if (vector3.X < 64.f)
            {
                this->DrawRay(vector3 + Microsoft::Xna::Framework::Vector2((float)num, 0.f), System::Ref(vertexCount), System::Ref(this->rays[j]));
            }
            else if (vector3.X > (float)(num - 64))
            {
                this->DrawRay(vector3 - Microsoft::Xna::Framework::Vector2((float)num, 0.f), System::Ref(vertexCount), System::Ref(this->rays[j]));
            }
            if (vector3.Y < 64.f)
            {
                this->DrawRay(vector3 + Microsoft::Xna::Framework::Vector2(0.f, (float)num2), System::Ref(vertexCount), System::Ref(this->rays[j]));
            }
            else if (vector3.Y > (float)(num2 - 64))
            {
                this->DrawRay(vector3 - Microsoft::Xna::Framework::Vector2(0.f, (float)num2), System::Ref(vertexCount), System::Ref(this->rays[j]));
            }
        }
        if (this->beamsTarget == nullptr)
        {
            this->beamsTarget = VirtualContent::CreateRenderTarget(u"glass-block-beams", 320, 180, false, true, 0);
        }
        Engine::get_Graphics()->get_GraphicsDevice()->SetRenderTarget(VirtualRenderTarget::to_RenderTarget2D(this->beamsTarget));
        Engine::get_Graphics()->get_GraphicsDevice()->Clear(Microsoft::Xna::Framework::Color::get_Transparent());
        GFX::DrawVertices<Microsoft::Xna::Framework::Graphics::VertexPositionColor>(Microsoft::Xna::Framework::Matrix::get_Identity(), this->verts, vertexCount, nullptr, nullptr);
    }
}

void GlassBlockBg::OnDisplacementRender()
{
    auto entity_enumerator = (Monocle::Entity::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<GlassBlock> >())->GetEnumerator();
    while (entity_enumerator->MoveNext())
    {
        auto&& entity = entity_enumerator->get_Current();
        
        Draw::Rect(entity->get_X(), entity->get_Y(), entity->get_Width(), entity->get_Height(), Microsoft::Xna::Framework::Color(0.5f, 0.5f, 0.2f, 1.f));
    }
}

void GlassBlockBg::DrawRay(Microsoft::Xna::Framework::Vector2 position, int32_t& vertex, GlassBlockBg::Ray& ray)
{
    Microsoft::Xna::Framework::Vector2 value(-this->rayNormal.Y, this->rayNormal.X);
    Microsoft::Xna::Framework::Vector2 value2 = this->rayNormal * ray.Width * 0.5f;
    Microsoft::Xna::Framework::Vector2 value3 = value * ray.Length * 0.25f * 0.5f;
    Microsoft::Xna::Framework::Vector2 value4 = value * ray.Length * 0.5f * 0.5f;
    Microsoft::Xna::Framework::Vector2 v = position + value2 - value3 - value4;
    Microsoft::Xna::Framework::Vector2 v2 = position - value2 - value3 - value4;
    Microsoft::Xna::Framework::Vector2 vector = position + value2 - value3;
    Microsoft::Xna::Framework::Vector2 vector2 = position - value2 - value3;
    Microsoft::Xna::Framework::Vector2 vector3 = position + value2 + value3;
    Microsoft::Xna::Framework::Vector2 vector4 = position - value2 + value3;
    Microsoft::Xna::Framework::Vector2 v3 = position + value2 + value3 + value4;
    Microsoft::Xna::Framework::Vector2 v4 = position - value2 + value3 + value4;
    Microsoft::Xna::Framework::Color transparent = Microsoft::Xna::Framework::Color::get_Transparent();
    Microsoft::Xna::Framework::Color color = ray.Color;
    this->Quad(System::Ref(vertex), v, vector, vector2, v2, transparent, color, color, transparent);
    this->Quad(System::Ref(vertex), vector, vector3, vector4, vector2, color, color, color, color);
    this->Quad(System::Ref(vertex), vector3, v3, v4, vector4, color, transparent, transparent, color);
}

void GlassBlockBg::Quad(int32_t& vertex, Microsoft::Xna::Framework::Vector2 v0, Microsoft::Xna::Framework::Vector2 v1, Microsoft::Xna::Framework::Vector2 v2, Microsoft::Xna::Framework::Vector2 v3, Microsoft::Xna::Framework::Color c0, Microsoft::Xna::Framework::Color c1, Microsoft::Xna::Framework::Color c2, Microsoft::Xna::Framework::Color c3)
{
    this->verts[vertex].Position.X = v0.X;
    this->verts[vertex].Position.Y = v0.Y;
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> array = this->verts;
    int32_t num = vertex;
    vertex = num + 1;
    array[num].Color = c0;
    this->verts[vertex].Position.X = v1.X;
    this->verts[vertex].Position.Y = v1.Y;
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> array2 = this->verts;
    num = vertex;
    vertex = num + 1;
    array2[num].Color = c1;
    this->verts[vertex].Position.X = v2.X;
    this->verts[vertex].Position.Y = v2.Y;
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> array3 = this->verts;
    num = vertex;
    vertex = num + 1;
    array3[num].Color = c2;
    this->verts[vertex].Position.X = v0.X;
    this->verts[vertex].Position.Y = v0.Y;
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> array4 = this->verts;
    num = vertex;
    vertex = num + 1;
    array4[num].Color = c0;
    this->verts[vertex].Position.X = v2.X;
    this->verts[vertex].Position.Y = v2.Y;
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> array5 = this->verts;
    num = vertex;
    vertex = num + 1;
    array5[num].Color = c2;
    this->verts[vertex].Position.X = v3.X;
    this->verts[vertex].Position.Y = v3.Y;
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> array6 = this->verts;
    num = vertex;
    vertex = num + 1;
    array6[num].Color = c3;
}

void GlassBlockBg::Render()
{
    if (!this->hasBlocks)
    {
        return;
    }
    Microsoft::Xna::Framework::Vector2 position = (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Camera->Position;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> entities = Monocle::Entity::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<GlassBlock> >();
    
    {
        auto entity_enumerator = (entities)->GetEnumerator();
        while (entity_enumerator->MoveNext())
        {
            auto&& entity = entity_enumerator->get_Current();
            
            Draw::Rect(entity->get_X(), entity->get_Y(), entity->get_Width(), entity->get_Height(), this->bgColor);
        }
    }
    if (this->starsTarget != nullptr && !this->starsTarget->get_IsDisposed())
    {
        auto entity2_enumerator = (entities)->GetEnumerator();
        while (entity2_enumerator->MoveNext())
        {
            auto&& entity2 = entity2_enumerator->get_Current();
            
            Microsoft::Xna::Framework::Rectangle value((int32_t)(entity2->get_X() - position.X), (int32_t)(entity2->get_Y() - position.Y), (int32_t)entity2->get_Width(), (int32_t)entity2->get_Height());
            Draw::get_SpriteBatch()->Draw(System::ExplicitCast<Microsoft::Xna::Framework::Graphics::Texture2D>(VirtualRenderTarget::to_RenderTarget2D(this->starsTarget)), entity2->Position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(value), Microsoft::Xna::Framework::Color::get_White());
        }
    }
    if (this->beamsTarget != nullptr && !this->beamsTarget->get_IsDisposed())
    {
        auto entity3_enumerator = (entities)->GetEnumerator();
        while (entity3_enumerator->MoveNext())
        {
            auto&& entity3 = entity3_enumerator->get_Current();
            
            Microsoft::Xna::Framework::Rectangle value2((int32_t)(entity3->get_X() - position.X), (int32_t)(entity3->get_Y() - position.Y), (int32_t)entity3->get_Width(), (int32_t)entity3->get_Height());
            Draw::get_SpriteBatch()->Draw(System::ExplicitCast<Microsoft::Xna::Framework::Graphics::Texture2D>(VirtualRenderTarget::to_RenderTarget2D(this->beamsTarget)), entity3->Position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(value2), Microsoft::Xna::Framework::Color::get_White());
        }
    }
}

void GlassBlockBg::Removed(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Removed(scene);
    this->Dispose();
}

void GlassBlockBg::SceneEnd(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::SceneEnd(scene);
    this->Dispose();
}

void GlassBlockBg::Dispose()
{
    if (this->starsTarget != nullptr && !this->starsTarget->get_IsDisposed())
    {
        this->starsTarget->Dispose();
    }
    if (this->beamsTarget != nullptr && !this->beamsTarget->get_IsDisposed())
    {
        this->beamsTarget->Dispose();
    }
    this->starsTarget.reset();
    this->beamsTarget.reset();
}

float GlassBlockBg::Mod(float x, float m)
{
    return System::Math::Modulus((System::Math::Modulus(x,m) + m),m);
}

GlassBlockBg::__StaticConstructor__::__StaticConstructor__()
{
    starColors = System::MakeArray<Microsoft::Xna::Framework::Color>({Calc::HexToColor(u"7f9fba"), Calc::HexToColor(u"9bd1cd"), Calc::HexToColor(u"bacae3")});
}

GlassBlockBg::~GlassBlockBg()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void GlassBlockBg::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::GlassBlockBg::stars", this->stars);
    result.Add("Celeste::GlassBlockBg::rays", this->rays);
    result.Add("Celeste::GlassBlockBg::verts", this->verts);
    result.Add("Celeste::GlassBlockBg::rayNormal", this->rayNormal);
    result.Add("Celeste::GlassBlockBg::bgColor", this->bgColor);
    result.Add("Celeste::GlassBlockBg::beamsTarget", this->beamsTarget);
    result.Add("Celeste::GlassBlockBg::starsTarget", this->starsTarget);
}
#endif

} // namespace Celeste
