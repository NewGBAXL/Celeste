#include "BlackholeBG.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/object_ext.h>
#include <system/multi_array.h>
#include <system/math.h>
#include <system/enum_helpers.h>
#include <system/collections/list.h>

#include "Monocle/VirtualTexture.h"
#include "Monocle/VirtualRenderTarget.h"
#include "Monocle/VirtualContent.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "GFX.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2413984609u, ::Celeste::BlackholeBG::StreamParticle, ThisTypeBaseTypesInfo);

BlackholeBG::StreamParticle::StreamParticle() : Color(0), Percent(0), Speed(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void BlackholeBG::StreamParticle::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::BlackholeBG::StreamParticle::Texture", this->Texture);
    result.Add("Celeste::BlackholeBG::StreamParticle::Normal", this->Normal);
}
#endif

RTTI_INFO_IMPL_HASH(451798209u, ::Celeste::BlackholeBG::Particle, ThisTypeBaseTypesInfo);

BlackholeBG::Particle::Particle() : Color(0), Percent(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void BlackholeBG::Particle::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::BlackholeBG::Particle::Normal", this->Normal);
}
#endif

RTTI_INFO_IMPL_HASH(267486183u, ::Celeste::BlackholeBG::SpiralDebris, ThisTypeBaseTypesInfo);

BlackholeBG::SpiralDebris::SpiralDebris() : Color(0), Percent(0), Offset(0)
{
}


RTTI_INFO_IMPL_HASH(2003442811u, ::Celeste::BlackholeBG, ThisTypeBaseTypesInfo);

const System::String BlackholeBG::STRENGTH_FLAG = u"blackhole_strength";
const int32_t BlackholeBG::BG_STEPS = 20;
const int32_t BlackholeBG::STREAM_MIN_COUNT = 30;
const int32_t BlackholeBG::STREAM_MAX_COUNT = 50;
const int32_t BlackholeBG::PARTICLE_MIN_COUNT = 150;
const int32_t BlackholeBG::PARTICLE_MAX_COUNT = 220;
const int32_t BlackholeBG::SPIRAL_MIN_COUNT = 0;
const int32_t BlackholeBG::SPIRAL_MAX_COUNT = 10;
const int32_t BlackholeBG::SPIRAL_SEGMENTS = 12;
const int32_t BlackholeBG::colorSteps = 20;

int32_t BlackholeBG::get_StreamCount()
{
    return (int32_t)Microsoft::Xna::Framework::MathHelper::Lerp(30.f, 50.f, (this->StrengthMultiplier - 1.f) / 3.f);
}

int32_t BlackholeBG::get_ParticleCount()
{
    return (int32_t)Microsoft::Xna::Framework::MathHelper::Lerp(150.f, 220.f, (this->StrengthMultiplier - 1.f) / 3.f);
}

int32_t BlackholeBG::get_SpiralCount()
{
    return (int32_t)Microsoft::Xna::Framework::MathHelper::Lerp(0.f, 10.f, (this->StrengthMultiplier - 1.f) / 3.f);
}

BlackholeBG::BlackholeBG() : Alpha(1.f), Scale(1.f), Direction(1.f), StrengthMultiplier(1.f)
    , strength(((Celeste::BlackholeBG::Strengths)0)), spinTime(0), checkedFlag(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->colorsMild = System::MakeArray<Microsoft::Xna::Framework::Color>({Calc::HexToColor(u"6e3199") * 0.8f, Calc::HexToColor(u"851f91") * 0.8f, Calc::HexToColor(u"3026b0") * 0.8f});
    this->colorsWild = System::MakeArray<Microsoft::Xna::Framework::Color>({Calc::HexToColor(u"ca4ca7"), Calc::HexToColor(u"b14cca"), Calc::HexToColor(u"ca4ca7")});
    this->bgColorInner = Calc::HexToColor(u"000000");
    this->bgColorOuterMild = Calc::HexToColor(u"512a8b");
    this->bgColorOuterWild = Calc::HexToColor(u"bd2192");
    this->streams = System::MakeArray<Celeste::BlackholeBG::StreamParticle>(50);
    this->streamVerts = System::MakeArray<Microsoft::Xna::Framework::Graphics::VertexPositionColorTexture>(300);
    this->particles = System::MakeArray<Celeste::BlackholeBG::Particle>(220);
    this->spirals = System::MakeArray<Celeste::BlackholeBG::SpiralDebris>(10);
    this->spiralVerts = System::MakeArray<Microsoft::Xna::Framework::Graphics::VertexPositionColorTexture>(720);
    
    this->bgTexture = GFX::Game->idx_get(u"objects/temple/portal/portal");
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<MTexture>>> atlasSubtextures = GFX::Game->GetAtlasSubtextures(u"bgs/10/blackhole/particle");
    int32_t num = 0;
    for (int32_t i = 0; i < 50; i++)
    {
        System::SharedPtr<MTexture> mtexture = this->streams[i].Texture = Calc::Choose(Calc::Random, atlasSubtextures);
        this->streams[i].Percent = Calc::NextFloat(Calc::Random);
        this->streams[i].Speed = Calc::Range(Calc::Random, 0.2f, 0.4f);
        this->streams[i].Normal = Calc::AngleToVector(Calc::NextFloat(Calc::Random) * 6.2831855f, 1.f);
        this->streams[i].Color = Calc::Random->Next(this->colorsMild->get_Length());
        this->streamVerts[num].TextureCoordinate = Microsoft::Xna::Framework::Vector2(mtexture->get_LeftUV(), mtexture->get_TopUV());
        this->streamVerts[num + 1].TextureCoordinate = Microsoft::Xna::Framework::Vector2(mtexture->get_RightUV(), mtexture->get_TopUV());
        this->streamVerts[num + 2].TextureCoordinate = Microsoft::Xna::Framework::Vector2(mtexture->get_RightUV(), mtexture->get_BottomUV());
        this->streamVerts[num + 3].TextureCoordinate = Microsoft::Xna::Framework::Vector2(mtexture->get_LeftUV(), mtexture->get_TopUV());
        this->streamVerts[num + 4].TextureCoordinate = Microsoft::Xna::Framework::Vector2(mtexture->get_RightUV(), mtexture->get_BottomUV());
        this->streamVerts[num + 5].TextureCoordinate = Microsoft::Xna::Framework::Vector2(mtexture->get_LeftUV(), mtexture->get_BottomUV());
        num += 6;
    }
    int32_t num2 = 0;
    for (int32_t j = 0; j < 10; j++)
    {
        System::SharedPtr<MTexture> mtexture2 = this->streams[j].Texture = Calc::Choose(Calc::Random, atlasSubtextures);
        this->spirals[j].Percent = Calc::NextFloat(Calc::Random);
        this->spirals[j].Offset = Calc::NextFloat(Calc::Random, 6.2831855f);
        this->spirals[j].Color = Calc::Random->Next(this->colorsMild->get_Length());
        for (int32_t k = 0; k < 12; k++)
        {
            float x = Microsoft::Xna::Framework::MathHelper::Lerp(mtexture2->get_LeftUV(), mtexture2->get_RightUV(), (float)k / 12.f);
            float x2 = Microsoft::Xna::Framework::MathHelper::Lerp(mtexture2->get_LeftUV(), mtexture2->get_RightUV(), (float)(k + 1) / 12.f);
            this->spiralVerts[num2].TextureCoordinate = Microsoft::Xna::Framework::Vector2(x, mtexture2->get_TopUV());
            this->spiralVerts[num2 + 1].TextureCoordinate = Microsoft::Xna::Framework::Vector2(x2, mtexture2->get_TopUV());
            this->spiralVerts[num2 + 2].TextureCoordinate = Microsoft::Xna::Framework::Vector2(x2, mtexture2->get_BottomUV());
            this->spiralVerts[num2 + 3].TextureCoordinate = Microsoft::Xna::Framework::Vector2(x, mtexture2->get_TopUV());
            this->spiralVerts[num2 + 4].TextureCoordinate = Microsoft::Xna::Framework::Vector2(x2, mtexture2->get_BottomUV());
            this->spiralVerts[num2 + 5].TextureCoordinate = Microsoft::Xna::Framework::Vector2(x, mtexture2->get_BottomUV());
            num2 += 6;
        }
    }
    for (int32_t l = 0; l < 220; l++)
    {
        this->particles[l].Percent = Calc::NextFloat(Calc::Random);
        this->particles[l].Normal = Calc::AngleToVector(Calc::NextFloat(Calc::Random) * 6.2831855f, 1.f);
        this->particles[l].Color = Calc::Random->Next(this->colorsMild->get_Length());
    }
    this->center = Microsoft::Xna::Framework::Vector2(320.f, 180.f) / 2.f;
    this->offset = Microsoft::Xna::Framework::Vector2::get_Zero();
    this->colorsLerp = System::MakeArray<Microsoft::Xna::Framework::Color>(this->colorsMild->get_Length());
    this->colorsLerpBlack = System::MakeArray<std::vector<Microsoft::Xna::Framework::Color>>(this->colorsMild->get_Length());
    RESIZE_MARRAY(i1, this->colorsLerpBlack->data(), 20)
    RESIZE_MARRAY_END()
    
    this->colorsLerpTransparent = System::MakeArray<std::vector<Microsoft::Xna::Framework::Color>>(this->colorsMild->get_Length());
    RESIZE_MARRAY(i1, this->colorsLerpTransparent->data(), 20)
    RESIZE_MARRAY_END()
    
}

void BlackholeBG::SnapStrength(System::SharedPtr<Level> level, BlackholeBG::Strengths strength)
{
    this->strength = strength;
    this->StrengthMultiplier = 1.f + (float)strength;
    level->Session->SetCounter(u"blackhole_strength", (int32_t)strength);
}

void BlackholeBG::NextStrength(System::SharedPtr<Level> level, BlackholeBG::Strengths strength)
{
    this->strength = strength;
    level->Session->SetCounter(u"blackhole_strength", (int32_t)strength);
}

void BlackholeBG::Update(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::Backdrop::Update(scene);
    if (!this->checkedFlag)
    {
        int32_t counter = (System::AsCast<Celeste::Level>(scene))->Session->GetCounter(u"blackhole_strength");
        if (counter >= 0)
        {
            this->SnapStrength(System::AsCast<Celeste::Level>(scene), (BlackholeBG::Strengths)counter);
        }
        this->checkedFlag = true;
    }
    if (this->Visible)
    {
        this->StrengthMultiplier = Calc::Approach(this->StrengthMultiplier, 1.f + (float)this->strength, Engine::get_DeltaTime() * 0.1f);
        if (scene->OnInterval(0.05f))
        {
            for (int32_t i = 0; i < this->colorsMild->get_Length(); i++)
            {
                this->colorsLerp[i] = Microsoft::Xna::Framework::Color::Lerp(this->colorsMild[i], this->colorsWild[i], (this->StrengthMultiplier - 1.f) / 3.f);
                for (int32_t j = 0; j < 20; j++)
                {
                    this->colorsLerpBlack[i][j] = Microsoft::Xna::Framework::Color::Lerp(this->colorsLerp[i], Microsoft::Xna::Framework::Color::get_Black(), (float)j / 19.f) * this->FadeAlphaMultiplier;
                    this->colorsLerpTransparent[i][j] = Microsoft::Xna::Framework::Color::Lerp(this->colorsLerp[i], Microsoft::Xna::Framework::Color::get_Transparent(), (float)j / 19.f) * this->FadeAlphaMultiplier;
                }
            }
        }
        float num = 1.f + (this->StrengthMultiplier - 1.f) * 0.7f;
        int32_t streamCount = this->get_StreamCount();
        int32_t num2 = 0;
        for (int32_t k = 0; k < streamCount; k++)
        {
            System::ArrayPtr<BlackholeBG::StreamParticle> array = this->streams;
            int32_t num3 = k;
            array[num3].Percent = array[num3].Percent + this->streams[k].Speed * Engine::get_DeltaTime() * num * this->Direction;
            if (this->streams[k].Percent >= 1.f && this->Direction > 0.f)
            {
                this->streams[k].Normal = Calc::AngleToVector(Calc::NextFloat(Calc::Random) * 6.2831855f, 1.f);
                System::ArrayPtr<BlackholeBG::StreamParticle> array2 = this->streams;
                int32_t num4 = k;
                array2[num4].Percent = array2[num4].Percent - 1.f;
            }
            else if (this->streams[k].Percent < 0.f && this->Direction < 0.f)
            {
                this->streams[k].Normal = Calc::AngleToVector(Calc::NextFloat(Calc::Random) * 6.2831855f, 1.f);
                System::ArrayPtr<BlackholeBG::StreamParticle> array3 = this->streams;
                int32_t num5 = k;
                array3[num5].Percent = array3[num5].Percent + 1.f;
            }
            float percent = this->streams[k].Percent;
            float num6 = Ease::CubeIn(Calc::ClampedMap(percent, 0.f, 0.8f, 0.f, 1.f));
            float num7 = Ease::CubeIn(Calc::ClampedMap(percent, 0.2f, 1.f, 0.f, 1.f));
            Microsoft::Xna::Framework::Vector2 normal = this->streams[k].Normal;
            Microsoft::Xna::Framework::Vector2 value = Calc::Perpendicular(normal);
            Microsoft::Xna::Framework::Vector2 value2 = normal * 16.f + normal * (1.f - num6) * 200.f;
            float scaleFactor = (1.f - num6) * 8.f;
            Microsoft::Xna::Framework::Color color = this->colorsLerpBlack[this->streams[k].Color][(int32_t)(num6 * 0.6f * 19.f)];
            Microsoft::Xna::Framework::Vector2 value3 = normal * 16.f + normal * (1.f - num7) * 280.f;
            float scaleFactor2 = (1.f - num7) * 8.f;
            Microsoft::Xna::Framework::Color color2 = this->colorsLerpBlack[this->streams[k].Color][(int32_t)(num7 * 0.6f * 19.f)];
            Microsoft::Xna::Framework::Vector2 vector = value2 - value * scaleFactor;
            Microsoft::Xna::Framework::Vector2 vector2 = value2 + value * scaleFactor;
            Microsoft::Xna::Framework::Vector2 vector3 = value3 + value * scaleFactor2;
            Microsoft::Xna::Framework::Vector2 vector4 = value3 - value * scaleFactor2;
            this->AssignVertColors(this->streamVerts, num2, System::Ref(color), System::Ref(color), System::Ref(color2), System::Ref(color2));
            this->AssignVertPosition(this->streamVerts, num2, System::Ref(vector), System::Ref(vector2), System::Ref(vector3), System::Ref(vector4));
            num2 += 6;
        }
        float num8 = this->StrengthMultiplier * 0.25f;
        int32_t particleCount = this->get_ParticleCount();
        for (int32_t l = 0; l < particleCount; l++)
        {
            System::ArrayPtr<BlackholeBG::Particle> array4 = this->particles;
            int32_t num9 = l;
            array4[num9].Percent = array4[num9].Percent + Engine::get_DeltaTime() * num8 * this->Direction;
            if (this->particles[l].Percent >= 1.f && this->Direction > 0.f)
            {
                this->particles[l].Normal = Calc::AngleToVector(Calc::NextFloat(Calc::Random) * 6.2831855f, 1.f);
                System::ArrayPtr<BlackholeBG::Particle> array5 = this->particles;
                int32_t num10 = l;
                array5[num10].Percent = array5[num10].Percent - 1.f;
            }
            else if (this->particles[l].Percent < 0.f && this->Direction < 0.f)
            {
                this->particles[l].Normal = Calc::AngleToVector(Calc::NextFloat(Calc::Random) * 6.2831855f, 1.f);
                System::ArrayPtr<BlackholeBG::Particle> array6 = this->particles;
                int32_t num11 = l;
                array6[num11].Percent = array6[num11].Percent + 1.f;
            }
        }
        float num12 = 0.2f + (this->StrengthMultiplier - 1.f) * 0.1f;
        int32_t spiralCount = this->get_SpiralCount();
        Microsoft::Xna::Framework::Color value4 = Microsoft::Xna::Framework::Color::Lerp(Microsoft::Xna::Framework::Color::Lerp(this->bgColorOuterMild, this->bgColorOuterWild, (this->StrengthMultiplier - 1.f) / 3.f), Microsoft::Xna::Framework::Color::get_White(), 0.1f) * 0.8f;
        int32_t num13 = 0;
        for (int32_t m = 0; m < spiralCount; m++)
        {
            System::ArrayPtr<BlackholeBG::SpiralDebris> array7 = this->spirals;
            int32_t num14 = m;
            array7[num14].Percent = array7[num14].Percent + this->streams[m].Speed * Engine::get_DeltaTime() * num12 * this->Direction;
            if (this->spirals[m].Percent >= 1.f && this->Direction > 0.f)
            {
                this->spirals[m].Offset = Calc::NextFloat(Calc::Random, 6.2831855f);
                System::ArrayPtr<BlackholeBG::SpiralDebris> array8 = this->spirals;
                int32_t num15 = m;
                array8[num15].Percent = array8[num15].Percent - 1.f;
            }
            else if (this->spirals[m].Percent < 0.f && this->Direction < 0.f)
            {
                this->spirals[m].Offset = Calc::NextFloat(Calc::Random, 6.2831855f);
                System::ArrayPtr<BlackholeBG::SpiralDebris> array9 = this->spirals;
                int32_t num16 = m;
                array9[num16].Percent = array9[num16].Percent + 1.f;
            }
            float percent2 = this->spirals[m].Percent;
            float num17 = this->spirals[m].Offset;
            float value5 = Calc::ClampedMap(percent2, 0.f, 0.8f, 0.f, 1.f);
            float value6 = Calc::ClampedMap(percent2, 0.f, 1.f, 0.f, 1.f);
            for (int32_t n = 0; n < 12; n++)
            {
                float num18 = 1.f - Microsoft::Xna::Framework::MathHelper::Lerp(value5, value6, (float)n / 12.f);
                float num19 = 1.f - Microsoft::Xna::Framework::MathHelper::Lerp(value5, value6, (float)(n + 1) / 12.f);
                Microsoft::Xna::Framework::Vector2 value7 = Calc::AngleToVector(num18 * (20.f + (float)n * 0.2f) + num17, 1.f);
                Microsoft::Xna::Framework::Vector2 value8 = value7 * num18 * 200.f;
                float scaleFactor3 = num18 * (4.f + this->StrengthMultiplier * 4.f);
                Microsoft::Xna::Framework::Vector2 value9 = Calc::AngleToVector(num19 * (20.f + (float)(n + 1) * 0.2f) + num17, 1.f);
                Microsoft::Xna::Framework::Vector2 value10 = value9 * num19 * 200.f;
                float scaleFactor4 = num19 * (4.f + this->StrengthMultiplier * 4.f);
                Microsoft::Xna::Framework::Color color3 = Microsoft::Xna::Framework::Color::Lerp(value4, Microsoft::Xna::Framework::Color::get_Black(), (1.f - num18) * 0.5f);
                Microsoft::Xna::Framework::Color color4 = Microsoft::Xna::Framework::Color::Lerp(value4, Microsoft::Xna::Framework::Color::get_Black(), (1.f - num19) * 0.5f);
                Microsoft::Xna::Framework::Vector2 vector5 = value8 + value7 * scaleFactor3;
                Microsoft::Xna::Framework::Vector2 vector6 = value10 + value9 * scaleFactor4;
                Microsoft::Xna::Framework::Vector2 vector7 = value10 - value9 * scaleFactor4;
                Microsoft::Xna::Framework::Vector2 vector8 = value8 - value7 * scaleFactor3;
                this->AssignVertColors(this->spiralVerts, num13, System::Ref(color3), System::Ref(color4), System::Ref(color4), System::Ref(color3));
                this->AssignVertPosition(this->spiralVerts, num13, System::Ref(vector5), System::Ref(vector6), System::Ref(vector7), System::Ref(vector8));
                num13 += 6;
            }
        }
        Microsoft::Xna::Framework::Vector2 wind = (System::AsCast<Celeste::Level>(scene))->Wind;
        Microsoft::Xna::Framework::Vector2 value11 = Microsoft::Xna::Framework::Vector2(320.f, 180.f) / 2.f + wind * 0.15f + this->CenterOffset;
        this->center += (value11 - this->center) * (1.f - (float)System::Math::Pow(0.009999999776482582, (double)Engine::get_DeltaTime()));
        Microsoft::Xna::Framework::Vector2 value12 = -wind * 0.25f + this->OffsetOffset;
        this->offset += (value12 - this->offset) * (1.f - (float)System::Math::Pow(0.009999999776482582, (double)Engine::get_DeltaTime()));
        if (scene->OnInterval(0.025f))
        {
            this->shake = Calc::AngleToVector(Calc::NextFloat(Calc::Random, 6.2831855f), 2.f * (this->StrengthMultiplier - 1.f));
        }
        this->spinTime += (2.f + this->StrengthMultiplier) * Engine::get_DeltaTime();
    }
}

void BlackholeBG::AssignVertColors(System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColorTexture> verts, int32_t v, Microsoft::Xna::Framework::Color& a, Microsoft::Xna::Framework::Color& b, Microsoft::Xna::Framework::Color& c, Microsoft::Xna::Framework::Color& d)
{
    verts[v].Color = a;
    verts[v + 1].Color = b;
    verts[v + 2].Color = c;
    verts[v + 3].Color = a;
    verts[v + 4].Color = c;
    verts[v + 5].Color = d;
}

void BlackholeBG::AssignVertPosition(System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColorTexture> verts, int32_t v, Microsoft::Xna::Framework::Vector2& a, Microsoft::Xna::Framework::Vector2& b, Microsoft::Xna::Framework::Vector2& c, Microsoft::Xna::Framework::Vector2& d)
{
    verts[v].Position = Microsoft::Xna::Framework::Vector3(a, 0.f);
    verts[v + 1].Position = Microsoft::Xna::Framework::Vector3(b, 0.f);
    verts[v + 2].Position = Microsoft::Xna::Framework::Vector3(c, 0.f);
    verts[v + 3].Position = Microsoft::Xna::Framework::Vector3(a, 0.f);
    verts[v + 4].Position = Microsoft::Xna::Framework::Vector3(c, 0.f);
    verts[v + 5].Position = Microsoft::Xna::Framework::Vector3(d, 0.f);
}

void BlackholeBG::BeforeRender(System::SharedPtr<Monocle::Scene> scene)
{
    if (this->buffer == nullptr || this->buffer->get_IsDisposed())
    {
        this->buffer = VirtualContent::CreateRenderTarget(u"Black Hole", 320, 180, false, true, 0);
    }
    Engine::get_Graphics()->get_GraphicsDevice()->SetRenderTarget(VirtualRenderTarget::to_RenderTarget2D(this->buffer));
    Engine::get_Graphics()->get_GraphicsDevice()->Clear(this->bgColorInner);
    Draw::get_SpriteBatch()->Begin();
    Microsoft::Xna::Framework::Color value = Microsoft::Xna::Framework::Color::Lerp(this->bgColorOuterMild, this->bgColorOuterWild, (this->StrengthMultiplier - 1.f) / 3.f);
    for (int32_t i = 0; i < 20; i++)
    {
        float num = (1.f - System::Math::Modulus(this->spinTime,1.f)) * 0.05f + (float)i / 20.f;
        Microsoft::Xna::Framework::Color color = Microsoft::Xna::Framework::Color::Lerp(this->bgColorInner, value, Ease::SineOut(num));
        float scale = Calc::ClampedMap(num, 0.f, 1.f, 0.1f, 4.f);
        float rotation = 6.2831855f * num;
        this->bgTexture->DrawCentered(this->center + this->offset * num + this->shake * (1.f - num), color, scale, rotation);
    }
    Draw::get_SpriteBatch()->End();
    if (this->get_SpiralCount() > 0)
    {
        Engine::get_Instance()->get_GraphicsDevice()->get_Textures()->idx_set(0, GFX::Game->Sources->idx_get(0)->Texture);
        GFX::DrawVertices<Microsoft::Xna::Framework::Graphics::VertexPositionColorTexture>(Microsoft::Xna::Framework::Matrix::CreateTranslation(this->center.X, this->center.Y, 0.f), this->spiralVerts, this->get_SpiralCount() * 12 * 6, GFX::FxTexture, nullptr);
    }
    if (this->get_StreamCount() > 0)
    {
        Engine::get_Instance()->get_GraphicsDevice()->get_Textures()->idx_set(0, GFX::Game->Sources->idx_get(0)->Texture);
        GFX::DrawVertices<Microsoft::Xna::Framework::Graphics::VertexPositionColorTexture>(Microsoft::Xna::Framework::Matrix::CreateTranslation(this->center.X, this->center.Y, 0.f), this->streamVerts, this->get_StreamCount() * 6, GFX::FxTexture, nullptr);
    }
    Draw::get_SpriteBatch()->Begin();
    int32_t particleCount = this->get_ParticleCount();
    for (int32_t j = 0; j < particleCount; j++)
    {
        float num2 = Ease::CubeIn(Calc::Clamp(this->particles[j].Percent, 0.f, 1.f));
        Microsoft::Xna::Framework::Vector2 value2 = this->center + this->particles[j].Normal * Calc::ClampedMap(num2, 1.f, 0.f, 8.f, 220.f);
        Microsoft::Xna::Framework::Color color2 = this->colorsLerpTransparent[this->particles[j].Color][(int32_t)(num2 * 19.f)];
        float num3 = 1.f + (1.f - num2) * 1.5f;
        Draw::Rect(value2 - Microsoft::Xna::Framework::Vector2(num3, num3) / 2.f, num3, num3, color2);
    }
    Draw::get_SpriteBatch()->End();
}

void BlackholeBG::Ended(System::SharedPtr<Monocle::Scene> scene)
{
    if (this->buffer != nullptr)
    {
        this->buffer->Dispose();
        this->buffer.reset();
    }
}

void BlackholeBG::Render(System::SharedPtr<Monocle::Scene> scene)
{
    if (this->buffer != nullptr && !this->buffer->get_IsDisposed())
    {
        Microsoft::Xna::Framework::Vector2 vector = Microsoft::Xna::Framework::Vector2((float)this->buffer->get_Width(), (float)this->buffer->get_Height()) / 2.f;
        Draw::get_SpriteBatch()->Draw(System::ExplicitCast<Microsoft::Xna::Framework::Graphics::Texture2D>(VirtualRenderTarget::to_RenderTarget2D(this->buffer)), vector, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->buffer->get_Bounds()), Microsoft::Xna::Framework::Color::get_White() * this->FadeAlphaMultiplier * this->Alpha, 0.f, vector, this->Scale, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
    }
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void BlackholeBG::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Backdrop::GetSharedMembers(result);
    
    result.Add("Celeste::BlackholeBG::CenterOffset", this->CenterOffset);
    result.Add("Celeste::BlackholeBG::OffsetOffset", this->OffsetOffset);
    result.Add("Celeste::BlackholeBG::colorsMild", this->colorsMild);
    result.Add("Celeste::BlackholeBG::colorsWild", this->colorsWild);
    result.Add("Celeste::BlackholeBG::colorsLerp", this->colorsLerp);
    result.Add("Celeste::BlackholeBG::colorsLerpBlack", this->colorsLerpBlack);
    result.Add("Celeste::BlackholeBG::colorsLerpTransparent", this->colorsLerpTransparent);
    result.Add("Celeste::BlackholeBG::strength", this->strength);
    result.Add("Celeste::BlackholeBG::bgColorInner", this->bgColorInner);
    result.Add("Celeste::BlackholeBG::bgColorOuterMild", this->bgColorOuterMild);
    result.Add("Celeste::BlackholeBG::bgColorOuterWild", this->bgColorOuterWild);
    result.Add("Celeste::BlackholeBG::bgTexture", this->bgTexture);
    result.Add("Celeste::BlackholeBG::streams", this->streams);
    result.Add("Celeste::BlackholeBG::streamVerts", this->streamVerts);
    result.Add("Celeste::BlackholeBG::particles", this->particles);
    result.Add("Celeste::BlackholeBG::spirals", this->spirals);
    result.Add("Celeste::BlackholeBG::spiralVerts", this->spiralVerts);
    result.Add("Celeste::BlackholeBG::buffer", this->buffer);
    result.Add("Celeste::BlackholeBG::center", this->center);
    result.Add("Celeste::BlackholeBG::offset", this->offset);
    result.Add("Celeste::BlackholeBG::shake", this->shake);
}
#endif

} // namespace Celeste
