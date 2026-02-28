#include "ZipMover.h"

#include <system/scope_guard.h>
#include <system/multi_array.h>
#include <system/collections/ienumerator_ng.h>

#include "SoundSource.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "Platform.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "LightOcclude.h"
#include "Level.h"
#include "Input.h"
#include "GFX.h"
#include "EntityData.h"
#include "BloomPoint.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(603405169u, ::Celeste::ZipMover::ZipMoverPathRenderer, ThisTypeBaseTypesInfo);

ZipMover::ZipMoverPathRenderer::ZipMoverPathRenderer(System::SharedPtr<Celeste::ZipMover> zipMover) : sparkDirFromA(0)
    , sparkDirFromB(0), sparkDirToA(0), sparkDirToB(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Depth(5000);
    this->ZipMover = zipMover;
    this->from = this->ZipMover->start + Microsoft::Xna::Framework::Vector2(this->ZipMover->get_Width() / 2.f, this->ZipMover->get_Height() / 2.f);
    this->to = this->ZipMover->target + Microsoft::Xna::Framework::Vector2(this->ZipMover->get_Width() / 2.f, this->ZipMover->get_Height() / 2.f);
    this->sparkAdd = Calc::Perpendicular(Calc::SafeNormalize((this->from - this->to), 5.f));
    float num = Calc::Angle((this->from - this->to));
    this->sparkDirFromA = num + 0.3926991f;
    this->sparkDirFromB = num - 0.3926991f;
    this->sparkDirToA = num + 3.1415927f - 0.3926991f;
    this->sparkDirToB = num + 3.1415927f + 0.3926991f;
    if (zipMover->theme == Celeste::ZipMover::Themes::Moon)
    {
        this->cog = GFX::Game->idx_get(u"objects/zipmover/moon/cog");
        return;
    }
    this->cog = GFX::Game->idx_get(u"objects/zipmover/cog");
}

void ZipMover::ZipMoverPathRenderer::CreateSparks()
{
    Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->ParticlesBG->Emit(Celeste::ZipMover::P_Sparks, this->from + this->sparkAdd + Calc::Range(Calc::Random, -Microsoft::Xna::Framework::Vector2::get_One(), Microsoft::Xna::Framework::Vector2::get_One()), this->sparkDirFromA);
    Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->ParticlesBG->Emit(Celeste::ZipMover::P_Sparks, this->from - this->sparkAdd + Calc::Range(Calc::Random, -Microsoft::Xna::Framework::Vector2::get_One(), Microsoft::Xna::Framework::Vector2::get_One()), this->sparkDirFromB);
    Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->ParticlesBG->Emit(Celeste::ZipMover::P_Sparks, this->to + this->sparkAdd + Calc::Range(Calc::Random, -Microsoft::Xna::Framework::Vector2::get_One(), Microsoft::Xna::Framework::Vector2::get_One()), this->sparkDirToA);
    Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->ParticlesBG->Emit(Celeste::ZipMover::P_Sparks, this->to - this->sparkAdd + Calc::Range(Calc::Random, -Microsoft::Xna::Framework::Vector2::get_One(), Microsoft::Xna::Framework::Vector2::get_One()), this->sparkDirToB);
}

void ZipMover::ZipMoverPathRenderer::Render()
{
    this->DrawCogs(Microsoft::Xna::Framework::Vector2::get_UnitY(), System::Nullable<Microsoft::Xna::Framework::Color>(Microsoft::Xna::Framework::Color::get_Black()));
    this->DrawCogs(Microsoft::Xna::Framework::Vector2::get_Zero(), nullptr);
    if (this->ZipMover->drawBlackBorder)
    {
        Draw::Rect(Microsoft::Xna::Framework::Rectangle((int32_t)(this->ZipMover->get_X() + this->ZipMover->get_Shake().X - 1.f), (int32_t)(this->ZipMover->get_Y() + this->ZipMover->get_Shake().Y - 1.f), (int32_t)this->ZipMover->get_Width() + 2, (int32_t)this->ZipMover->get_Height() + 2), Microsoft::Xna::Framework::Color::get_Black());
    }
}

void ZipMover::ZipMoverPathRenderer::DrawCogs(Microsoft::Xna::Framework::Vector2 offset, System::Nullable<Microsoft::Xna::Framework::Color> colorOverride /* = nullptr*/)
{
    Microsoft::Xna::Framework::Vector2 vector = Calc::SafeNormalize((this->to - this->from));
    Microsoft::Xna::Framework::Vector2 value = Calc::Perpendicular(vector) * 3.f;
    Microsoft::Xna::Framework::Vector2 value2 = -Calc::Perpendicular(vector) * 4.f;
    float rotation = this->ZipMover->percent * 3.1415927f * 2.f;
    Draw::Line(this->from + value + offset, this->to + value + offset, (colorOverride != nullptr) ? colorOverride.get_Value() : Celeste::ZipMover::ropeColor);
    Draw::Line(this->from + value2 + offset, this->to + value2 + offset, (colorOverride != nullptr) ? colorOverride.get_Value() : Celeste::ZipMover::ropeColor);
    for (float num = 4.f - System::Math::Modulus(this->ZipMover->percent * 3.1415927f * 8.f,4.f); num < (this->to - this->from).Length(); num += 4.f)
    {
        Microsoft::Xna::Framework::Vector2 value3 = this->from + value + Calc::Perpendicular(vector) + vector * num;
        Microsoft::Xna::Framework::Vector2 value4 = this->to + value2 - vector * num;
        Draw::Line(value3 + offset, value3 + vector * 2.f + offset, (colorOverride != nullptr) ? colorOverride.get_Value() : Celeste::ZipMover::ropeLightColor);
        Draw::Line(value4 + offset, value4 - vector * 2.f + offset, (colorOverride != nullptr) ? colorOverride.get_Value() : Celeste::ZipMover::ropeLightColor);
    }
    this->cog->DrawCentered(this->from + offset, (colorOverride != nullptr) ? colorOverride.get_Value() : Microsoft::Xna::Framework::Color::get_White(), 1.f, rotation);
    this->cog->DrawCentered(this->to + offset, (colorOverride != nullptr) ? colorOverride.get_Value() : Microsoft::Xna::Framework::Color::get_White(), 1.f, rotation);
}

ZipMover::ZipMoverPathRenderer::~ZipMoverPathRenderer()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void ZipMover::ZipMoverPathRenderer::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::ZipMover::ZipMoverPathRenderer::ZipMover", this->ZipMover);
    result.Add("Celeste::ZipMover::ZipMoverPathRenderer::cog", this->cog);
    result.Add("Celeste::ZipMover::ZipMoverPathRenderer::from", this->from);
    result.Add("Celeste::ZipMover::ZipMoverPathRenderer::to", this->to);
    result.Add("Celeste::ZipMover::ZipMoverPathRenderer::sparkAdd", this->sparkAdd);
}
#endif


RTTI_INFO_IMPL_HASH(3756500425u, ::Celeste::ZipMover, ThisTypeBaseTypesInfo);

System::SharedPtr<Monocle::ParticleType> ZipMover::P_Scrape;
System::SharedPtr<Monocle::ParticleType> ZipMover::P_Sparks;
Microsoft::Xna::Framework::Color ZipMover::ropeColor;
Microsoft::Xna::Framework::Color ZipMover::ropeLightColor;

ZipMover::__StaticConstructor__ ZipMover::s_constructor__;

ZipMover::ZipMover(Microsoft::Xna::Framework::Vector2 position, int32_t width, int32_t height, Microsoft::Xna::Framework::Vector2 target, ZipMover::Themes theme)
    : Solid(position, (float)width, (float)height, false), theme(((Celeste::ZipMover::Themes)0))
    , temp(System::MakeObject<MTexture>()), drawBlackBorder(false), percent(0), sfx(System::MakeObject<SoundSource>())
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->edges = System::MakeArray<std::vector<System::SharedPtr<MTexture>>>(3);
    RESIZE_MARRAY(i1, this->edges->data(), 3)
    RESIZE_MARRAY_END()
    
    
    Celeste::Solid::set_Depth(-9999);
    this->start = this->Position;
    this->target = target;
    this->theme = theme;
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Sequence(), true));
    Monocle::Entity::Add(System::MakeObject<LightOcclude>(1.f));
    System::String path;
    System::String id;
    System::String key;
    if (theme == Celeste::ZipMover::Themes::Moon)
    {
        path = u"objects/zipmover/moon/light";
        id = u"objects/zipmover/moon/block";
        key = u"objects/zipmover/moon/innercog";
        this->drawBlackBorder = false;
    }
    else
    {
        path = u"objects/zipmover/light";
        id = u"objects/zipmover/block";
        key = u"objects/zipmover/innercog";
        this->drawBlackBorder = true;
    }
    this->innerCogs = GFX::Game->GetAtlasSubtextures(key);
    Monocle::Entity::Add(this->streetlight = System::MakeObject<Sprite>(GFX::Game, path));
    this->streetlight->Add(u"frames", u"", 1.f);
    this->streetlight->Play(u"frames", false, false);
    this->streetlight->Active = false;
    this->streetlight->SetAnimationFrame(1);
    this->streetlight->Position = Microsoft::Xna::Framework::Vector2(Celeste::Solid::get_Width() / 2.f - this->streetlight->get_Width() / 2.f, 0.f);
    Monocle::Entity::Add(this->bloom = System::MakeObject<BloomPoint>(1.f, 6.f));
    this->bloom->Position = Microsoft::Xna::Framework::Vector2(Celeste::Solid::get_Width() / 2.f, 4.f);
    for (int32_t i = 0; i < 3; i++)
    {
        for (int32_t j = 0; j < 3; j++)
        {
            this->edges[i][j] = GFX::Game->idx_get(id)->GetSubtexture(i * 8, j * 8, 8, 8, nullptr);
        }
    }
    this->SurfaceSoundIndex = 7;
    this->sfx->Position = Microsoft::Xna::Framework::Vector2(Celeste::Solid::get_Width(), Celeste::Solid::get_Height()) / 2.f;
    Monocle::Entity::Add(this->sfx);
}

ZipMover::ZipMover(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : ZipMover(data->Position + offset, data->Width, data->Height, data->Nodes[0] + offset, data->Enum<ZipMover::Themes>(u"theme", Celeste::ZipMover::Themes::Normal))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
}

void ZipMover::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    scene->Add(this->pathRenderer = System::MakeObject<ZipMover::ZipMoverPathRenderer>(System::MakeSharedPtr(this)));
}

void ZipMover::Removed(System::SharedPtr<Monocle::Scene> scene)
{
    scene->Remove(this->pathRenderer);
    this->pathRenderer.reset();
    Monocle::Entity::Removed(scene);
}

void ZipMover::Update()
{
    Celeste::Solid::Update();
    this->bloom->set_Y((float)(this->streetlight->get_CurrentAnimationFrame() * 3));
}

void ZipMover::Render()
{
    Microsoft::Xna::Framework::Vector2 position = this->Position;
    this->Position += Celeste::Solid::get_Shake();
    Draw::Rect(Celeste::Solid::get_X() + 1.f, Celeste::Solid::get_Y() + 1.f, Celeste::Solid::get_Width() - 2.f, Celeste::Solid::get_Height() - 2.f, Microsoft::Xna::Framework::Color::get_Black());
    int32_t num = 1;
    float num2 = 0.f;
    int32_t count = this->innerCogs->get_Count();
    int32_t num3 = 4;
    while ((float)num3 <= Celeste::Solid::get_Height() - 4.f)
    {
        int32_t num4 = num;
        int32_t num5 = 4;
        while ((float)num5 <= Celeste::Solid::get_Width() - 4.f)
        {
            int32_t index = (int32_t)(this->mod((num2 + (float)num * this->percent * 3.1415927f * 4.f) / 1.5707964f, 1.f) * (float)count);
            System::SharedPtr<MTexture> mtexture = this->innerCogs->idx_get(index);
            Microsoft::Xna::Framework::Rectangle rectangle(0, 0, mtexture->get_Width(), mtexture->get_Height());
            Microsoft::Xna::Framework::Vector2 zero = Microsoft::Xna::Framework::Vector2::get_Zero();
            if (num5 <= 4)
            {
                zero.X = 2.f;
                rectangle.X = 2;
                rectangle.Width -= 2;
            }
            else if ((float)num5 >= Celeste::Solid::get_Width() - 4.f)
            {
                zero.X = -2.f;
                rectangle.Width -= 2;
            }
            if (num3 <= 4)
            {
                zero.Y = 2.f;
                rectangle.Y = 2;
                rectangle.Height -= 2;
            }
            else if ((float)num3 >= Celeste::Solid::get_Height() - 4.f)
            {
                zero.Y = -2.f;
                rectangle.Height -= 2;
            }
            mtexture = mtexture->GetSubtexture(rectangle.X, rectangle.Y, rectangle.Width, rectangle.Height, this->temp);
            mtexture->DrawCentered(this->Position + Microsoft::Xna::Framework::Vector2((float)num5, (float)num3) + zero, Microsoft::Xna::Framework::Color::get_White() * ((num < 0) ? 0.5f : 1.f));
            num = -num;
            num2 += 1.0471976f;
            num5 += 8;
        }
        if (num4 == num)
        {
            num = -num;
        }
        num3 += 8;
    }
    int32_t num6 = 0;
    while ((float)num6 < Celeste::Solid::get_Width() / 8.f)
    {
        int32_t num7 = 0;
        while ((float)num7 < Celeste::Solid::get_Height() / 8.f)
        {
            int32_t num8 = (num6 == 0) ? 0 : (((float)num6 == Celeste::Solid::get_Width() / 8.f - 1.f) ? 2 : 1);
            int32_t num9 = (num7 == 0) ? 0 : (((float)num7 == Celeste::Solid::get_Height() / 8.f - 1.f) ? 2 : 1);
            if (num8 != 1 || num9 != 1)
            {
                this->edges[num8][num9]->Draw(Microsoft::Xna::Framework::Vector2(Celeste::Solid::get_X() + (float)(num6 * 8), Celeste::Solid::get_Y() + (float)(num7 * 8)));
            }
            num7++;
        }
        num6++;
    }
    Monocle::Entity::Render();
    this->Position = position;
}

void ZipMover::ScrapeParticlesCheck(Microsoft::Xna::Framework::Vector2 to)
{
    if (Celeste::Solid::get_Scene()->OnInterval(0.03f))
    {
        bool flag = to.Y != Celeste::Solid::get_ExactPosition().Y;
        bool flag2 = to.X != Celeste::Solid::get_ExactPosition().X;
        if (flag && !flag2)
        {
            int32_t num = System::Math::Sign(to.Y - Celeste::Solid::get_ExactPosition().Y);
            Microsoft::Xna::Framework::Vector2 value;
            if (num == 1)
            {
                value = Celeste::Solid::get_BottomLeft();
            }
            else
            {
                value = Celeste::Solid::get_TopLeft();
            }
            int32_t num2 = 4;
            if (num == 1)
            {
                num2 = System::Math::Min((int32_t)Celeste::Solid::get_Height() - 12, 20);
            }
            int32_t num3 = (int32_t)Celeste::Solid::get_Height();
            if (num == -1)
            {
                num3 = System::Math::Max(16, (int32_t)Celeste::Solid::get_Height() - 16);
            }
            if (Celeste::Solid::get_Scene()->CollideCheck<System::SharedPtr<Solid> >(value + Microsoft::Xna::Framework::Vector2(-2.f, (float)(num * -2))))
            {
                for (int32_t i = num2; i < num3; i += 8)
                {
                    Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->ParticlesFG->Emit(ZipMover::P_Scrape, Celeste::Solid::get_TopLeft() + Microsoft::Xna::Framework::Vector2(0.f, (float)i + (float)num * 2.f), (num == 1) ? -0.7853982f : 0.7853982f);
                }
            }
            if (Celeste::Solid::get_Scene()->CollideCheck<System::SharedPtr<Solid> >(value + Microsoft::Xna::Framework::Vector2(Celeste::Solid::get_Width() + 2.f, (float)(num * -2))))
            {
                for (int32_t j = num2; j < num3; j += 8)
                {
                    Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->ParticlesFG->Emit(ZipMover::P_Scrape, Celeste::Solid::get_TopRight() + Microsoft::Xna::Framework::Vector2(-1.f, (float)j + (float)num * 2.f), (num == 1) ? -2.3561945f : 2.3561945f);
                }
                return;
            }
        }
        else if (flag2 && !flag)
        {
            int32_t num4 = System::Math::Sign(to.X - Celeste::Solid::get_ExactPosition().X);
            Microsoft::Xna::Framework::Vector2 value2;
            if (num4 == 1)
            {
                value2 = Celeste::Solid::get_TopRight();
            }
            else
            {
                value2 = Celeste::Solid::get_TopLeft();
            }
            int32_t num5 = 4;
            if (num4 == 1)
            {
                num5 = System::Math::Min((int32_t)Celeste::Solid::get_Width() - 12, 20);
            }
            int32_t num6 = (int32_t)Celeste::Solid::get_Width();
            if (num4 == -1)
            {
                num6 = System::Math::Max(16, (int32_t)Celeste::Solid::get_Width() - 16);
            }
            if (Celeste::Solid::get_Scene()->CollideCheck<System::SharedPtr<Solid> >(value2 + Microsoft::Xna::Framework::Vector2((float)(num4 * -2), -2.f)))
            {
                for (int32_t k = num5; k < num6; k += 8)
                {
                    Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->ParticlesFG->Emit(ZipMover::P_Scrape, Celeste::Solid::get_TopLeft() + Microsoft::Xna::Framework::Vector2((float)k + (float)num4 * 2.f, -1.f), (num4 == 1) ? 2.3561945f : 0.7853982f);
                }
            }
            if (Celeste::Solid::get_Scene()->CollideCheck<System::SharedPtr<Solid> >(value2 + Microsoft::Xna::Framework::Vector2((float)(num4 * -2), Celeste::Solid::get_Height() + 2.f)))
            {
                for (int32_t l = num5; l < num6; l += 8)
                {
                    Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->ParticlesFG->Emit(ZipMover::P_Scrape, Celeste::Solid::get_BottomLeft() + Microsoft::Xna::Framework::Vector2((float)l + (float)num4 * 2.f, 0.f), (num4 == 1) ? -2.3561945f : -0.7853982f);
                }
            }
        }
    }
}

System::SharedPtr<System::Collections::IEnumerator> ZipMover::Sequence()
{
    Microsoft::Xna::Framework::Vector2 start = this->Position;
    for (; ; )
    {
        if (Celeste::Solid::HasPlayerRider())
        {
            this->sfx->Play((this->theme == Celeste::ZipMover::Themes::Normal) ? System::String(u"event:/game/01_forsaken_city/zip_mover") : System::String(u"event:/new_content/game/10_farewell/zip_mover"), nullptr, 0.f);
            Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Short);
            Celeste::Platform::StartShaking(0.1f);
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return 0.1f;
            
            this->streetlight->SetAnimationFrame(3);
            this->StopPlayerRunIntoAnimation = false;
            float at = 0.f;
            while (at < 1.f)
            {
                // CSPORTCPP: Unsupported statement type YieldReturnStatement
                //yield return null;
                
                at = Calc::Approach(at, 1.f, 2.f * Engine::get_DeltaTime());
                this->percent = Ease::SineIn(at);
                Microsoft::Xna::Framework::Vector2 vector = Microsoft::Xna::Framework::Vector2::Lerp(start, this->target, this->percent);
                this->ScrapeParticlesCheck(vector);
                if (Celeste::Solid::get_Scene()->OnInterval(0.1f))
                {
                    this->pathRenderer->CreateSparks();
                }
                Celeste::Platform::MoveTo(vector);
            }
            Celeste::Platform::StartShaking(0.2f);
            Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Medium);
            Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Shake(0.3f);
            this->StopPlayerRunIntoAnimation = true;
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return 0.5f;
            
            this->StopPlayerRunIntoAnimation = false;
            this->streetlight->SetAnimationFrame(2);
            at = 0.f;
            while (at < 1.f)
            {
                // CSPORTCPP: Unsupported statement type YieldReturnStatement
                //yield return null;
                
                at = Calc::Approach(at, 1.f, 0.5f * Engine::get_DeltaTime());
                this->percent = 1.f - Ease::SineIn(at);
                Microsoft::Xna::Framework::Vector2 position = Microsoft::Xna::Framework::Vector2::Lerp(this->target, start, Ease::SineIn(at));
                Celeste::Platform::MoveTo(position);
            }
            this->StopPlayerRunIntoAnimation = true;
            Celeste::Platform::StartShaking(0.2f);
            this->streetlight->SetAnimationFrame(1);
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return 0.5f;
            
        }
        else
        {
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

float ZipMover::mod(float x, float m)
{
    return System::Math::Modulus((System::Math::Modulus(x,m) + m),m);
}

ZipMover::__StaticConstructor__::__StaticConstructor__()
{
    ropeColor = Calc::HexToColor(u"663931");
    ropeLightColor = Calc::HexToColor(u"9b6157");
}

ZipMover::~ZipMover()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void ZipMover::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Solid::GetSharedMembers(result);
    
    result.Add("Celeste::ZipMover::theme", this->theme);
    result.Add("Celeste::ZipMover::edges", this->edges);
    result.Add("Celeste::ZipMover::streetlight", this->streetlight);
    result.Add("Celeste::ZipMover::bloom", this->bloom);
    result.Add("Celeste::ZipMover::pathRenderer", this->pathRenderer);
    result.Add("Celeste::ZipMover::innerCogs", this->innerCogs);
    result.Add("Celeste::ZipMover::temp", this->temp);
    result.Add("Celeste::ZipMover::start", this->start);
    result.Add("Celeste::ZipMover::target", this->target);
    result.Add("Celeste::ZipMover::sfx", this->sfx);
}
#endif

} // namespace Celeste
