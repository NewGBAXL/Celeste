#include "Lookout.h"

#include <system/scope_guard.h>
#include <system/math.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator_ng.h>
#include <system/action.h>
#include <functional>

#include "VertexLight.h"
#include "TalkComponent.h"
#include "Tags.h"
#include "Solid.h"
#include "SaveData.h"
#include "SandwichLava.h"
#include "PlayerSpriteMode.h"
#include "PlayerSprite.h"
#include "PlayerHair.h"
#include "Player.h"
#include "Monocle/VirtualJoystick.h"
#include "Monocle/VirtualButton.h"
#include "Monocle/Tween.h"
#include "Monocle/Tracker.h"
#include "Monocle/StateMachine.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/SimpleCurve.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Hitbox.h"
#include "Monocle/EntityList.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Collider.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Monocle/Atlas.h"
#include "LookoutBlocker.h"
#include "Level.h"
#include "Input.h"
#include "Holdable.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "FadeWipe.h"
#include "Facings.h"
#include "EntityData.h"
#include "Audio.h"
#include "Assists.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1269320177u, ::Celeste::Lookout::Hud, ThisTypeBaseTypesInfo);

Lookout::Hud::Hud() : TrackMode(false), TrackPercent(0), OnlyY(false), Easer(0), timerUp(0), timerDown(0)
    , timerLeft(0), timerRight(0), multUp(0), multDown(0), multLeft(0), multRight(0), left(0), right(0), up(0)
    , down(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->halfDot = GFX::Gui->idx_get(u"dot")->GetSubtexture(0, 0, 64, 32, nullptr);
    
    Monocle::Entity::AddTag(BitTag::to_Int32(Tags::HUD));
}

void Lookout::Hud::Update()
{
    System::SharedPtr<Level> level = Monocle::Entity::SceneAs<System::SharedPtr<Level> >();
    Microsoft::Xna::Framework::Vector2 position = level->Camera->Position;
    Microsoft::Xna::Framework::Rectangle bounds = level->get_Bounds();
    int32_t num = 320;
    int32_t num2 = 180;
    bool flag = Monocle::Entity::get_Scene()->CollideCheck<System::SharedPtr<LookoutBlocker> >(Microsoft::Xna::Framework::Rectangle((int32_t)(position.X - 8.f), (int32_t)position.Y, num, num2));
    bool flag2 = Monocle::Entity::get_Scene()->CollideCheck<System::SharedPtr<LookoutBlocker> >(Microsoft::Xna::Framework::Rectangle((int32_t)(position.X + 8.f), (int32_t)position.Y, num, num2));
    bool flag3 = (this->TrackMode && this->TrackPercent >= 1.f) || Monocle::Entity::get_Scene()->CollideCheck<System::SharedPtr<LookoutBlocker> >(Microsoft::Xna::Framework::Rectangle((int32_t)position.X, (int32_t)(position.Y - 8.f), num, num2));
    bool flag4 = (this->TrackMode && this->TrackPercent <= 0.f) || Monocle::Entity::get_Scene()->CollideCheck<System::SharedPtr<LookoutBlocker> >(Microsoft::Xna::Framework::Rectangle((int32_t)position.X, (int32_t)(position.Y + 8.f), num, num2));
    this->left = Calc::Approach(this->left, (float)((!flag && position.X > (float)(bounds.get_Left() + 2)) ? 1 : 0), Engine::get_DeltaTime() * 8.f);
    this->right = Calc::Approach(this->right, (float)((!flag2 && position.X + (float)num < (float)(bounds.get_Right() - 2)) ? 1 : 0), Engine::get_DeltaTime() * 8.f);
    this->up = Calc::Approach(this->up, (float)((!flag3 && position.Y > (float)(bounds.get_Top() + 2)) ? 1 : 0), Engine::get_DeltaTime() * 8.f);
    this->down = Calc::Approach(this->down, (float)((!flag4 && position.Y + (float)num2 < (float)(bounds.get_Bottom() - 2)) ? 1 : 0), Engine::get_DeltaTime() * 8.f);
    this->aim = Input::Aim->get_Value();
    if (this->aim.X < 0.f)
    {
        this->multLeft = Calc::Approach(this->multLeft, 0.f, Engine::get_DeltaTime() * 2.f);
        this->timerLeft += Engine::get_DeltaTime() * 12.f;
    }
    else
    {
        this->multLeft = Calc::Approach(this->multLeft, 1.f, Engine::get_DeltaTime() * 2.f);
        this->timerLeft += Engine::get_DeltaTime() * 6.f;
    }
    if (this->aim.X > 0.f)
    {
        this->multRight = Calc::Approach(this->multRight, 0.f, Engine::get_DeltaTime() * 2.f);
        this->timerRight += Engine::get_DeltaTime() * 12.f;
    }
    else
    {
        this->multRight = Calc::Approach(this->multRight, 1.f, Engine::get_DeltaTime() * 2.f);
        this->timerRight += Engine::get_DeltaTime() * 6.f;
    }
    if (this->aim.Y < 0.f)
    {
        this->multUp = Calc::Approach(this->multUp, 0.f, Engine::get_DeltaTime() * 2.f);
        this->timerUp += Engine::get_DeltaTime() * 12.f;
    }
    else
    {
        this->multUp = Calc::Approach(this->multUp, 1.f, Engine::get_DeltaTime() * 2.f);
        this->timerUp += Engine::get_DeltaTime() * 6.f;
    }
    if (this->aim.Y > 0.f)
    {
        this->multDown = Calc::Approach(this->multDown, 0.f, Engine::get_DeltaTime() * 2.f);
        this->timerDown += Engine::get_DeltaTime() * 12.f;
    }
    else
    {
        this->multDown = Calc::Approach(this->multDown, 1.f, Engine::get_DeltaTime() * 2.f);
        this->timerDown += Engine::get_DeltaTime() * 6.f;
    }
    Monocle::Entity::Update();
}

void Lookout::Hud::Render()
{
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
    float num = Ease::CubeInOut(this->Easer);
    Microsoft::Xna::Framework::Color color = Microsoft::Xna::Framework::Color::get_White() * num;
    int32_t num2 = (int32_t)(80.f * num);
    int32_t num3 = (int32_t)(80.f * num * 0.5625f);
    int32_t num4 = 8;
    if (level->get_FrozenOrPaused() || level->RetryPlayerCorpse != nullptr)
    {
        color *= 0.25f;
    }
    Draw::Rect((float)num2, (float)num3, (float)(1920 - num2 * 2 - num4), (float)num4, color);
    Draw::Rect((float)num2, (float)(num3 + num4), (float)(num4 + 2), (float)(1080 - num3 * 2 - num4), color);
    Draw::Rect((float)(1920 - num2 - num4 - 2), (float)num3, (float)(num4 + 2), (float)(1080 - num3 * 2 - num4), color);
    Draw::Rect((float)(num2 + num4), (float)(1080 - num3 - num4), (float)(1920 - num2 * 2 - num4), (float)num4, color);
    if (level->get_FrozenOrPaused() || level->RetryPlayerCorpse != nullptr)
    {
        return;
    }
    System::SharedPtr<MTexture> mtexture = GFX::Gui->idx_get(u"towerarrow");
    float y = (float)num3 * this->up - (float)(System::Math::Sin((double)this->timerUp) * 18.0 * (double)Microsoft::Xna::Framework::MathHelper::Lerp(0.5f, 1.f, this->multUp)) - (1.f - this->multUp) * 12.f;
    mtexture->DrawCentered(Microsoft::Xna::Framework::Vector2(960.f, y), color * this->up, 1.f, 1.5707964f);
    float y2 = 1080.f - (float)num3 * this->down + (float)(System::Math::Sin((double)this->timerDown) * 18.0 * (double)Microsoft::Xna::Framework::MathHelper::Lerp(0.5f, 1.f, this->multDown)) + (1.f - this->multDown) * 12.f;
    mtexture->DrawCentered(Microsoft::Xna::Framework::Vector2(960.f, y2), color * this->down, 1.f, 4.712389f);
    if (!this->TrackMode && !this->OnlyY)
    {
        float num5 = this->left;
        float num6 = this->multLeft;
        float num7 = this->timerLeft;
        float num8 = this->right;
        float num9 = this->multRight;
        float num10 = this->timerRight;
        if (SaveData::Instance != nullptr && SaveData::Instance->Assists.MirrorMode)
        {
            num5 = this->right;
            num6 = this->multRight;
            num7 = this->timerRight;
            num8 = this->left;
            num9 = this->multLeft;
            num10 = this->timerLeft;
        }
        float x = (float)num2 * num5 - (float)(System::Math::Sin((double)num7) * 18.0 * (double)Microsoft::Xna::Framework::MathHelper::Lerp(0.5f, 1.f, num6)) - (1.f - num6) * 12.f;
        mtexture->DrawCentered(Microsoft::Xna::Framework::Vector2(x, 540.f), color * num5);
        float x2 = 1920.f - (float)num2 * num8 + (float)(System::Math::Sin((double)num10) * 18.0 * (double)Microsoft::Xna::Framework::MathHelper::Lerp(0.5f, 1.f, num9)) + (1.f - num9) * 12.f;
        mtexture->DrawCentered(Microsoft::Xna::Framework::Vector2(x2, 540.f), color * num8, 1.f, 3.1415927f);
        return;
    }
    if (this->TrackMode)
    {
        int32_t num11 = 1080 - num3 * 2 - 128 - 64;
        int32_t num12 = 1920 - num2 - 64;
        float num13 = (float)(1080 - num11) / 2.f + 32.f;
        Draw::Rect((float)(num12 - 7), num13 + 7.f, 14.f, (float)(num11 - 14), Microsoft::Xna::Framework::Color::get_Black() * num);
        this->halfDot->DrawJustified(Microsoft::Xna::Framework::Vector2((float)num12, num13 + 7.f), Microsoft::Xna::Framework::Vector2(0.5f, 1.f), Microsoft::Xna::Framework::Color::get_Black() * num);
        this->halfDot->DrawJustified(Microsoft::Xna::Framework::Vector2((float)num12, num13 + (float)num11 - 7.f), Microsoft::Xna::Framework::Vector2(0.5f, 1.f), Microsoft::Xna::Framework::Color::get_Black() * num, Microsoft::Xna::Framework::Vector2(1.f, -1.f));
        GFX::Gui->idx_get(u"lookout/cursor")->DrawCentered(Microsoft::Xna::Framework::Vector2((float)num12, num13 + (1.f - this->TrackPercent) * (float)num11), Microsoft::Xna::Framework::Color::get_White() * num, 1.f);
        GFX::Gui->idx_get(u"lookout/summit")->DrawCentered(Microsoft::Xna::Framework::Vector2((float)num12, num13 - 64.f), Microsoft::Xna::Framework::Color::get_White() * num, 0.65f);
    }
}

Lookout::Hud::~Hud()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Lookout::Hud::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::Lookout::Hud::aim", this->aim);
    result.Add("Celeste::Lookout::Hud::halfDot", this->halfDot);
}
#endif


RTTI_INFO_IMPL_HASH(1563879558u, ::Celeste::Lookout, ThisTypeBaseTypesInfo);

void Lookout::_anonymous_method_0(System::SharedPtr<Lookout> self, System::String s)
{
    if ((s == u"idle" || s == u"badeline_idle" || s == u"nobackpack_idle") && this->sprite->get_CurrentAnimationFrame() == this->sprite->get_CurrentAnimationTotalFrames() - 1)
    {
        this->lightTween->Start();
    }
}

Lookout::Lookout(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Entity(data->Position + offset), interacting(false), onlyY(false), node(0), nodePercent(0), summit(false)
    , animPrefix(u"")
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Depth(-8500);
    Monocle::Entity::Add(this->talk = System::MakeObject<TalkComponent>(Microsoft::Xna::Framework::Rectangle(-24, -8, 48, 8), Microsoft::Xna::Framework::Vector2(-0.5f, -20.f), static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&Lookout::Interact, this)), nullptr));
    this->talk->PlayerMustBeFacing = false;
    this->summit = data->Bool(u"summit", false);
    this->onlyY = data->Bool(u"onlyY", false);
    Monocle::Entity::set_Collider(System::MakeObject<Hitbox>(4.f, 4.f, -2.f, -4.f));
    System::SharedPtr<VertexLight> vertexLight = System::MakeObject<VertexLight>(Microsoft::Xna::Framework::Vector2(-1.f, -11.f), Microsoft::Xna::Framework::Color::get_White(), 0.8f, 16, 24);
    Monocle::Entity::Add(vertexLight);
    this->lightTween = vertexLight->CreatePulseTween();
    Monocle::Entity::Add(this->lightTween);
    Monocle::Entity::Add(this->sprite = GFX::SpriteBank->Create(u"lookout"));
    this->sprite->OnFrameChange = std::bind(&Lookout::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1);
    System::ArrayPtr<Microsoft::Xna::Framework::Vector2> array = data->NodesOffset(offset);
    if (array != nullptr && array->get_Length() != 0)
    {
        this->nodes = System::MakeObject<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>>(array);
    }
}

void Lookout::Removed(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Removed(scene);
    if (this->interacting)
    {
        System::SharedPtr<Player> entity = scene->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        if (entity != nullptr)
        {
            entity->StateMachine->set_State(0);
        }
    }
}

void Lookout::Interact(System::SharedPtr<Player> player)
{
    if (player->DefaultSpriteMode == Celeste::PlayerSpriteMode::MadelineAsBadeline || SaveData::Instance->Assists.PlayAsBadeline)
    {
        this->animPrefix = u"badeline_";
    }
    else if (player->DefaultSpriteMode == Celeste::PlayerSpriteMode::MadelineNoBackpack)
    {
        this->animPrefix = u"nobackpack_";
    }
    else
    {
        this->animPrefix = u"";
    }
    Monocle::Entity::Add([&]{ auto tmp_0 = System::MakeObject<Coroutine>(this->LookRoutine(player), true); tmp_0->RemoveOnComplete = true; return tmp_0; }());
    this->interacting = true;
}

void Lookout::StopInteracting()
{
    this->interacting = false;
    this->sprite->Play(this->animPrefix + u"idle", false, false);
}

void Lookout::Update()
{
    Monocle::Entity::Update();
    System::SharedPtr<Player> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (entity != nullptr)
    {
        this->sprite->Active = (this->interacting || entity->StateMachine->get_State() != 11);
        if (!this->sprite->Active)
        {
            this->sprite->SetAnimationFrame(0);
        }
    }
    if (this->talk != nullptr && Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >())
    {
        Monocle::Entity::Remove(this->talk);
        this->talk.reset();
    }
}

System::SharedPtr<System::Collections::IEnumerator> Lookout::LookRoutine(System::SharedPtr<Player> player)
{
    System::SharedPtr<Level> level = Monocle::Entity::SceneAs<System::SharedPtr<Level> >();
    System::SharedPtr<SandwichLava> sandwichLava = Monocle::Entity::get_Scene()->get_Entities()->FindFirst<System::SharedPtr<SandwichLava> >();
    if (sandwichLava != nullptr)
    {
        sandwichLava->Waiting = true;
    }
    if (player->get_Holding() != nullptr)
    {
        player->Drop();
    }
    player->StateMachine->set_State(11);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return player.DummyWalkToExact ((int)base.X, false, 1f, true);
    
    if (System::Math::Abs(Monocle::Entity::get_X() - player->get_X()) > 4.f || player->get_Dead() || !player->OnGround(1))
    {
        if (!player->get_Dead())
        {
            player->StateMachine->set_State(0);
        }
        // CSPORTCPP: Unsupported statement type YieldBreakStatement
        //yield break;
        
    }
    Audio::Play(u"event:/game/general/lookout_use", this->Position);
    if (player->Facing == Celeste::Facings::Right)
    {
        this->sprite->Play(this->animPrefix + u"lookRight", false, false);
    }
    else
    {
        this->sprite->Play(this->animPrefix + u"lookLeft", false, false);
    }
    player->Sprite->Visible = (player->Hair->Visible = false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    Monocle::Entity::get_Scene()->Add(this->hud = System::MakeObject<Lookout::Hud>());
    this->hud->TrackMode = (this->nodes != nullptr);
    this->hud->OnlyY = this->onlyY;
    this->nodePercent = 0.f;
    this->node = 0;
    Audio::Play(u"event:/ui/game/lookout_on");
    while ((this->hud->Easer = Calc::Approach(this->hud->Easer, 1.f, Engine::get_DeltaTime() * 3.f)) < 1.f)
    {
        level->ScreenPadding = (float)((int32_t)(Ease::CubeInOut(this->hud->Easer) * 16.f));
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    float accel = 800.f;
    float maxspd = 240.f;
    Microsoft::Xna::Framework::Vector2 cam = level->Camera->Position;
    Microsoft::Xna::Framework::Vector2 speed = Microsoft::Xna::Framework::Vector2::get_Zero();
    Microsoft::Xna::Framework::Vector2 lastDir = Microsoft::Xna::Framework::Vector2::get_Zero();
    Microsoft::Xna::Framework::Vector2 camStart = level->Camera->Position;
    Microsoft::Xna::Framework::Vector2 camStartCenter = camStart + Microsoft::Xna::Framework::Vector2(160.f, 90.f);
    while (!Input::MenuCancel->get_Pressed() && !Input::MenuConfirm->get_Pressed() && !Input::Dash->get_Pressed() && !Input::Jump->get_Pressed() && this->interacting)
    {
        Microsoft::Xna::Framework::Vector2 value = Input::Aim->get_Value();
        if (this->onlyY)
        {
            value.X = 0.f;
        }
        if (System::Math::Sign(value.X) != System::Math::Sign(lastDir.X) || System::Math::Sign(value.Y) != System::Math::Sign(lastDir.Y))
        {
            Audio::Play(u"event:/game/general/lookout_move", this->Position);
        }
        lastDir = value;
        if (this->sprite->get_CurrentAnimationID() != u"lookLeft" && this->sprite->get_CurrentAnimationID() != u"lookRight")
        {
            if (value.X == 0.f)
            {
                if (value.Y == 0.f)
                {
                    this->sprite->Play(this->animPrefix + u"looking", false, false);
                }
                else if (value.Y > 0.f)
                {
                    this->sprite->Play(this->animPrefix + u"lookingDown", false, false);
                }
                else
                {
                    this->sprite->Play(this->animPrefix + u"lookingUp", false, false);
                }
            }
            else if (value.X > 0.f)
            {
                if (value.Y == 0.f)
                {
                    this->sprite->Play(this->animPrefix + u"lookingRight", false, false);
                }
                else if (value.Y > 0.f)
                {
                    this->sprite->Play(this->animPrefix + u"lookingDownRight", false, false);
                }
                else
                {
                    this->sprite->Play(this->animPrefix + u"lookingUpRight", false, false);
                }
            }
            else if (value.X < 0.f)
            {
                if (value.Y == 0.f)
                {
                    this->sprite->Play(this->animPrefix + u"lookingLeft", false, false);
                }
                else if (value.Y > 0.f)
                {
                    this->sprite->Play(this->animPrefix + u"lookingDownLeft", false, false);
                }
                else
                {
                    this->sprite->Play(this->animPrefix + u"lookingUpLeft", false, false);
                }
            }
        }
        if (this->nodes == nullptr)
        {
            speed += accel * value * Engine::get_DeltaTime();
            if (value.X == 0.f)
            {
                speed.X = Calc::Approach(speed.X, 0.f, accel * 2.f * Engine::get_DeltaTime());
            }
            if (value.Y == 0.f)
            {
                speed.Y = Calc::Approach(speed.Y, 0.f, accel * 2.f * Engine::get_DeltaTime());
            }
            if (speed.Length() > maxspd)
            {
                speed = Calc::SafeNormalize(speed, maxspd);
            }
            Microsoft::Xna::Framework::Vector2 vector = cam;
            System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> entities = Monocle::Entity::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<LookoutBlocker> >();
            cam.X += speed.X * Engine::get_DeltaTime();
            if (cam.X < (float)level->get_Bounds().get_Left() || cam.X + 320.f > (float)level->get_Bounds().get_Right())
            {
                speed.X = 0.f;
            }
            cam.X = Calc::Clamp(cam.X, (float)level->get_Bounds().get_Left(), (float)(level->get_Bounds().get_Right() - 320));
            
            {
                auto entity_enumerator = (entities)->GetEnumerator();
                while (entity_enumerator->MoveNext())
                {
                    auto&& entity = entity_enumerator->get_Current();
                    
                    if (cam.X + 320.f > entity->get_Left() && cam.Y + 180.f > entity->get_Top() && cam.X < entity->get_Right() && cam.Y < entity->get_Bottom())
                    {
                        cam.X = vector.X;
                        speed.X = 0.f;
                    }
                }
            }
            cam.Y += speed.Y * Engine::get_DeltaTime();
            if (cam.Y < (float)level->get_Bounds().get_Top() || cam.Y + 180.f > (float)level->get_Bounds().get_Bottom())
            {
                speed.Y = 0.f;
            }
            cam.Y = Calc::Clamp(cam.Y, (float)level->get_Bounds().get_Top(), (float)(level->get_Bounds().get_Bottom() - 180));
            
            {
                auto entity2_enumerator = (entities)->GetEnumerator();
                while (entity2_enumerator->MoveNext())
                {
                    auto&& entity2 = entity2_enumerator->get_Current();
                    
                    if (cam.X + 320.f > entity2->get_Left() && cam.Y + 180.f > entity2->get_Top() && cam.X < entity2->get_Right() && cam.Y < entity2->get_Bottom())
                    {
                        cam.Y = vector.Y;
                        speed.Y = 0.f;
                    }
                }
            }
            level->Camera->Position = cam;
        }
        else
        {
            Microsoft::Xna::Framework::Vector2 vector2 = (this->node <= 0) ? camStartCenter : this->nodes->idx_get(this->node - 1);
            Microsoft::Xna::Framework::Vector2 vector3 = this->nodes->idx_get(this->node);
            float num = (vector2 - vector3).Length();
            Calc::SafeNormalize((vector3 - vector2));
            if (this->nodePercent < 0.25f && this->node > 0)
            {
                Microsoft::Xna::Framework::Vector2 begin = Microsoft::Xna::Framework::Vector2::Lerp((this->node <= 1) ? camStartCenter : this->nodes->idx_get(this->node - 2), vector2, 0.75f);
                Microsoft::Xna::Framework::Vector2 end = Microsoft::Xna::Framework::Vector2::Lerp(vector2, vector3, 0.25f);
                SimpleCurve simpleCurve(begin, end, vector2);
                level->Camera->Position = simpleCurve.GetPoint(0.5f + this->nodePercent / 0.25f * 0.5f);
            }
            else if (this->nodePercent > 0.75f && this->node < this->nodes->get_Count() - 1)
            {
                Microsoft::Xna::Framework::Vector2 value2 = this->nodes->idx_get(this->node + 1);
                Microsoft::Xna::Framework::Vector2 begin2 = Microsoft::Xna::Framework::Vector2::Lerp(vector2, vector3, 0.75f);
                Microsoft::Xna::Framework::Vector2 end2 = Microsoft::Xna::Framework::Vector2::Lerp(vector3, value2, 0.25f);
                SimpleCurve simpleCurve2(begin2, end2, vector3);
                level->Camera->Position = simpleCurve2.GetPoint((this->nodePercent - 0.75f) / 0.25f * 0.5f);
            }
            else
            {
                level->Camera->Position = Microsoft::Xna::Framework::Vector2::Lerp(vector2, vector3, this->nodePercent);
            }
            level->Camera->Position += Microsoft::Xna::Framework::Vector2(-160.f, -90.f);
            this->nodePercent -= value.Y * (maxspd / num) * Engine::get_DeltaTime();
            if (this->nodePercent < 0.f)
            {
                if (this->node > 0)
                {
                    this->node--;
                    this->nodePercent = 1.f;
                }
                else
                {
                    this->nodePercent = 0.f;
                }
            }
            else if (this->nodePercent > 1.f)
            {
                if (this->node < this->nodes->get_Count() - 1)
                {
                    this->node++;
                    this->nodePercent = 0.f;
                }
                else
                {
                    this->nodePercent = 1.f;
                    if (this->summit)
                    {
                        break;
                    }
                }
            }
            float num2 = 0.f;
            float num3 = 0.f;
            for (int32_t i = 0; i < this->nodes->get_Count(); i++)
            {
                float num4 = (((i == 0) ? camStartCenter : this->nodes->idx_get(i - 1)) - this->nodes->idx_get(i)).Length();
                num3 += num4;
                if (i < this->node)
                {
                    num2 += num4;
                }
                else if (i == this->node)
                {
                    num2 += num4 * this->nodePercent;
                }
            }
            this->hud->TrackPercent = num2 / num3;
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    player->Sprite->Visible = (player->Hair->Visible = true);
    this->sprite->Play(this->animPrefix + u"idle", false, false);
    Audio::Play(u"event:/ui/game/lookout_off");
    while ((this->hud->Easer = Calc::Approach(this->hud->Easer, 0.f, Engine::get_DeltaTime() * 3.f)) > 0.f)
    {
        level->ScreenPadding = (float)((int32_t)(Ease::CubeInOut(this->hud->Easer) * 16.f));
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    bool atSummitTop = this->summit && this->node >= this->nodes->get_Count() - 1 && this->nodePercent >= 0.95f;
    if (atSummitTop)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.5f;
        
        float duration = 3.f;
        float approach = 0.f;
        System::SharedPtr<Coroutine> component = System::MakeObject<Coroutine>(level->ZoomTo(Microsoft::Xna::Framework::Vector2(160.f, 90.f), 2.f, duration), true);
        Monocle::Entity::Add(component);
        while (!Input::MenuCancel->get_Pressed() && !Input::MenuConfirm->get_Pressed() && !Input::Dash->get_Pressed() && !Input::Jump->get_Pressed() && this->interacting)
        {
            approach = Calc::Approach(approach, 1.f, Engine::get_DeltaTime() / duration);
            Audio::SetMusicParam(u"escape", approach);
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
    }
    if ((camStart - level->Camera->Position).Length() > 600.f)
    {
        Microsoft::Xna::Framework::Vector2 was = level->Camera->Position;
        Microsoft::Xna::Framework::Vector2 direction = Calc::SafeNormalize((was - camStart));
        float approach = atSummitTop ? 1.f : 0.5f;
        System::MakeObject<FadeWipe>(Monocle::Entity::get_Scene(), false, static_cast<System::Action<>>(nullptr))->Duration = approach;
        for (float duration = 0.f; duration < 1.f; duration += Engine::get_DeltaTime() / approach)
        {
            level->Camera->Position = was - direction * Microsoft::Xna::Framework::MathHelper::Lerp(0.f, 64.f, Ease::CubeIn(duration));
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
        level->Camera->Position = camStart + direction * 32.f;
        System::MakeObject<FadeWipe>(Monocle::Entity::get_Scene(), true, static_cast<System::Action<>>(nullptr));
        was = System::Default<Microsoft::Xna::Framework::Vector2>();
        direction = System::Default<Microsoft::Xna::Framework::Vector2>();
    }
    Audio::SetMusicParam(u"escape", 0.f);
    level->ScreenPadding = 0.f;
    level->ZoomSnap(Microsoft::Xna::Framework::Vector2::get_Zero(), 1.f);
    Monocle::Entity::get_Scene()->Remove(this->hud);
    this->interacting = false;
    player->StateMachine->set_State(0);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

Lookout::~Lookout()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Lookout::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::Lookout::talk", this->talk);
    result.Add("Celeste::Lookout::hud", this->hud);
    result.Add("Celeste::Lookout::sprite", this->sprite);
    result.Add("Celeste::Lookout::lightTween", this->lightTween);
    result.Add("Celeste::Lookout::nodes", this->nodes);
}
#endif

} // namespace Celeste
