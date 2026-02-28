#include "MoveBlock.h"

#include <system/scope_guard.h>
#include <system/details/dispose_guard.h>
#include <system/collections/ienumerator_ng.h>
#include <functional>

#include "ZipMover.h"
#include "Tags.h"
#include "SoundSource.h"
#include "Player.h"
#include "Platform.h"
#include "Monocle/VirtualIntegerAxis.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/Pooler.h"
#include "Monocle/ParticleType.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Collider.h"
#include "Monocle/Camera.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Monocle/Atlas.h"
#include "LightOcclude.h"
#include "Level.h"
#include "Input.h"
#include "GFX.h"
#include "FMOD/Studio/PLAYBACK_STATE.h"
#include "FMOD/Studio/EventInstance.h"
#include "FMOD/RESULT.h"
#include "EntityData.h"
#include "Audio.h"


using namespace FMOD::Studio;
using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(736087007u, ::Celeste::MoveBlock::Border, ThisTypeBaseTypesInfo);

MoveBlock::Border::Border(System::SharedPtr<MoveBlock> parent)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Parent = parent;
    Monocle::Entity::set_Depth(1);
}

void MoveBlock::Border::Update()
{
    if (this->Parent->get_Scene() != Monocle::Entity::get_Scene())
    {
        Monocle::Entity::RemoveSelf();
    }
    Monocle::Entity::Update();
}

void MoveBlock::Border::Render()
{
    Draw::Rect(this->Parent->get_X() + this->Parent->get_Shake().X - 1.f, this->Parent->get_Y() + this->Parent->get_Shake().Y - 1.f, this->Parent->get_Width() + 2.f, this->Parent->get_Height() + 2.f, Microsoft::Xna::Framework::Color::get_Black());
}

MoveBlock::Border::~Border()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void MoveBlock::Border::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::MoveBlock::Border::Parent", this->Parent);
}
#endif

RTTI_INFO_IMPL_HASH(3480790638u, ::Celeste::MoveBlock::Debris, ThisTypeBaseTypesInfo);

void MoveBlock::Debris::_anonymous_method_0(System::SharedPtr<MoveBlock::Debris> self, CollisionData c)
{
    this->speed.X = -this->speed.X * 0.5f;
}

void MoveBlock::Debris::_anonymous_method_1(System::SharedPtr<MoveBlock::Debris> self, CollisionData c)
{
    if (this->firstHit || this->speed.Y > 50.f)
    {
        Audio::Play(u"event:/game/general/debris_stone", this->Position, u"debris_velocity", Calc::ClampedMap(this->speed.Y, 0.f, 600.f, 0.f, 1.f));
    }
    if (this->speed.Y > 0.f && this->speed.Y < 40.f)
    {
        this->speed.Y = 0.f;
    }
    else
    {
        this->speed.Y = -this->speed.Y * 0.25f;
    }
    this->firstHit = false;
}

MoveBlock::Debris::Debris() : Actor(Microsoft::Xna::Framework::Vector2::get_Zero()), shaking(false), returning(false)
    , returnEase(0), returnDuration(0), firstHit(false), alpha(0), spin(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Celeste::Actor::set_Tag(BitTag::to_Int32(Tags::TransitionUpdate));
    Celeste::Actor::set_Collider(System::MakeObject<Hitbox>(4.f, 4.f, -2.f, -2.f));
    Monocle::Entity::Add(this->sprite = System::MakeObject<Image>(Calc::Choose(Calc::Random, GFX::Game->GetAtlasSubtextures(u"objects/moveblock/debris"))));
    this->sprite->CenterOrigin();
    this->sprite->set_FlipX(Calc::Chance(Calc::Random, 0.5f));
    this->onCollideH = std::bind(&MoveBlock::Debris::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1);
    this->onCollideV = std::bind(&MoveBlock::Debris::_anonymous_method_1, this, System::MakeSharedPtr(this), std::placeholders::_1);
}

void MoveBlock::Debris::OnSquish(CollisionData data)
{
}

System::SharedPtr<MoveBlock::Debris> MoveBlock::Debris::Init(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 center, Microsoft::Xna::Framework::Vector2 returnTo)
{
    this->Collidable = true;
    this->Position = position;
    this->speed = Calc::SafeNormalize((position - center), 60.f + Calc::NextFloat(Calc::Random, 60.f));
    this->home = returnTo;
    this->sprite->Position = Microsoft::Xna::Framework::Vector2::get_Zero();
    this->sprite->Rotation = Calc::NextAngle(Calc::Random);
    this->returning = false;
    this->shaking = false;
    this->sprite->Scale.X = 1.f;
    this->sprite->Scale.Y = 1.f;
    this->sprite->Color = Microsoft::Xna::Framework::Color::get_White();
    this->alpha = 1.f;
    this->firstHit = false;
    this->spin = Calc::Range(Calc::Random, 3.4906585f, 10.471975f) * (float)Calc::Choose(Calc::Random, 1, -1);
    return System::MakeSharedPtr(this);
}

void MoveBlock::Debris::Update()
{
    Celeste::Actor::Update();
    if (!this->returning)
    {
        if (this->Collidable)
        {
            this->speed.X = Calc::Approach(this->speed.X, 0.f, Engine::get_DeltaTime() * 100.f);
            if (!Celeste::Actor::OnGround(1))
            {
                this->speed.Y = this->speed.Y + 400.f * Engine::get_DeltaTime();
            }
            Celeste::Actor::MoveH(this->speed.X * Engine::get_DeltaTime(), this->onCollideH, nullptr);
            Celeste::Actor::MoveV(this->speed.Y * Engine::get_DeltaTime(), this->onCollideV, nullptr);
        }
        if (this->shaking && Celeste::Actor::get_Scene()->OnInterval(0.05f))
        {
            this->sprite->set_X((float)(-1 + Calc::Random->Next(3)));
            this->sprite->set_Y((float)(-1 + Calc::Random->Next(3)));
        }
    }
    else
    {
        this->Position = this->returnCurve.GetPoint(Ease::CubeOut(this->returnEase));
        this->returnEase = Calc::Approach(this->returnEase, 1.f, Engine::get_DeltaTime() / this->returnDuration);
        this->sprite->Scale = Microsoft::Xna::Framework::Vector2::get_One() * (1.f + this->returnEase * 0.5f);
    }
    if ((System::AsCast<Celeste::Level>(Celeste::Actor::get_Scene()))->get_Transitioning())
    {
        this->alpha = Calc::Approach(this->alpha, 0.f, Engine::get_DeltaTime() * 4.f);
        this->sprite->Color = Microsoft::Xna::Framework::Color::get_White() * this->alpha;
    }
    this->sprite->Rotation += this->spin * Calc::ClampedMap(System::Math::Abs(this->speed.Y), 50.f, 150.f, 0.f, 1.f) * Engine::get_DeltaTime();
}

void MoveBlock::Debris::StopMoving()
{
    this->Collidable = false;
}

void MoveBlock::Debris::StartShaking()
{
    this->shaking = true;
}

void MoveBlock::Debris::ReturnHome(float duration)
{
    if (Celeste::Actor::get_Scene() != nullptr)
    {
        System::SharedPtr<Camera> camera = (System::AsCast<Celeste::Level>(Celeste::Actor::get_Scene()))->Camera;
        if (Celeste::Actor::get_X() < camera->get_X())
        {
            Celeste::Actor::set_X(camera->get_X() - 8.f);
        }
        if (Celeste::Actor::get_Y() < camera->get_Y())
        {
            Celeste::Actor::set_Y(camera->get_Y() - 8.f);
        }
        if (Celeste::Actor::get_X() > camera->get_X() + 320.f)
        {
            Celeste::Actor::set_X(camera->get_X() + 320.f + 8.f);
        }
        if (Celeste::Actor::get_Y() > camera->get_Y() + 180.f)
        {
            Celeste::Actor::set_Y(camera->get_Y() + 180.f + 8.f);
        }
    }
    this->returning = true;
    this->returnEase = 0.f;
    this->returnDuration = duration;
    Microsoft::Xna::Framework::Vector2 vector = Calc::SafeNormalize((this->home - this->Position));
    Microsoft::Xna::Framework::Vector2 control = (this->Position + this->home) / 2.f + Microsoft::Xna::Framework::Vector2(vector.Y, -vector.X) * (Calc::NextFloat(Calc::Random, 16.f) + 16.f) * (float)Calc::Facing(Calc::Random);
    this->returnCurve = SimpleCurve(this->Position, this->home, control);
}

MoveBlock::Debris::~Debris()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void MoveBlock::Debris::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Actor::GetSharedMembers(result);
    
    result.Add("Celeste::MoveBlock::Debris::sprite", this->sprite);
    result.Add("Celeste::MoveBlock::Debris::home", this->home);
    result.Add("Celeste::MoveBlock::Debris::speed", this->speed);
    result.Add("Celeste::MoveBlock::Debris::returnCurve", this->returnCurve);
    result.Add("Celeste::MoveBlock::Debris::onCollideH", this->onCollideH);
    result.Add("Celeste::MoveBlock::Debris::onCollideV", this->onCollideV);
}
#endif


RTTI_INFO_IMPL_HASH(907920115u, ::Celeste::MoveBlock, ThisTypeBaseTypesInfo);

System::SharedPtr<Monocle::ParticleType> MoveBlock::P_Activate;
System::SharedPtr<Monocle::ParticleType> MoveBlock::P_Break;
System::SharedPtr<Monocle::ParticleType> MoveBlock::P_Move;
const float MoveBlock::Accel = 300.f;
const float MoveBlock::MoveSpeed = 60.f;
const float MoveBlock::FastMoveSpeed = 75.f;
const float MoveBlock::SteerSpeed = 50.265484f;
const float MoveBlock::MaxAngle = 0.7853982f;
const float MoveBlock::NoSteerTime = 0.2f;
const float MoveBlock::CrashTime = 0.15f;
const float MoveBlock::CrashResetTime = 0.1f;
const float MoveBlock::RegenTime = 3.f;
Microsoft::Xna::Framework::Color MoveBlock::idleBgFill;
Microsoft::Xna::Framework::Color MoveBlock::pressedBgFill;
Microsoft::Xna::Framework::Color MoveBlock::breakingBgFill;

MoveBlock::__StaticConstructor__ MoveBlock::s_constructor__;

MoveBlock::MoveBlock(Microsoft::Xna::Framework::Vector2 position, int32_t width, int32_t height, MoveBlock::Directions direction, bool canSteer, bool fast)
    : Solid(position, (float)width, (float)height, false), canSteer(false), fast(false)
    , direction(((Celeste::MoveBlock::Directions)0)), homeAngle(0), angleSteerSign(0)
    , state(((Celeste::MoveBlock::MovementState)0)), leftPressed(false), rightPressed(false), topPressed(false)
    , speed(0), targetSpeed(0), angle(0), targetAngle(0)
    , body(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Image>>>())
    , topButton(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Image>>>())
    , leftButton(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Image>>>())
    , rightButton(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Image>>>())
    , arrows(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<MTexture>>>())
    , fillColor(MoveBlock::idleBgFill), flash(0), triggered(false), particleRemainder(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Celeste::Solid::set_Depth(-1);
    this->startPosition = position;
    this->canSteer = canSteer;
    this->direction = direction;
    this->fast = fast;
    switch (direction)
    {
        case Celeste::MoveBlock::Directions::Left:
            this->homeAngle = (this->targetAngle = (this->angle = 3.1415927f));
            this->angleSteerSign = -1;
            break;
        
        default: 
            this->homeAngle = (this->targetAngle = (this->angle = 0.f));
            this->angleSteerSign = 1;
            break;
        
        case Celeste::MoveBlock::Directions::Up:
            this->homeAngle = (this->targetAngle = (this->angle = -1.5707964f));
            this->angleSteerSign = 1;
            break;
        
        case Celeste::MoveBlock::Directions::Down:
            this->homeAngle = (this->targetAngle = (this->angle = 1.5707964f));
            this->angleSteerSign = -1;
            break;
        
    }
    int32_t num = width / 8;
    int32_t num2 = height / 8;
    System::SharedPtr<MTexture> mtexture = GFX::Game->idx_get(u"objects/moveBlock/base");
    System::SharedPtr<MTexture> mtexture2 = GFX::Game->idx_get(u"objects/moveBlock/button");
    if (canSteer && (direction == Celeste::MoveBlock::Directions::Left || direction == Celeste::MoveBlock::Directions::Right))
    {
        for (int32_t i = 0; i < num; i++)
        {
            int32_t num3 = (i == 0) ? 0 : ((i < num - 1) ? 1 : 2);
            this->AddImage(mtexture2->GetSubtexture(num3 * 8, 0, 8, 8, nullptr), Microsoft::Xna::Framework::Vector2((float)(i * 8), -4.f), 0.f, Microsoft::Xna::Framework::Vector2(1.f, 1.f), this->topButton);
        }
        mtexture = GFX::Game->idx_get(u"objects/moveBlock/base_h");
    }
    else if (canSteer && (direction == Celeste::MoveBlock::Directions::Up || direction == Celeste::MoveBlock::Directions::Down))
    {
        for (int32_t j = 0; j < num2; j++)
        {
            int32_t num4 = (j == 0) ? 0 : ((j < num2 - 1) ? 1 : 2);
            this->AddImage(mtexture2->GetSubtexture(num4 * 8, 0, 8, 8, nullptr), Microsoft::Xna::Framework::Vector2(-4.f, (float)(j * 8)), 1.5707964f, Microsoft::Xna::Framework::Vector2(1.f, -1.f), this->leftButton);
            this->AddImage(mtexture2->GetSubtexture(num4 * 8, 0, 8, 8, nullptr), Microsoft::Xna::Framework::Vector2((float)((num - 1) * 8 + 4), (float)(j * 8)), 1.5707964f, Microsoft::Xna::Framework::Vector2(1.f, 1.f), this->rightButton);
        }
        mtexture = GFX::Game->idx_get(u"objects/moveBlock/base_v");
    }
    for (int32_t k = 0; k < num; k++)
    {
        for (int32_t l = 0; l < num2; l++)
        {
            int32_t num5 = (k == 0) ? 0 : ((k < num - 1) ? 1 : 2);
            int32_t num6 = (l == 0) ? 0 : ((l < num2 - 1) ? 1 : 2);
            this->AddImage(mtexture->GetSubtexture(num5 * 8, num6 * 8, 8, 8, nullptr), Microsoft::Xna::Framework::Vector2((float)k, (float)l) * 8.f, 0.f, Microsoft::Xna::Framework::Vector2(1.f, 1.f), this->body);
        }
    }
    this->arrows = GFX::Game->GetAtlasSubtextures(u"objects/moveBlock/arrow");
    Monocle::Entity::Add(this->moveSfx = System::MakeObject<SoundSource>());
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Controller(), true));
    this->UpdateColors();
    Monocle::Entity::Add(System::MakeObject<LightOcclude>(0.5f));
}

MoveBlock::MoveBlock(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : MoveBlock(data->Position + offset, data->Width, data->Height, data->Enum<MoveBlock::Directions>(u"direction", Celeste::MoveBlock::Directions::Left), data->Bool(u"canSteer", true), data->Bool(u"fast", false))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
}

void MoveBlock::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::Solid::Awake(scene);
    scene->Add(this->border = System::MakeObject<MoveBlock::Border>(System::MakeSharedPtr(this)));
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
System::SharedPtr<System::Collections::IEnumerator> MoveBlock::Controller()
{
    for (; ; )
    {
        this->triggered = false;
        this->state = Celeste::MoveBlock::MovementState::Idling;
        while (!this->triggered && !Celeste::Solid::HasPlayerRider())
        {
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
        Audio::Play(u"event:/game/04_cliffside/arrowblock_activate", this->Position);
        this->state = Celeste::MoveBlock::MovementState::Moving;
        Celeste::Platform::StartShaking(0.2f);
        this->ActivateParticles();
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.2f;
        
        this->targetSpeed = (this->fast ? 75.f : 60.f);
        this->moveSfx->Play(u"event:/game/04_cliffside/arrowblock_move", nullptr, 0.f);
        this->moveSfx->Param(u"arrow_stop", 0.f);
        this->StopPlayerRunIntoAnimation = false;
        float crashTimer = 0.15f;
        float crashResetTimer = 0.1f;
        float noSteerTimer = 0.2f;
        for (; ; )
        {
            if (this->canSteer)
            {
                this->targetAngle = this->homeAngle;
                bool flag;
                if (this->direction == Celeste::MoveBlock::Directions::Right || this->direction == Celeste::MoveBlock::Directions::Left)
                {
                    flag = Celeste::Solid::HasPlayerOnTop();
                }
                else
                {
                    flag = Celeste::Solid::HasPlayerClimbing();
                }
                if (flag && noSteerTimer > 0.f)
                {
                    noSteerTimer -= Engine::get_DeltaTime();
                }
                if (flag)
                {
                    if (noSteerTimer <= 0.f)
                    {
                        if (this->direction == Celeste::MoveBlock::Directions::Right || this->direction == Celeste::MoveBlock::Directions::Left)
                        {
                            this->targetAngle = this->homeAngle + 0.7853982f * (float)this->angleSteerSign * (float)Input::MoveY->Value;
                        }
                        else
                        {
                            this->targetAngle = this->homeAngle + 0.7853982f * (float)this->angleSteerSign * (float)Input::MoveX->Value;
                        }
                    }
                }
                else
                {
                    noSteerTimer = 0.2f;
                }
            }
            if (Celeste::Solid::get_Scene()->OnInterval(0.02f))
            {
                this->MoveParticles();
            }
            this->speed = Calc::Approach(this->speed, this->targetSpeed, 300.f * Engine::get_DeltaTime());
            this->angle = Calc::Approach(this->angle, this->targetAngle, 50.265484f * Engine::get_DeltaTime());
            Microsoft::Xna::Framework::Vector2 vector = Calc::AngleToVector(this->angle, this->speed);
            Microsoft::Xna::Framework::Vector2 vector2 = vector * Engine::get_DeltaTime();
            bool flag2;
            if (this->direction == Celeste::MoveBlock::Directions::Right || this->direction == Celeste::MoveBlock::Directions::Left)
            {
                flag2 = this->MoveCheck(Calc::XComp(vector2));
                this->noSquish = Celeste::Solid::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
                Celeste::Platform::MoveVCollideSolids(vector2.Y, false, static_cast<System::Action<Microsoft::Xna::Framework::Vector2, Microsoft::Xna::Framework::Vector2, System::SharedPtr<Platform>>>(nullptr));
                this->noSquish.reset();
                this->LiftSpeed = vector;
                if (Celeste::Solid::get_Scene()->OnInterval(0.03f))
                {
                    if (vector2.Y > 0.f)
                    {
                        this->ScrapeParticles(Microsoft::Xna::Framework::Vector2::get_UnitY());
                    }
                    else if (vector2.Y < 0.f)
                    {
                        this->ScrapeParticles(-Microsoft::Xna::Framework::Vector2::get_UnitY());
                    }
                }
            }
            else
            {
                flag2 = this->MoveCheck(Calc::YComp(vector2));
                this->noSquish = Celeste::Solid::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
                Celeste::Platform::MoveHCollideSolids(vector2.X, false, static_cast<System::Action<Microsoft::Xna::Framework::Vector2, Microsoft::Xna::Framework::Vector2, System::SharedPtr<Platform>>>(nullptr));
                this->noSquish.reset();
                this->LiftSpeed = vector;
                if (Celeste::Solid::get_Scene()->OnInterval(0.03f))
                {
                    if (vector2.X > 0.f)
                    {
                        this->ScrapeParticles(Microsoft::Xna::Framework::Vector2::get_UnitX());
                    }
                    else if (vector2.X < 0.f)
                    {
                        this->ScrapeParticles(-Microsoft::Xna::Framework::Vector2::get_UnitX());
                    }
                }
                if (this->direction == Celeste::MoveBlock::Directions::Down && Celeste::Solid::get_Top() > (float)(Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->get_Bounds().get_Bottom() + 32))
                {
                    flag2 = true;
                }
            }
            if (flag2)
            {
                this->moveSfx->Param(u"arrow_stop", 1.f);
                crashResetTimer = 0.1f;
                if (crashTimer <= 0.f)
                {
                    break;
                }
                crashTimer -= Engine::get_DeltaTime();
            }
            else
            {
                this->moveSfx->Param(u"arrow_stop", 0.f);
                if (crashResetTimer > 0.f)
                {
                    crashResetTimer -= Engine::get_DeltaTime();
                }
                else
                {
                    crashTimer = 0.15f;
                }
            }
            System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Celeste::Solid::get_Scene());
            if (Celeste::Solid::get_Left() < (float)level->get_Bounds().get_Left() || Celeste::Solid::get_Top() < (float)level->get_Bounds().get_Top() || Celeste::Solid::get_Right() > (float)level->get_Bounds().get_Right())
            {
                break;
            }
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
        Audio::Play(u"event:/game/04_cliffside/arrowblock_break", this->Position);
        this->moveSfx->Stop(true);
        this->state = Celeste::MoveBlock::MovementState::Breaking;
        this->speed = (this->targetSpeed = 0.f);
        this->angle = (this->targetAngle = this->homeAngle);
        Celeste::Platform::StartShaking(0.2f);
        this->StopPlayerRunIntoAnimation = true;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.2f;
        
        this->BreakParticles();
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<MoveBlock::Debris>>> debris = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<MoveBlock::Debris>>>();
        int32_t num = 0;
        while ((float)num < Celeste::Solid::get_Width())
        {
            int32_t num2 = 0;
            while ((float)num2 < Celeste::Solid::get_Height())
            {
                Microsoft::Xna::Framework::Vector2 value((float)num + 4.f, (float)num2 + 4.f);
                System::SharedPtr<MoveBlock::Debris> debris2 = Engine::get_Pooler()->Create<System::SharedPtr<MoveBlock::Debris> >()->Init(this->Position + value, Celeste::Solid::get_Center(), this->startPosition + value);
                debris->Add(debris2);
                Celeste::Solid::get_Scene()->Add(debris2);
                num2 += 8;
            }
            num += 8;
        }
        Celeste::Platform::MoveStaticMovers(this->startPosition - this->Position);
        Celeste::Platform::DisableStaticMovers();
        this->Position = this->startPosition;
        this->Visible = (this->Collidable = false);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 2.2f;
        
        {
            System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<MoveBlock::Debris>>::Enumerator> enumerator = System::ExplicitCast<System::Collections::Generic::List<System::SharedPtr<MoveBlock::Debris>>::Enumerator>(debris->GetEnumerator());
            // Clearing resources under 'using' statement
            System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator});
            // ------------------------------------------
            
            try
            {
                while (enumerator->MoveNext())
                {
                    System::SharedPtr<MoveBlock::Debris> debris3 = enumerator->get_Current();
                    debris3->StopMoving();
                }
                goto IL_6BE;
            }
            catch(...)
            {
                __dispose_guard_0.SetCurrentException(std::current_exception());
            }
        }
        goto IL_6A7;
        IL_6BE:
        if (!Monocle::Entity::CollideCheck<System::SharedPtr<Actor> >() && !Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >())
        {
            this->Collidable = true;
            System::SharedPtr<EventInstance> instance = Audio::Play(u"event:/game/04_cliffside/arrowblock_reform_begin", debris->idx_get(0)->Position);
            System::SharedPtr<Coroutine> routine;
            Monocle::Entity::Add(routine = System::MakeObject<Coroutine>(this->SoundFollowsDebrisCenter(instance, debris), true));
            
            {
                auto debris4_enumerator = (debris)->GetEnumerator();
                while (debris4_enumerator->MoveNext())
                {
                    auto&& debris4 = debris4_enumerator->get_Current();
                    
                    debris4->StartShaking();
                }
            }
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return 0.2f;
            
            
            {
                auto debris5_enumerator = (debris)->GetEnumerator();
                while (debris5_enumerator->MoveNext())
                {
                    auto&& debris5 = debris5_enumerator->get_Current();
                    
                    debris5->ReturnHome(0.65f);
                }
            }
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return 0.6f;
            
            routine->RemoveSelf();
            
            {
                auto debris6_enumerator = (debris)->GetEnumerator();
                while (debris6_enumerator->MoveNext())
                {
                    auto&& debris6 = debris6_enumerator->get_Current();
                    
                    debris6->RemoveSelf();
                }
            }
            routine.reset();
            Audio::Play(u"event:/game/04_cliffside/arrowblock_reappear", this->Position);
            this->Visible = true;
            Celeste::Platform::EnableStaticMovers();
            this->speed = (this->targetSpeed = 0.f);
            this->angle = (this->targetAngle = this->homeAngle);
            this->noSquish.reset();
            this->fillColor = MoveBlock::idleBgFill;
            this->UpdateColors();
            this->flash = 1.f;
            debris.reset();
            continue;
        }
        IL_6A7:
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
        goto IL_6BE;
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

System::SharedPtr<System::Collections::IEnumerator> MoveBlock::SoundFollowsDebrisCenter(System::SharedPtr<FMOD::Studio::EventInstance> instance, System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<MoveBlock::Debris>>> debris)
{
    for (; ; )
    {
        PLAYBACK_STATE playback_STATE;
        instance->getPlaybackState(playback_STATE);
        if (playback_STATE == FMOD::Studio::PLAYBACK_STATE::STOPPED)
        {
            break;
        }
        Microsoft::Xna::Framework::Vector2 vector = Microsoft::Xna::Framework::Vector2::get_Zero();
        
        {
            auto debris2_enumerator = (debris)->GetEnumerator();
            while (debris2_enumerator->MoveNext())
            {
                auto&& debris2 = debris2_enumerator->get_Current();
                
                vector += debris2->Position;
            }
        }
        vector /= (float)debris->get_Count();
        Audio::Position(instance, vector);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void MoveBlock::Update()
{
    Celeste::Solid::Update();
    if (this->canSteer)
    {
        bool flag = (this->direction == Celeste::MoveBlock::Directions::Up || this->direction == Celeste::MoveBlock::Directions::Down) && Monocle::Entity::CollideCheck<System::SharedPtr<Player> >(this->Position + Microsoft::Xna::Framework::Vector2(-1.f, 0.f));
        bool flag2 = (this->direction == Celeste::MoveBlock::Directions::Up || this->direction == Celeste::MoveBlock::Directions::Down) && Monocle::Entity::CollideCheck<System::SharedPtr<Player> >(this->Position + Microsoft::Xna::Framework::Vector2(1.f, 0.f));
        bool flag3 = (this->direction == Celeste::MoveBlock::Directions::Left || this->direction == Celeste::MoveBlock::Directions::Right) && Monocle::Entity::CollideCheck<System::SharedPtr<Player> >(this->Position + Microsoft::Xna::Framework::Vector2(0.f, -1.f));
        
        {
            auto image_enumerator = (this->topButton)->GetEnumerator();
            while (image_enumerator->MoveNext())
            {
                auto&& image = image_enumerator->get_Current();
                
                image->set_Y((float)(flag3 ? 2 : 0));
            }
        }
        
        {
            auto image2_enumerator = (this->leftButton)->GetEnumerator();
            while (image2_enumerator->MoveNext())
            {
                auto&& image2 = image2_enumerator->get_Current();
                
                image2->set_X((float)(flag ? 2 : 0));
            }
        }
        
        {
            auto image3_enumerator = (this->rightButton)->GetEnumerator();
            while (image3_enumerator->MoveNext())
            {
                auto&& image3 = image3_enumerator->get_Current();
                
                image3->set_X(Celeste::Solid::get_Width() + (float)(flag2 ? -2 : 0));
            }
        }
        if ((flag && !this->leftPressed) || (flag3 && !this->topPressed) || (flag2 && !this->rightPressed))
        {
            Audio::Play(u"event:/game/04_cliffside/arrowblock_side_depress", this->Position);
        }
        if ((!flag && this->leftPressed) || (!flag3 && this->topPressed) || (!flag2 && this->rightPressed))
        {
            Audio::Play(u"event:/game/04_cliffside/arrowblock_side_release", this->Position);
        }
        this->leftPressed = flag;
        this->rightPressed = flag2;
        this->topPressed = flag3;
    }
    if (this->moveSfx != nullptr && this->moveSfx->get_Playing())
    {
        int32_t num = (int32_t)System::Math::Floor((double)(System::Math::Modulus((-(double)Calc::Angle((Calc::AngleToVector(this->angle, 1.f) * Microsoft::Xna::Framework::Vector2(-1.f, 1.f))) + 6.2831855f),(double)6.2831855f) / 6.2831855f * 8.f + 0.5f));
        this->moveSfx->Param(u"arrow_influence", (float)(num + 1));
    }
    this->border->Visible = this->Visible;
    this->flash = Calc::Approach(this->flash, 0.f, Engine::get_DeltaTime() * 5.f);
    this->UpdateColors();
}

void MoveBlock::OnStaticMoverTrigger(System::SharedPtr<StaticMover> sm)
{
    this->triggered = true;
}

void MoveBlock::MoveHExact(int32_t move)
{
    if (this->noSquish != nullptr)
    {
        if (move >= 0 || this->noSquish->get_X() >= Celeste::Solid::get_X())
        {
            if (move <= 0 || this->noSquish->get_X() <= Celeste::Solid::get_X())
            {
                goto IL_6E;
            }
        }
        while (move != 0 && this->noSquish->CollideCheck<System::SharedPtr<Solid> >(this->noSquish->Position + Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)move))
        {
            move -= System::Math::Sign(move);
        }
    }
    IL_6E:
    Celeste::Solid::MoveHExact(move);
}

void MoveBlock::MoveVExact(int32_t move)
{
    if (this->noSquish != nullptr && move < 0 && this->noSquish->get_Y() <= Celeste::Solid::get_Y())
    {
        while (move != 0 && this->noSquish->CollideCheck<System::SharedPtr<Solid> >(this->noSquish->Position + Microsoft::Xna::Framework::Vector2::get_UnitY() * (float)move))
        {
            move -= System::Math::Sign(move);
        }
    }
    Celeste::Solid::MoveVExact(move);
}

bool MoveBlock::MoveCheck(Microsoft::Xna::Framework::Vector2 speed)
{
    if (speed.X != 0.f)
    {
        if (Celeste::Platform::MoveHCollideSolids(speed.X, false, static_cast<System::Action<Microsoft::Xna::Framework::Vector2, Microsoft::Xna::Framework::Vector2, System::SharedPtr<Platform>>>(nullptr)))
        {
            for (int32_t i = 1; i <= 3; i++)
            {
                for (int32_t j = 1; j >= -1; j -= 2)
                {
                    Microsoft::Xna::Framework::Vector2 value((float)System::Math::Sign(speed.X), (float)(i * j));
                    if (!Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >(this->Position + value))
                    {
                        this->MoveVExact(i * j);
                        this->MoveHExact(System::Math::Sign(speed.X));
                        return false;
                    }
                }
            }
            return true;
        }
        return false;
    }
    else
    {
        if (speed.Y == 0.f)
        {
            return false;
        }
        if (Celeste::Platform::MoveVCollideSolids(speed.Y, false, static_cast<System::Action<Microsoft::Xna::Framework::Vector2, Microsoft::Xna::Framework::Vector2, System::SharedPtr<Platform>>>(nullptr)))
        {
            for (int32_t k = 1; k <= 3; k++)
            {
                for (int32_t l = 1; l >= -1; l -= 2)
                {
                    Microsoft::Xna::Framework::Vector2 value2((float)(k * l), (float)System::Math::Sign(speed.Y));
                    if (!Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >(this->Position + value2))
                    {
                        this->MoveHExact(k * l);
                        this->MoveVExact(System::Math::Sign(speed.Y));
                        return false;
                    }
                }
            }
            return true;
        }
        return false;
    }
}

void MoveBlock::UpdateColors()
{
    Microsoft::Xna::Framework::Color value = MoveBlock::idleBgFill;
    if (this->state == Celeste::MoveBlock::MovementState::Moving)
    {
        value = MoveBlock::pressedBgFill;
    }
    else if (this->state == Celeste::MoveBlock::MovementState::Breaking)
    {
        value = MoveBlock::breakingBgFill;
    }
    this->fillColor = Microsoft::Xna::Framework::Color::Lerp(this->fillColor, value, 10.f * Engine::get_DeltaTime());
    
    {
        auto image_enumerator = (this->topButton)->GetEnumerator();
        while (image_enumerator->MoveNext())
        {
            auto&& image = image_enumerator->get_Current();
            
            image->Color = this->fillColor;
        }
    }
    
    {
        auto image2_enumerator = (this->leftButton)->GetEnumerator();
        while (image2_enumerator->MoveNext())
        {
            auto&& image2 = image2_enumerator->get_Current();
            
            image2->Color = this->fillColor;
        }
    }
    
    {
        auto image3_enumerator = (this->rightButton)->GetEnumerator();
        while (image3_enumerator->MoveNext())
        {
            auto&& image3 = image3_enumerator->get_Current();
            
            image3->Color = this->fillColor;
        }
    }
}

void MoveBlock::AddImage(System::SharedPtr<Monocle::MTexture> tex, Microsoft::Xna::Framework::Vector2 position, float rotation, Microsoft::Xna::Framework::Vector2 scale, System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::Image>>> addTo)
{
    System::SharedPtr<Image> image = System::MakeObject<Image>(tex);
    image->Position = position + Microsoft::Xna::Framework::Vector2(4.f, 4.f);
    image->CenterOrigin();
    image->Rotation = rotation;
    image->Scale = scale;
    Monocle::Entity::Add(image);
    if (addTo != nullptr)
    {
        addTo->Add(image);
    }
}

void MoveBlock::SetVisible(System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::Image>>> images, bool visible)
{
    auto image_enumerator = (images)->GetEnumerator();
    while (image_enumerator->MoveNext())
    {
        auto&& image = image_enumerator->get_Current();
        
        image->Visible = visible;
    }
}

void MoveBlock::Render()
{
    Microsoft::Xna::Framework::Vector2 position = this->Position;
    this->Position += Celeste::Solid::get_Shake();
    
    {
        auto image_enumerator = (this->leftButton)->GetEnumerator();
        while (image_enumerator->MoveNext())
        {
            auto&& image = image_enumerator->get_Current();
            
            image->Render();
        }
    }
    
    {
        auto image2_enumerator = (this->rightButton)->GetEnumerator();
        while (image2_enumerator->MoveNext())
        {
            auto&& image2 = image2_enumerator->get_Current();
            
            image2->Render();
        }
    }
    
    {
        auto image3_enumerator = (this->topButton)->GetEnumerator();
        while (image3_enumerator->MoveNext())
        {
            auto&& image3 = image3_enumerator->get_Current();
            
            image3->Render();
        }
    }
    Draw::Rect(Celeste::Solid::get_X() + 3.f, Celeste::Solid::get_Y() + 3.f, Celeste::Solid::get_Width() - 6.f, Celeste::Solid::get_Height() - 6.f, this->fillColor);
    
    {
        auto image4_enumerator = (this->body)->GetEnumerator();
        while (image4_enumerator->MoveNext())
        {
            auto&& image4 = image4_enumerator->get_Current();
            
            image4->Render();
        }
    }
    Draw::Rect(Celeste::Solid::get_Center().X - 4.f, Celeste::Solid::get_Center().Y - 4.f, 8.f, 8.f, this->fillColor);
    if (this->state != Celeste::MoveBlock::MovementState::Breaking)
    {
        int32_t value = (int32_t)System::Math::Floor((double)(System::Math::Modulus((-(double)this->angle + 6.2831855f),(double)6.2831855f) / 6.2831855f * 8.f + 0.5f));
        this->arrows->idx_get(Calc::Clamp(value, 0, 7))->DrawCentered(Celeste::Solid::get_Center());
    }
    else
    {
        GFX::Game->idx_get(u"objects/moveBlock/x")->DrawCentered(Celeste::Solid::get_Center());
    }
    float num = this->flash * 4.f;
    Draw::Rect(Celeste::Solid::get_X() - num, Celeste::Solid::get_Y() - num, Celeste::Solid::get_Width() + num * 2.f, Celeste::Solid::get_Height() + num * 2.f, Microsoft::Xna::Framework::Color::get_White() * this->flash);
    this->Position = position;
}

void MoveBlock::ActivateParticles()
{
    bool flag = this->direction == Celeste::MoveBlock::Directions::Down || this->direction == Celeste::MoveBlock::Directions::Up;
    bool flag2 = (!this->canSteer || !flag) && !Monocle::Entity::CollideCheck<System::SharedPtr<Player> >(this->Position - Microsoft::Xna::Framework::Vector2::get_UnitX());
    bool flag3 = (!this->canSteer || !flag) && !Monocle::Entity::CollideCheck<System::SharedPtr<Player> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX());
    bool flag4 = (!this->canSteer || flag) && !Monocle::Entity::CollideCheck<System::SharedPtr<Player> >(this->Position - Microsoft::Xna::Framework::Vector2::get_UnitY());
    if (flag2)
    {
        Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->ParticlesBG->Emit(MoveBlock::P_Activate, (int32_t)(Celeste::Solid::get_Height() / 2.f), Celeste::Solid::get_CenterLeft(), Microsoft::Xna::Framework::Vector2::get_UnitY() * (Celeste::Solid::get_Height() - 4.f) * 0.5f, 3.1415927f);
    }
    if (flag3)
    {
        Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->ParticlesBG->Emit(MoveBlock::P_Activate, (int32_t)(Celeste::Solid::get_Height() / 2.f), Celeste::Solid::get_CenterRight(), Microsoft::Xna::Framework::Vector2::get_UnitY() * (Celeste::Solid::get_Height() - 4.f) * 0.5f, 0.f);
    }
    if (flag4)
    {
        Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->ParticlesBG->Emit(MoveBlock::P_Activate, (int32_t)(Celeste::Solid::get_Width() / 2.f), Celeste::Solid::get_TopCenter(), Microsoft::Xna::Framework::Vector2::get_UnitX() * (Celeste::Solid::get_Width() - 4.f) * 0.5f, -1.5707964f);
    }
    Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->ParticlesBG->Emit(MoveBlock::P_Activate, (int32_t)(Celeste::Solid::get_Width() / 2.f), Celeste::Solid::get_BottomCenter(), Microsoft::Xna::Framework::Vector2::get_UnitX() * (Celeste::Solid::get_Width() - 4.f) * 0.5f, 1.5707964f);
}

void MoveBlock::BreakParticles()
{
    Microsoft::Xna::Framework::Vector2 center = Celeste::Solid::get_Center();
    int32_t num = 0;
    while ((float)num < Celeste::Solid::get_Width())
    {
        int32_t num2 = 0;
        while ((float)num2 < Celeste::Solid::get_Height())
        {
            Microsoft::Xna::Framework::Vector2 vector = this->Position + Microsoft::Xna::Framework::Vector2((float)(2 + num), (float)(2 + num2));
            Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Particles->Emit(MoveBlock::P_Break, 1, vector, Microsoft::Xna::Framework::Vector2::get_One() * 2.f, Calc::Angle((vector - center)));
            num2 += 4;
        }
        num += 4;
    }
}

void MoveBlock::MoveParticles()
{
    Microsoft::Xna::Framework::Vector2 position;
    Microsoft::Xna::Framework::Vector2 vector;
    float num;
    float num2;
    if (this->direction == Celeste::MoveBlock::Directions::Right)
    {
        position = Celeste::Solid::get_CenterLeft() + Microsoft::Xna::Framework::Vector2::get_UnitX();
        vector = Microsoft::Xna::Framework::Vector2::get_UnitY() * (Celeste::Solid::get_Height() - 4.f);
        num = 3.1415927f;
        num2 = Celeste::Solid::get_Height() / 32.f;
    }
    else if (this->direction == Celeste::MoveBlock::Directions::Left)
    {
        position = Celeste::Solid::get_CenterRight();
        vector = Microsoft::Xna::Framework::Vector2::get_UnitY() * (Celeste::Solid::get_Height() - 4.f);
        num = 0.f;
        num2 = Celeste::Solid::get_Height() / 32.f;
    }
    else if (this->direction == Celeste::MoveBlock::Directions::Down)
    {
        position = Celeste::Solid::get_TopCenter() + Microsoft::Xna::Framework::Vector2::get_UnitY();
        vector = Microsoft::Xna::Framework::Vector2::get_UnitX() * (Celeste::Solid::get_Width() - 4.f);
        num = -1.5707964f;
        num2 = Celeste::Solid::get_Width() / 32.f;
    }
    else
    {
        position = Celeste::Solid::get_BottomCenter();
        vector = Microsoft::Xna::Framework::Vector2::get_UnitX() * (Celeste::Solid::get_Width() - 4.f);
        num = 1.5707964f;
        num2 = Celeste::Solid::get_Width() / 32.f;
    }
    this->particleRemainder += num2;
    int32_t num3 = (int32_t)this->particleRemainder;
    this->particleRemainder -= (float)num3;
    vector *= 0.5f;
    if (num3 > 0)
    {
        Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->ParticlesBG->Emit(MoveBlock::P_Move, num3, position, vector, num);
    }
}

void MoveBlock::ScrapeParticles(Microsoft::Xna::Framework::Vector2 dir)
{
    bool collidable = this->Collidable;
    this->Collidable = false;
    if (dir.X != 0.f)
    {
        float x;
        if (dir.X > 0.f)
        {
            x = Celeste::Solid::get_Right();
        }
        else
        {
            x = Celeste::Solid::get_Left() - 1.f;
        }
        int32_t num = 0;
        while ((float)num < Celeste::Solid::get_Height())
        {
            Microsoft::Xna::Framework::Vector2 vector(x, Celeste::Solid::get_Top() + 4.f + (float)num);
            if (Celeste::Solid::get_Scene()->CollideCheck<System::SharedPtr<Solid> >(vector))
            {
                Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->ParticlesFG->Emit(ZipMover::P_Scrape, vector);
            }
            num += 8;
        }
    }
    else
    {
        float y;
        if (dir.Y > 0.f)
        {
            y = Celeste::Solid::get_Bottom();
        }
        else
        {
            y = Celeste::Solid::get_Top() - 1.f;
        }
        int32_t num2 = 0;
        while ((float)num2 < Celeste::Solid::get_Width())
        {
            Microsoft::Xna::Framework::Vector2 vector2(Celeste::Solid::get_Left() + 4.f + (float)num2, y);
            if (Celeste::Solid::get_Scene()->CollideCheck<System::SharedPtr<Solid> >(vector2))
            {
                Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->ParticlesFG->Emit(ZipMover::P_Scrape, vector2);
            }
            num2 += 8;
        }
    }
    this->Collidable = true;
}

MoveBlock::__StaticConstructor__::__StaticConstructor__()
{
    idleBgFill = Calc::HexToColor(u"474070");
    pressedBgFill = Calc::HexToColor(u"30b335");
    breakingBgFill = Calc::HexToColor(u"cc2541");
}

MoveBlock::~MoveBlock()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void MoveBlock::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Solid::GetSharedMembers(result);
    
    result.Add("Celeste::MoveBlock::direction", this->direction);
    result.Add("Celeste::MoveBlock::startPosition", this->startPosition);
    result.Add("Celeste::MoveBlock::state", this->state);
    result.Add("Celeste::MoveBlock::noSquish", this->noSquish);
    result.Add("Celeste::MoveBlock::body", this->body);
    result.Add("Celeste::MoveBlock::topButton", this->topButton);
    result.Add("Celeste::MoveBlock::leftButton", this->leftButton);
    result.Add("Celeste::MoveBlock::rightButton", this->rightButton);
    result.Add("Celeste::MoveBlock::arrows", this->arrows);
    result.Add("Celeste::MoveBlock::border", this->border);
    result.Add("Celeste::MoveBlock::fillColor", this->fillColor);
    result.Add("Celeste::MoveBlock::moveSfx", this->moveSfx);
}
#endif

} // namespace Celeste
