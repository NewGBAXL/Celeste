#include "LavaRect.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/object_ext.h>
#include <system/math.h>
#include <system/collections/list.h>

#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Camera.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "GFX.h"
#include "GameplayRenderer.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1052419289u, ::Celeste::LavaRect::Bubble, ThisTypeBaseTypesInfo);

LavaRect::Bubble::Bubble() : Speed(0), Alpha(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void LavaRect::Bubble::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::LavaRect::Bubble::Position", this->Position);
}
#endif

RTTI_INFO_IMPL_HASH(2752106892u, ::Celeste::LavaRect::SurfaceBubble, ThisTypeBaseTypesInfo);

LavaRect::SurfaceBubble::SurfaceBubble() : X(0), Frame(0), Animation(0)
{
}


RTTI_INFO_IMPL_HASH(3379789613u, ::Celeste::LavaRect, ThisTypeBaseTypesInfo);

int32_t LavaRect::get_SurfaceStep()
{
    return pr_SurfaceStep;
}

void LavaRect::set_SurfaceStep(int32_t value)
{
    pr_SurfaceStep = value;
}

float LavaRect::get_Width()
{
    return pr_Width;
}

void LavaRect::set_Width(float value)
{
    pr_Width = value;
}

float LavaRect::get_Height()
{
    return pr_Height;
}

void LavaRect::set_Height(float value)
{
    pr_Height = value;
}

LavaRect::LavaRect(float width, float height, int32_t step) : Component(true, true), pr_SurfaceStep(0), pr_Width(0)
    , pr_Height(0), Fade(16.f), Spikey(0), OnlyMode(((Celeste::LavaRect::OnlyModes)0)), SmallWaveAmplitude(1.f)
    , BigWaveAmplitude(4.f), CurveAmplitude(12.f), UpdateMultiplier(1.f)
    , SurfaceColor(Microsoft::Xna::Framework::Color::get_White())
    , EdgeColor(Microsoft::Xna::Framework::Color::get_LightGray())
    , CenterColor(Microsoft::Xna::Framework::Color::get_DarkGray()), dirty(false), vertCount(0), surfaceBubbleIndex(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->timer = Calc::NextFloat(Calc::Random, 100.f);
    
    this->Resize(width, height, step);
}

void LavaRect::Resize(float width, float height, int32_t step)
{
    this->set_Width(width);
    this->set_Height(height);
    this->set_SurfaceStep(step);
    this->dirty = true;
    int32_t num = (int32_t)(width / (float)this->get_SurfaceStep() * 2.f + height / (float)this->get_SurfaceStep() * 2.f + 4.f);
    this->verts = System::MakeArray<Microsoft::Xna::Framework::Graphics::VertexPositionColor>(num * 3 * 6 + 6);
    this->bubbles = System::MakeArray<Celeste::LavaRect::Bubble>((int32_t)(width * height * 0.005f));
    this->surfaceBubbles = System::MakeArray<Celeste::LavaRect::SurfaceBubble>((int32_t)System::Math::Max(4.f, (float)this->bubbles->get_Length() * 0.25f));
    for (int32_t i = 0; i < this->bubbles->get_Length(); i++)
    {
        this->bubbles[i].Position = Microsoft::Xna::Framework::Vector2(1.f + Calc::NextFloat(Calc::Random, this->get_Width() - 2.f), Calc::NextFloat(Calc::Random, this->get_Height()));
        this->bubbles[i].Speed = (float)Calc::Range(Calc::Random, 4, 12);
        this->bubbles[i].Alpha = Calc::Range(Calc::Random, 0.4f, 0.8f);
    }
    for (int32_t j = 0; j < this->surfaceBubbles->get_Length(); j++)
    {
        this->surfaceBubbles[j].X = -1.f;
    }
    this->surfaceBubbleAnimations = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<MTexture>>>>>();
    this->surfaceBubbleAnimations->Add(GFX::Game->GetAtlasSubtextures(u"danger/lava/bubble_a"));
}

void LavaRect::Update()
{
    this->timer += this->UpdateMultiplier * Engine::get_DeltaTime();
    if (this->UpdateMultiplier != 0.f)
    {
        this->dirty = true;
    }
    for (int32_t i = 0; i < this->bubbles->get_Length(); i++)
    {
        System::ArrayPtr<LavaRect::Bubble> array = this->bubbles;
        int32_t num = i;
        array[num].Position.Y = array[num].Position.Y - this->UpdateMultiplier * this->bubbles[i].Speed * Engine::get_DeltaTime();
        if (this->bubbles[i].Position.Y < 2.f - this->Wave((int32_t)(this->bubbles[i].Position.X / (float)this->get_SurfaceStep()), this->get_Width()))
        {
            this->bubbles[i].Position.Y = this->get_Height() - 1.f;
            if (Calc::Chance(Calc::Random, 0.75f))
            {
                this->surfaceBubbles[this->surfaceBubbleIndex].X = this->bubbles[i].Position.X;
                this->surfaceBubbles[this->surfaceBubbleIndex].Frame = 0.f;
                this->surfaceBubbles[this->surfaceBubbleIndex].Animation = (uint8_t)Calc::Random->Next(this->surfaceBubbleAnimations->get_Count());
                this->surfaceBubbleIndex = (this->surfaceBubbleIndex + 1) % this->surfaceBubbles->get_Length();
            }
        }
    }
    for (int32_t j = 0; j < this->surfaceBubbles->get_Length(); j++)
    {
        if (this->surfaceBubbles[j].X >= 0.f)
        {
            System::ArrayPtr<LavaRect::SurfaceBubble> array2 = this->surfaceBubbles;
            int32_t num2 = j;
            array2[num2].Frame = array2[num2].Frame + Engine::get_DeltaTime() * 6.f;
            if (this->surfaceBubbles[j].Frame >= (float)this->surfaceBubbleAnimations->idx_get((int32_t)this->surfaceBubbles[j].Animation)->get_Count())
            {
                this->surfaceBubbles[j].X = -1.f;
            }
        }
    }
    Monocle::Component::Update();
}

float LavaRect::Sin(float value)
{
    return (1.f + (float)System::Math::Sin((double)value)) / 2.f;
}

float LavaRect::Wave(int32_t step, float length)
{
    int32_t num = step * this->get_SurfaceStep();
    float num2 = (this->OnlyMode != Celeste::LavaRect::OnlyModes::None) ? 1.f : (Calc::ClampedMap((float)num, 0.f, length * 0.1f, 0.f, 1.f) * Calc::ClampedMap((float)num, length * 0.9f, length, 1.f, 0.f));
    float num3 = this->Sin((float)num * 0.25f + this->timer * 4.f) * this->SmallWaveAmplitude;
    num3 += this->Sin((float)num * 0.05f + this->timer * 0.5f) * this->BigWaveAmplitude;
    if (step % 2 == 0)
    {
        num3 += this->Spikey;
    }
    if (this->OnlyMode != Celeste::LavaRect::OnlyModes::None)
    {
        num3 += (1.f - Calc::YoYo((float)num / length)) * this->CurveAmplitude;
    }
    return num3 * num2;
}

void LavaRect::Quad(int32_t& vert, Microsoft::Xna::Framework::Vector2 va, Microsoft::Xna::Framework::Vector2 vb, Microsoft::Xna::Framework::Vector2 vc, Microsoft::Xna::Framework::Vector2 vd, Microsoft::Xna::Framework::Color color)
{
    this->Quad(System::Ref(vert), va, color, vb, color, vc, color, vd, color);
}

void LavaRect::Quad(int32_t& vert, Microsoft::Xna::Framework::Vector2 va, Microsoft::Xna::Framework::Color ca, Microsoft::Xna::Framework::Vector2 vb, Microsoft::Xna::Framework::Color cb, Microsoft::Xna::Framework::Vector2 vc, Microsoft::Xna::Framework::Color cc, Microsoft::Xna::Framework::Vector2 vd, Microsoft::Xna::Framework::Color cd)
{
    this->verts[vert].Position.X = va.X;
    this->verts[vert].Position.Y = va.Y;
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> array = this->verts;
    int32_t num = vert;
    vert = num + 1;
    array[num].Color = ca;
    this->verts[vert].Position.X = vb.X;
    this->verts[vert].Position.Y = vb.Y;
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> array2 = this->verts;
    num = vert;
    vert = num + 1;
    array2[num].Color = cb;
    this->verts[vert].Position.X = vc.X;
    this->verts[vert].Position.Y = vc.Y;
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> array3 = this->verts;
    num = vert;
    vert = num + 1;
    array3[num].Color = cc;
    this->verts[vert].Position.X = va.X;
    this->verts[vert].Position.Y = va.Y;
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> array4 = this->verts;
    num = vert;
    vert = num + 1;
    array4[num].Color = ca;
    this->verts[vert].Position.X = vc.X;
    this->verts[vert].Position.Y = vc.Y;
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> array5 = this->verts;
    num = vert;
    vert = num + 1;
    array5[num].Color = cc;
    this->verts[vert].Position.X = vd.X;
    this->verts[vert].Position.Y = vd.Y;
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> array6 = this->verts;
    num = vert;
    vert = num + 1;
    array6[num].Color = cd;
}

void LavaRect::Edge(int32_t& vert, Microsoft::Xna::Framework::Vector2 a, Microsoft::Xna::Framework::Vector2 b, float fade, float insetFade)
{
    float num = (a - b).Length();
    float num2 = (this->OnlyMode == Celeste::LavaRect::OnlyModes::None) ? (insetFade / num) : 0.f;
    float num3 = num / (float)this->get_SurfaceStep();
    Microsoft::Xna::Framework::Vector2 vector = Calc::Perpendicular(Calc::SafeNormalize((b - a)));
    int32_t num4 = 1;
    while ((float)num4 <= num3)
    {
        Microsoft::Xna::Framework::Vector2 value = Microsoft::Xna::Framework::Vector2::Lerp(a, b, (float)(num4 - 1) / num3);
        float num5 = this->Wave(num4 - 1, num);
        Microsoft::Xna::Framework::Vector2 vector2 = value - vector * num5;
        Microsoft::Xna::Framework::Vector2 value2 = Microsoft::Xna::Framework::Vector2::Lerp(a, b, (float)num4 / num3);
        float num6 = this->Wave(num4, num);
        Microsoft::Xna::Framework::Vector2 vector3 = value2 - vector * num6;
        Microsoft::Xna::Framework::Vector2 value3 = Microsoft::Xna::Framework::Vector2::Lerp(a, b, Calc::ClampedMap((float)(num4 - 1) / num3, 0.f, 1.f, num2, 1.f - num2));
        Microsoft::Xna::Framework::Vector2 value4 = Microsoft::Xna::Framework::Vector2::Lerp(a, b, Calc::ClampedMap((float)num4 / num3, 0.f, 1.f, num2, 1.f - num2));
        this->Quad(System::Ref(vert), vector2 + vector, this->EdgeColor, vector3 + vector, this->EdgeColor, value4 + vector * (fade - num6), this->CenterColor, value3 + vector * (fade - num5), this->CenterColor);
        this->Quad(System::Ref(vert), value3 + vector * (fade - num5), value4 + vector * (fade - num6), value4 + vector * fade, value3 + vector * fade, this->CenterColor);
        this->Quad(System::Ref(vert), vector2, vector3, vector3 + vector * 1.f, vector2 + vector * 1.f, this->SurfaceColor);
        num4++;
    }
}

void LavaRect::Render()
{
    GameplayRenderer::End();
    if (this->dirty)
    {
        Microsoft::Xna::Framework::Vector2 zero = Microsoft::Xna::Framework::Vector2::get_Zero();
        Microsoft::Xna::Framework::Vector2 vector = zero;
        Microsoft::Xna::Framework::Vector2 vector2(zero.X + this->get_Width(), zero.Y);
        Microsoft::Xna::Framework::Vector2 vector3(zero.X, zero.Y + this->get_Height());
        Microsoft::Xna::Framework::Vector2 vector4 = zero + Microsoft::Xna::Framework::Vector2(this->get_Width(), this->get_Height());
        Microsoft::Xna::Framework::Vector2 vector5(System::Math::Min(this->Fade, this->get_Width() / 2.f), System::Math::Min(this->Fade, this->get_Height() / 2.f));
        this->vertCount = 0;
        if (this->OnlyMode == Celeste::LavaRect::OnlyModes::None)
        {
            this->Edge(System::Ref(this->vertCount), vector, vector2, vector5.Y, vector5.X);
            this->Edge(System::Ref(this->vertCount), vector2, vector4, vector5.X, vector5.Y);
            this->Edge(System::Ref(this->vertCount), vector4, vector3, vector5.Y, vector5.X);
            this->Edge(System::Ref(this->vertCount), vector3, vector, vector5.X, vector5.Y);
            this->Quad(System::Ref(this->vertCount), vector + vector5, vector2 + Microsoft::Xna::Framework::Vector2(-vector5.X, vector5.Y), vector4 - vector5, vector3 + Microsoft::Xna::Framework::Vector2(vector5.X, -vector5.Y), this->CenterColor);
        }
        else if (this->OnlyMode == Celeste::LavaRect::OnlyModes::OnlyTop)
        {
            this->Edge(System::Ref(this->vertCount), vector, vector2, vector5.Y, 0.f);
            this->Quad(System::Ref(this->vertCount), vector + Microsoft::Xna::Framework::Vector2(0.f, vector5.Y), vector2 + Microsoft::Xna::Framework::Vector2(0.f, vector5.Y), vector4, vector3, this->CenterColor);
        }
        else if (this->OnlyMode == Celeste::LavaRect::OnlyModes::OnlyBottom)
        {
            this->Edge(System::Ref(this->vertCount), vector4, vector3, vector5.Y, 0.f);
            this->Quad(System::Ref(this->vertCount), vector, vector2, vector4 + Microsoft::Xna::Framework::Vector2(0.f, -vector5.Y), vector3 + Microsoft::Xna::Framework::Vector2(0.f, -vector5.Y), this->CenterColor);
        }
        this->dirty = false;
    }
    System::SharedPtr<Camera> camera = (System::AsCast<Celeste::Level>(Monocle::Component::get_Scene()))->Camera;
    GFX::DrawVertices<Microsoft::Xna::Framework::Graphics::VertexPositionColor>(Microsoft::Xna::Framework::Matrix::CreateTranslation(Microsoft::Xna::Framework::Vector3(Monocle::Component::get_Entity()->Position + this->Position, 0.f)) * camera->get_Matrix(), this->verts, this->vertCount, nullptr, nullptr);
    GameplayRenderer::Begin();
    Microsoft::Xna::Framework::Vector2 value = Monocle::Component::get_Entity()->Position + this->Position;
    System::SharedPtr<MTexture> mtexture = GFX::Game->idx_get(u"particles/bubble");
    for (int32_t i = 0; i < this->bubbles->get_Length(); i++)
    {
        mtexture->DrawCentered(value + this->bubbles[i].Position, this->SurfaceColor * this->bubbles[i].Alpha);
    }
    for (int32_t j = 0; j < this->surfaceBubbles->get_Length(); j++)
    {
        if (this->surfaceBubbles[j].X >= 0.f)
        {
            System::SharedPtr<MTexture> mtexture2 = this->surfaceBubbleAnimations->idx_get((int32_t)this->surfaceBubbles[j].Animation)->idx_get((int32_t)this->surfaceBubbles[j].Frame);
            int32_t num = (int32_t)(this->surfaceBubbles[j].X / (float)this->get_SurfaceStep());
            float y = 1.f - this->Wave(num, this->get_Width());
            mtexture2->DrawJustified(value + Microsoft::Xna::Framework::Vector2((float)(num * this->get_SurfaceStep()), y), Microsoft::Xna::Framework::Vector2(0.5f, 1.f), this->SurfaceColor);
        }
    }
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void LavaRect::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Component::GetSharedMembers(result);
    
    result.Add("Celeste::LavaRect::Position", this->Position);
    result.Add("Celeste::LavaRect::OnlyMode", this->OnlyMode);
    result.Add("Celeste::LavaRect::SurfaceColor", this->SurfaceColor);
    result.Add("Celeste::LavaRect::EdgeColor", this->EdgeColor);
    result.Add("Celeste::LavaRect::CenterColor", this->CenterColor);
    result.Add("Celeste::LavaRect::verts", this->verts);
    result.Add("Celeste::LavaRect::bubbles", this->bubbles);
    result.Add("Celeste::LavaRect::surfaceBubbles", this->surfaceBubbles);
    result.Add("Celeste::LavaRect::surfaceBubbleAnimations", this->surfaceBubbleAnimations);
}
#endif

} // namespace Celeste
