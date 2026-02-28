#include "DreamBlock.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/object_ext.h>
#include <system/math.h>
#include <system/details/lambda_capture_holder.h>
#include <system/action.h>
#include <functional>

#include "TheoCrystal.h"
#include "Strawberry.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "Player.h"
#include "Platform.h"
#include "Monocle/Tween.h"
#include "Monocle/Shaker.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/MTexture.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Collider.h"
#include "Monocle/Camera.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "LightOcclude.h"
#include "Level.h"
#include "Input.h"
#include "GFX.h"
#include "EntityData.h"
#include "Dust.h"
#include "DisplacementRenderer.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1747519990u, ::Celeste::DreamBlock::DreamParticle, ThisTypeBaseTypesInfo);

DreamBlock::DreamParticle::DreamParticle() : Layer(0), TimeOffset(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void DreamBlock::DreamParticle::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::DreamBlock::DreamParticle::Position", this->Position);
    result.Add("Celeste::DreamBlock::DreamParticle::Color", this->Color);
}
#endif


RTTI_INFO_IMPL_HASH(866573715u, ::Celeste::DreamBlock, ThisTypeBaseTypesInfo);

Microsoft::Xna::Framework::Color DreamBlock::activeBackColor = Microsoft::Xna::Framework::Color::get_Black();
Microsoft::Xna::Framework::Color DreamBlock::disabledBackColor;
Microsoft::Xna::Framework::Color DreamBlock::activeLineColor = Microsoft::Xna::Framework::Color::get_White();
Microsoft::Xna::Framework::Color DreamBlock::disabledLineColor;

DreamBlock::__StaticConstructor__ DreamBlock::s_constructor__;

DreamBlock::DreamBlock(Microsoft::Xna::Framework::Vector2 position, float width, float height, System::Nullable<Microsoft::Xna::Framework::Vector2> node, bool fastMoving, bool oneUse, bool below)
    : Solid(position, width, height, true), playerHasDreamDash(false), whiteFill(0), whiteHeight(1.f), animTimer(0)
    , fastMoving(false), oneUse(false), wobbleEase(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->wobbleFrom = Calc::NextFloat(Calc::Random, 6.2831855f);
    this->wobbleTo = Calc::NextFloat(Calc::Random, 6.2831855f);
    
    Celeste::Solid::set_Depth(-11000);
    this->node = node;
    this->fastMoving = fastMoving;
    this->oneUse = oneUse;
    if (below)
    {
        Celeste::Solid::set_Depth(5000);
    }
    this->SurfaceSoundIndex = 11;
    this->particleTextures = System::MakeArray<System::SharedPtr<Monocle::MTexture>>({GFX::Game->idx_get(u"objects/dreamblock/particles")->GetSubtexture(14, 0, 7, 7, nullptr), GFX::Game->idx_get(u"objects/dreamblock/particles")->GetSubtexture(7, 0, 7, 7, nullptr), GFX::Game->idx_get(u"objects/dreamblock/particles")->GetSubtexture(0, 0, 7, 7, nullptr), GFX::Game->idx_get(u"objects/dreamblock/particles")->GetSubtexture(7, 0, 7, 7, nullptr)});
}

DreamBlock::DreamBlock(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : DreamBlock(data->Position + offset, (float)data->Width, (float)data->Height, data->FirstNodeNullable(System::Nullable<Microsoft::Xna::Framework::Vector2>(offset)), data->Bool(u"fastMoving", false), data->Bool(u"oneUse", false), data->Bool(u"below", false))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
}

void DreamBlock::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    this->playerHasDreamDash = Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Session->Inventory->DreamDash;
    if (this->playerHasDreamDash && this->node != nullptr)
    {
        System::Details::LambdaCaptureHolder<Microsoft::Xna::Framework::Vector2> _lch_start = this->Position;
        Microsoft::Xna::Framework::Vector2 &start = _lch_start.GetCapture();
        System::Details::LambdaCaptureHolder<Microsoft::Xna::Framework::Vector2> _lch_end = this->node.get_Value();
        Microsoft::Xna::Framework::Vector2 &end = _lch_end.GetCapture();
        float num = Microsoft::Xna::Framework::Vector2::Distance(start, end) / 12.f;
        if (this->fastMoving)
        {
            num /= 3.f;
        }
        System::SharedPtr<Tween> tween = Tween::Create(Monocle::Tween::TweenMode::YoyoLooping, Ease::SineInOut, num, true);
        auto self = System::SharedPtr<DreamBlock>(this);
        // TO DO: The lambda expression captures this by the strong reference, and is assigned to the class field or property
        tween->OnUpdate = System::Action<System::SharedPtr<Tween>>(static_cast<std::function<void(System::SharedPtr<Tween> t)>>([_lch_start, &start, _lch_end, &end, self](System::SharedPtr<Tween> t) -> void
        {
            if (self->Collidable)
            {
                self->MoveTo(Microsoft::Xna::Framework::Vector2::Lerp(start, end, t->get_Eased()));
                return;
            }
            self->MoveToNaive(Microsoft::Xna::Framework::Vector2::Lerp(start, end, t->get_Eased()));
        })).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("start", start).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("end", end).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("self", self);
        Monocle::Entity::Add(tween);
    }
    if (!this->playerHasDreamDash)
    {
        Monocle::Entity::Add(this->occlude = System::MakeObject<LightOcclude>(1.f));
    }
    this->Setup();
}

void DreamBlock::Setup()
{
    this->particles = System::MakeArray<Celeste::DreamBlock::DreamParticle>((int32_t)(Celeste::Solid::get_Width() / 8.f * (Celeste::Solid::get_Height() / 8.f) * 0.7f));
    for (int32_t i = 0; i < this->particles->get_Length(); i++)
    {
        this->particles[i].Position = Microsoft::Xna::Framework::Vector2(Calc::NextFloat(Calc::Random, Celeste::Solid::get_Width()), Calc::NextFloat(Calc::Random, Celeste::Solid::get_Height()));
        this->particles[i].Layer = Calc::Choose(Calc::Random, 0, 1, 1, 2, 2, 2);
        this->particles[i].TimeOffset = Calc::NextFloat(Calc::Random);
        this->particles[i].Color = Microsoft::Xna::Framework::Color::get_LightGray() * (0.5f + (float)this->particles[i].Layer / 2.f * 0.5f);
        if (this->playerHasDreamDash)
        {
            switch (this->particles[i].Layer)
            {
                case 0:
                    this->particles[i].Color = Calc::Choose(Calc::Random, Calc::HexToColor(u"FFEF11"), Calc::HexToColor(u"FF00D0"), Calc::HexToColor(u"08a310"));
                    break;
                
                case 1:
                    this->particles[i].Color = Calc::Choose(Calc::Random, Calc::HexToColor(u"5fcde4"), Calc::HexToColor(u"7fb25e"), Calc::HexToColor(u"E0564C"));
                    break;
                
                case 2:
                    this->particles[i].Color = Calc::Choose(Calc::Random, Calc::HexToColor(u"5b6ee1"), Calc::HexToColor(u"CC3B3B"), Calc::HexToColor(u"7daa64"));
                    break;
                
            }
        }
    }
}

void DreamBlock::OnPlayerExit(System::SharedPtr<Player> player)
{
    Dust::Burst(player->Position, Calc::Angle(player->Speed), 16, nullptr);
    Microsoft::Xna::Framework::Vector2 value = Microsoft::Xna::Framework::Vector2::get_Zero();
    if (Monocle::Entity::CollideCheck(player, this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX() * 4.f))
    {
        value = Microsoft::Xna::Framework::Vector2::get_UnitX();
    }
    else if (Monocle::Entity::CollideCheck(player, this->Position - Microsoft::Xna::Framework::Vector2::get_UnitX() * 4.f))
    {
        value = -Microsoft::Xna::Framework::Vector2::get_UnitX();
    }
    else if (Monocle::Entity::CollideCheck(player, this->Position + Microsoft::Xna::Framework::Vector2::get_UnitY() * 4.f))
    {
        value = Microsoft::Xna::Framework::Vector2::get_UnitY();
    }
    else if (Monocle::Entity::CollideCheck(player, this->Position - Microsoft::Xna::Framework::Vector2::get_UnitY() * 4.f))
    {
        value = -Microsoft::Xna::Framework::Vector2::get_UnitY();
    }
    value != Microsoft::Xna::Framework::Vector2::get_Zero();
    if (this->oneUse)
    {
        this->OneUseDestroy();
    }
}

void DreamBlock::OneUseDestroy()
{
    this->Collidable = (this->Visible = false);
    Celeste::Platform::DisableStaticMovers();
    Monocle::Entity::RemoveSelf();
}

void DreamBlock::Update()
{
    Celeste::Solid::Update();
    if (this->playerHasDreamDash)
    {
        this->animTimer += 6.f * Engine::get_DeltaTime();
        this->wobbleEase += Engine::get_DeltaTime() * 2.f;
        if (this->wobbleEase > 1.f)
        {
            this->wobbleEase = 0.f;
            this->wobbleFrom = this->wobbleTo;
            this->wobbleTo = Calc::NextFloat(Calc::Random, 6.2831855f);
        }
        this->SurfaceSoundIndex = 12;
    }
}

bool DreamBlock::BlockedCheck()
{
    System::SharedPtr<TheoCrystal> theoCrystal = Monocle::Entity::CollideFirst<System::SharedPtr<TheoCrystal> >();
    if (theoCrystal != nullptr && !this->TryActorWiggleUp(theoCrystal))
    {
        return true;
    }
    System::SharedPtr<Player> player = Monocle::Entity::CollideFirst<System::SharedPtr<Player> >();
    return player != nullptr && !this->TryActorWiggleUp(player);
}

bool DreamBlock::TryActorWiggleUp(System::SharedPtr<Monocle::Entity> actor)
{
    bool collidable = this->Collidable;
    this->Collidable = true;
    for (int32_t i = 1; i <= 4; i++)
    {
        if (!actor->CollideCheck<System::SharedPtr<Solid> >(actor->Position - Microsoft::Xna::Framework::Vector2::get_UnitY() * (float)i))
        {
            actor->Position -= Microsoft::Xna::Framework::Vector2::get_UnitY() * (float)i;
            this->Collidable = collidable;
            return true;
        }
    }
    this->Collidable = collidable;
    return false;
}

void DreamBlock::Render()
{
    System::SharedPtr<Camera> camera = Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Camera;
    if (Celeste::Solid::get_Right() < camera->get_Left() || Celeste::Solid::get_Left() > camera->get_Right() || Celeste::Solid::get_Bottom() < camera->get_Top() || Celeste::Solid::get_Top() > camera->get_Bottom())
    {
        return;
    }
    Draw::Rect(this->shake.X + Celeste::Solid::get_X(), this->shake.Y + Celeste::Solid::get_Y(), Celeste::Solid::get_Width(), Celeste::Solid::get_Height(), this->playerHasDreamDash ? DreamBlock::activeBackColor : DreamBlock::disabledBackColor);
    Microsoft::Xna::Framework::Vector2 position = Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Camera->Position;
    for (int32_t i = 0; i < this->particles->get_Length(); i++)
    {
        int32_t layer = this->particles[i].Layer;
        Microsoft::Xna::Framework::Vector2 vector = this->particles[i].Position;
        vector += position * (0.3f + 0.25f * (float)layer);
        vector = this->PutInside(vector);
        Microsoft::Xna::Framework::Color color = this->particles[i].Color;
        System::SharedPtr<MTexture> mtexture;
        if (layer == 0)
        {
            int32_t num = (int32_t)(System::Math::Modulus((this->particles[i].TimeOffset * 4.f + this->animTimer),4.f));
            mtexture = this->particleTextures[3 - num];
        }
        else if (layer == 1)
        {
            int32_t num2 = (int32_t)(System::Math::Modulus((this->particles[i].TimeOffset * 2.f + this->animTimer),2.f));
            mtexture = this->particleTextures[1 + num2];
        }
        else
        {
            mtexture = this->particleTextures[2];
        }
        if (vector.X >= Celeste::Solid::get_X() + 2.f && vector.Y >= Celeste::Solid::get_Y() + 2.f && vector.X < Celeste::Solid::get_Right() - 2.f && vector.Y < Celeste::Solid::get_Bottom() - 2.f)
        {
            mtexture->DrawCentered(vector + this->shake, color);
        }
    }
    if (this->whiteFill > 0.f)
    {
        Draw::Rect(Celeste::Solid::get_X() + this->shake.X, Celeste::Solid::get_Y() + this->shake.Y, Celeste::Solid::get_Width(), Celeste::Solid::get_Height() * this->whiteHeight, Microsoft::Xna::Framework::Color::get_White() * this->whiteFill);
    }
    this->WobbleLine(this->shake + Microsoft::Xna::Framework::Vector2(Celeste::Solid::get_X(), Celeste::Solid::get_Y()), this->shake + Microsoft::Xna::Framework::Vector2(Celeste::Solid::get_X() + Celeste::Solid::get_Width(), Celeste::Solid::get_Y()), 0.f);
    this->WobbleLine(this->shake + Microsoft::Xna::Framework::Vector2(Celeste::Solid::get_X() + Celeste::Solid::get_Width(), Celeste::Solid::get_Y()), this->shake + Microsoft::Xna::Framework::Vector2(Celeste::Solid::get_X() + Celeste::Solid::get_Width(), Celeste::Solid::get_Y() + Celeste::Solid::get_Height()), 0.7f);
    this->WobbleLine(this->shake + Microsoft::Xna::Framework::Vector2(Celeste::Solid::get_X() + Celeste::Solid::get_Width(), Celeste::Solid::get_Y() + Celeste::Solid::get_Height()), this->shake + Microsoft::Xna::Framework::Vector2(Celeste::Solid::get_X(), Celeste::Solid::get_Y() + Celeste::Solid::get_Height()), 1.5f);
    this->WobbleLine(this->shake + Microsoft::Xna::Framework::Vector2(Celeste::Solid::get_X(), Celeste::Solid::get_Y() + Celeste::Solid::get_Height()), this->shake + Microsoft::Xna::Framework::Vector2(Celeste::Solid::get_X(), Celeste::Solid::get_Y()), 2.5f);
    Draw::Rect(this->shake + Microsoft::Xna::Framework::Vector2(Celeste::Solid::get_X(), Celeste::Solid::get_Y()), 2.f, 2.f, this->playerHasDreamDash ? DreamBlock::activeLineColor : DreamBlock::disabledLineColor);
    Draw::Rect(this->shake + Microsoft::Xna::Framework::Vector2(Celeste::Solid::get_X() + Celeste::Solid::get_Width() - 2.f, Celeste::Solid::get_Y()), 2.f, 2.f, this->playerHasDreamDash ? DreamBlock::activeLineColor : DreamBlock::disabledLineColor);
    Draw::Rect(this->shake + Microsoft::Xna::Framework::Vector2(Celeste::Solid::get_X(), Celeste::Solid::get_Y() + Celeste::Solid::get_Height() - 2.f), 2.f, 2.f, this->playerHasDreamDash ? DreamBlock::activeLineColor : DreamBlock::disabledLineColor);
    Draw::Rect(this->shake + Microsoft::Xna::Framework::Vector2(Celeste::Solid::get_X() + Celeste::Solid::get_Width() - 2.f, Celeste::Solid::get_Y() + Celeste::Solid::get_Height() - 2.f), 2.f, 2.f, this->playerHasDreamDash ? DreamBlock::activeLineColor : DreamBlock::disabledLineColor);
}

Microsoft::Xna::Framework::Vector2 DreamBlock::PutInside(Microsoft::Xna::Framework::Vector2 pos)
{
    while (pos.X < Celeste::Solid::get_X())
    {
        pos.X += Celeste::Solid::get_Width();
    }
    while (pos.X > Celeste::Solid::get_X() + Celeste::Solid::get_Width())
    {
        pos.X -= Celeste::Solid::get_Width();
    }
    while (pos.Y < Celeste::Solid::get_Y())
    {
        pos.Y += Celeste::Solid::get_Height();
    }
    while (pos.Y > Celeste::Solid::get_Y() + Celeste::Solid::get_Height())
    {
        pos.Y -= Celeste::Solid::get_Height();
    }
    return pos;
}

void DreamBlock::WobbleLine(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to, float offset)
{
    float num = (to - from).Length();
    Microsoft::Xna::Framework::Vector2 vector = Microsoft::Xna::Framework::Vector2::Normalize(to - from);
    Microsoft::Xna::Framework::Vector2 vector2(vector.Y, -vector.X);
    Microsoft::Xna::Framework::Color color = this->playerHasDreamDash ? DreamBlock::activeLineColor : DreamBlock::disabledLineColor;
    Microsoft::Xna::Framework::Color color2 = this->playerHasDreamDash ? DreamBlock::activeBackColor : DreamBlock::disabledBackColor;
    if (this->whiteFill > 0.f)
    {
        color = Microsoft::Xna::Framework::Color::Lerp(color, Microsoft::Xna::Framework::Color::get_White(), this->whiteFill);
        color2 = Microsoft::Xna::Framework::Color::Lerp(color2, Microsoft::Xna::Framework::Color::get_White(), this->whiteFill);
    }
    float scaleFactor = 0.f;
    int32_t num2 = 16;
    int32_t num3 = 2;
    while ((float)num3 < num - 2.f)
    {
        float num4 = this->Lerp(this->LineAmplitude(this->wobbleFrom + offset, (float)num3), this->LineAmplitude(this->wobbleTo + offset, (float)num3), this->wobbleEase);
        if ((float)(num3 + num2) >= num)
        {
            num4 = 0.f;
        }
        float num5 = System::Math::Min((float)num2, num - 2.f - (float)num3);
        Microsoft::Xna::Framework::Vector2 vector3 = from + vector * (float)num3 + vector2 * scaleFactor;
        Microsoft::Xna::Framework::Vector2 vector4 = from + vector * ((float)num3 + num5) + vector2 * num4;
        Draw::Line(vector3 - vector2, vector4 - vector2, color2);
        Draw::Line(vector3 - vector2 * 2.f, vector4 - vector2 * 2.f, color2);
        Draw::Line(vector3, vector4, color);
        scaleFactor = num4;
        num3 += num2;
    }
}

float DreamBlock::LineAmplitude(float seed, float index)
{
    return (float)(System::Math::Sin((double)(seed + index / 16.f) + System::Math::Sin((double)(seed * 2.f + index / 32.f)) * 6.2831854820251465) + 1.0) * 1.5f;
}

float DreamBlock::Lerp(float a, float b, float percent)
{
    return a + (b - a) * percent;
}

void DreamBlock::_anonymous_method_0(System::SharedPtr<DreamBlock> self, Microsoft::Xna::Framework::Vector2 t)
{
    this->shake = t;
}

System::SharedPtr<System::Collections::IEnumerator> DreamBlock::Activate()
{
    System::SharedPtr<Level> level = Monocle::Entity::SceneAs<System::SharedPtr<Level> >();
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    Input::Rumble(Celeste::RumbleStrength::Light, Celeste::RumbleLength::Long);
    Monocle::Entity::Add(this->shaker = System::MakeObject<Shaker>(true, static_cast<System::Action<Microsoft::Xna::Framework::Vector2>>(std::bind(&DreamBlock::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1))));
    this->shaker->Interval = 0.02f;
    this->shaker->set_On(true);
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime())
    {
        this->whiteFill = Ease::CubeIn(p);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->shaker->set_On(false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    this->ActivateNoRoutine();
    this->whiteHeight = 1.f;
    this->whiteFill = 1.f;
    for (float p = 1.f; p > 0.f; p -= Engine::get_DeltaTime() * 0.5f)
    {
        this->whiteHeight = p;
        if (level->OnInterval(0.1f))
        {
            int32_t num = 0;
            while ((float)num < Celeste::Solid::get_Width())
            {
                level->ParticlesFG->Emit(Strawberry::P_WingsBurst, Microsoft::Xna::Framework::Vector2(Celeste::Solid::get_X() + (float)num, Celeste::Solid::get_Y() + Celeste::Solid::get_Height() * this->whiteHeight + 1.f));
                num += 4;
            }
        }
        if (level->OnInterval(0.1f))
        {
            level->Shake(0.3f);
        }
        Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Short);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    while (this->whiteFill > 0.f)
    {
        this->whiteFill -= Engine::get_DeltaTime() * 3.f;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void DreamBlock::ActivateNoRoutine()
{
    if (!this->playerHasDreamDash)
    {
        this->playerHasDreamDash = true;
        this->Setup();
        Monocle::Entity::Remove(this->occlude);
    }
    this->whiteHeight = 0.f;
    this->whiteFill = 0.f;
    if (this->shaker != nullptr)
    {
        this->shaker->set_On(false);
    }
}

void DreamBlock::FootstepRipple(Microsoft::Xna::Framework::Vector2 position)
{
    if (this->playerHasDreamDash)
    {
        System::SharedPtr<DisplacementRenderer::Burst> burst = (System::AsCast<Celeste::Level>(Celeste::Solid::get_Scene()))->Displacement->AddBurst(position, 0.5f, 0.f, 40.f, 1.f, nullptr, nullptr);
        burst->WorldClipCollider = Celeste::Solid::get_Collider();
        burst->WorldClipPadding = 1;
    }
}

DreamBlock::__StaticConstructor__::__StaticConstructor__()
{
    disabledBackColor = Calc::HexToColor(u"1f2e2d");
    disabledLineColor = Calc::HexToColor(u"6a8480");
}

DreamBlock::~DreamBlock()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void DreamBlock::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Solid::GetSharedMembers(result);
    
    result.Add("Celeste::DreamBlock::node", this->node);
    result.Add("Celeste::DreamBlock::occlude", this->occlude);
    result.Add("Celeste::DreamBlock::particleTextures", this->particleTextures);
    result.Add("Celeste::DreamBlock::particles", this->particles);
    result.Add("Celeste::DreamBlock::shake", this->shake);
    result.Add("Celeste::DreamBlock::shaker", this->shaker);
}
#endif

} // namespace Celeste
