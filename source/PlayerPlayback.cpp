#include "PlayerPlayback.h"

#include <system/scope_guard.h>
#include <system/primitive_types.h>

#include "TrailManager.h"
#include "Solid.h"
#include "PlayerSpriteMode.h"
#include "PlayerSprite.h"
#include "PlayerHair.h"
#include "PlaybackData.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Engine.h"
#include "Monocle/Collider.h"
#include "FMOD/Studio/EventInstance.h"
#include "Facings.h"
#include "EntityData.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(354353093u, ::Celeste::PlayerPlayback, ThisTypeBaseTypesInfo);

Microsoft::Xna::Framework::Vector2 PlayerPlayback::get_DashDirection()
{
    return pr_DashDirection;
}

void PlayerPlayback::set_DashDirection(Microsoft::Xna::Framework::Vector2 value)
{
    pr_DashDirection = value;
}

float PlayerPlayback::get_Time()
{
    return this->time;
}

int32_t PlayerPlayback::get_FrameIndex()
{
    return this->index;
}

int32_t PlayerPlayback::get_FrameCount()
{
    return this->Timeline->get_Count();
}

PlayerPlayback::PlayerPlayback(System::SharedPtr<EntityData> e, Microsoft::Xna::Framework::Vector2 offset)
    : PlayerPlayback(e->Position + offset, Celeste::PlayerSpriteMode::Playback, PlaybackData::Tutorials->idx_get(e->Attr(u"tutorial", u"")))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    if (e->Nodes != nullptr && e->Nodes->get_Length() != 0)
    {
        this->rangeMinX = Monocle::Entity::get_X();
        this->rangeMaxX = Monocle::Entity::get_X();
        
        {
            for (Microsoft::Xna::Framework::Vector2 vector : e->NodesOffset(offset))
            {
                this->rangeMinX = System::Math::Min(this->rangeMinX, vector.X);
                this->rangeMaxX = System::Math::Max(this->rangeMaxX, vector.X);
            }
            
        }
    }
    this->startDelay = 1.f;
}

PlayerPlayback::PlayerPlayback(Microsoft::Xna::Framework::Vector2 start, PlayerSpriteMode sprite, System::SharedPtr<System::Collections::Generic::List<Player::ChaserState>> timeline)
    : TrimStart(0), TrimEnd(0), Duration(0), time(0), index(0), loopDelay(0), startDelay(0)
    , rangeMinX(std::numeric_limits<float>::lowest()), rangeMaxX(std::numeric_limits<float>::max()), ShowTrail(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->start = start;
    Monocle::Entity::set_Collider(System::MakeObject<Hitbox>(8.f, 11.f, -4.f, -11.f));
    this->Timeline = timeline;
    this->Position = start;
    this->time = 0.f;
    this->index = 0;
    this->Duration = timeline->idx_get(timeline->get_Count() - 1).TimeStamp;
    this->TrimStart = 0.f;
    this->TrimEnd = this->Duration;
    this->Sprite = System::MakeObject<PlayerSprite>(sprite);
    Monocle::Entity::Add(this->Hair = System::MakeObject<PlayerHair>(this->Sprite));
    Monocle::Entity::Add(this->Sprite);
    Monocle::Entity::set_Collider(System::MakeObject<Hitbox>(8.f, 4.f, -4.f, -4.f));
    if (sprite == Celeste::PlayerSpriteMode::Playback)
    {
        this->ShowTrail = true;
    }
    Monocle::Entity::set_Depth(9008);
    this->SetFrame(0);
    for (int32_t i = 0; i < 10; i++)
    {
        this->Hair->AfterUpdate();
    }
    this->Visible = false;
    this->index = this->Timeline->get_Count();
}

void PlayerPlayback::Restart()
{
    Audio::Play(u"event:/new_content/char/tutorial_ghost/appear", this->Position);
    this->Visible = true;
    this->time = this->TrimStart;
    this->index = 0;
    this->loopDelay = 0.25f;
    while (this->time > this->Timeline->idx_get(this->index).TimeStamp)
    {
        this->index++;
    }
    this->SetFrame(this->index);
}

void PlayerPlayback::SetFrame(int32_t index)
{
    Player::ChaserState chaserState = this->Timeline->idx_get(index);
    System::String currentAnimationID = this->Sprite->get_CurrentAnimationID();
    bool flag = Monocle::Entity::get_Scene() != nullptr && Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >(this->Position + Microsoft::Xna::Framework::Vector2(0.f, 1.f));
    Microsoft::Xna::Framework::Vector2 dashDirection = this->get_DashDirection();
    this->Position = this->start + chaserState.Position;
    if (chaserState.Animation != this->Sprite->get_CurrentAnimationID() && chaserState.Animation != nullptr && this->Sprite->Has(chaserState.Animation))
    {
        this->Sprite->Play(chaserState.Animation, true, false);
    }
    this->Sprite->Scale = chaserState.Scale;
    if (this->Sprite->Scale.X != 0.f)
    {
        this->Hair->Facing = (Facings)System::Math::Sign(this->Sprite->Scale.X);
    }
    this->Hair->Color = chaserState.HairColor;
    if (this->Sprite->get_Mode() == Celeste::PlayerSpriteMode::Playback)
    {
        this->Sprite->Color = this->Hair->Color;
    }
    this->set_DashDirection(chaserState.DashDirection);
    if (Monocle::Entity::get_Scene() != nullptr)
    {
        if (!flag && Monocle::Entity::get_Scene() != nullptr && Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >(this->Position + Microsoft::Xna::Framework::Vector2(0.f, 1.f)))
        {
            Audio::Play(u"event:/new_content/char/tutorial_ghost/land", this->Position);
        }
        if (currentAnimationID != this->Sprite->get_CurrentAnimationID())
        {
            System::String currentAnimationID2 = this->Sprite->get_CurrentAnimationID();
            int32_t currentAnimationFrame = this->Sprite->get_CurrentAnimationFrame();
            if (currentAnimationID2 == u"jumpFast" || currentAnimationID2 == u"jumpSlow")
            {
                Audio::Play(u"event:/new_content/char/tutorial_ghost/jump", this->Position);
                return;
            }
            if (currentAnimationID2 == u"dreamDashIn")
            {
                Audio::Play(u"event:/new_content/char/tutorial_ghost/dreamblock_sequence", this->Position);
                return;
            }
            if (currentAnimationID2 == u"dash")
            {
                if (this->get_DashDirection().Y != 0.f)
                {
                    Audio::Play(u"event:/new_content/char/tutorial_ghost/jump_super", this->Position);
                    return;
                }
                if (chaserState.Scale.X > 0.f)
                {
                    Audio::Play(u"event:/new_content/char/tutorial_ghost/dash_red_right", this->Position);
                    return;
                }
                Audio::Play(u"event:/new_content/char/tutorial_ghost/dash_red_left", this->Position);
                return;
            }
            else
            {
                if (currentAnimationID2 == u"climbUp" || currentAnimationID2 == u"climbDown" || currentAnimationID2 == u"wallslide")
                {
                    Audio::Play(u"event:/new_content/char/tutorial_ghost/grab", this->Position);
                    return;
                }
                if ((System::ObjectExt::Equals(currentAnimationID2, u"runSlow_carry") && (currentAnimationFrame == 0 || currentAnimationFrame == 6)) || (System::ObjectExt::Equals(currentAnimationID2, u"runFast") && (currentAnimationFrame == 0 || currentAnimationFrame == 6)) || (System::ObjectExt::Equals(currentAnimationID2, u"runSlow") && (currentAnimationFrame == 0 || currentAnimationFrame == 6)) || (System::ObjectExt::Equals(currentAnimationID2, u"walk") && (currentAnimationFrame == 0 || currentAnimationFrame == 6)) || (System::ObjectExt::Equals(currentAnimationID2, u"runStumble") && currentAnimationFrame == 6) || (System::ObjectExt::Equals(currentAnimationID2, u"flip") && currentAnimationFrame == 4) || (System::ObjectExt::Equals(currentAnimationID2, u"runWind") && (currentAnimationFrame == 0 || currentAnimationFrame == 6)) || (System::ObjectExt::Equals(currentAnimationID2, u"idleC") && this->Sprite->get_Mode() == Celeste::PlayerSpriteMode::MadelineNoBackpack && (currentAnimationFrame == 3 || currentAnimationFrame == 6 || currentAnimationFrame == 8 || currentAnimationFrame == 11)) || (System::ObjectExt::Equals(currentAnimationID2, u"carryTheoWalk") && (currentAnimationFrame == 0 || currentAnimationFrame == 6)) || (System::ObjectExt::Equals(currentAnimationID2, u"push") && (currentAnimationFrame == 8 || currentAnimationFrame == 15)))
                {
                    Audio::Play(u"event:/new_content/char/tutorial_ghost/footstep", this->Position);
                }
            }
        }
    }
}

void PlayerPlayback::Update()
{
    if (this->startDelay > 0.f)
    {
        this->startDelay -= Engine::get_DeltaTime();
    }
    this->LastPosition = this->Position;
    Monocle::Entity::Update();
    if (this->index >= this->Timeline->get_Count() - 1 || this->get_Time() >= this->TrimEnd)
    {
        if (this->Visible)
        {
            Audio::Play(u"event:/new_content/char/tutorial_ghost/disappear", this->Position);
        }
        this->Visible = false;
        this->Position = this->start;
        this->loopDelay -= Engine::get_DeltaTime();
        if (this->loopDelay <= 0.f)
        {
            System::SharedPtr<Player> player = (Monocle::Entity::get_Scene() == nullptr) ? nullptr : Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
            if (player == nullptr || (player->get_X() > this->rangeMinX && player->get_X() < this->rangeMaxX))
            {
                this->Restart();
            }
        }
    }
    else if (this->startDelay <= 0.f)
    {
        this->SetFrame(this->index);
        this->time += Engine::get_DeltaTime();
        while (this->index < this->Timeline->get_Count() - 1 && this->time >= this->Timeline->idx_get(this->index + 1).TimeStamp)
        {
            this->index++;
        }
    }
    if (this->Visible && this->ShowTrail && Monocle::Entity::get_Scene() != nullptr && Monocle::Entity::get_Scene()->OnInterval(0.1f))
    {
        TrailManager::Add(this->Position, this->Sprite, this->Hair, this->Sprite->Scale, this->Hair->Color, Monocle::Entity::get_Depth() + 1, 1.f, false, false);
    }
}

PlayerPlayback::~PlayerPlayback()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void PlayerPlayback::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::PlayerPlayback::LastPosition", this->LastPosition);
    result.Add("Celeste::PlayerPlayback::Timeline", this->Timeline);
    result.Add("Celeste::PlayerPlayback::Sprite", this->Sprite);
    result.Add("Celeste::PlayerPlayback::Hair", this->Hair);
    result.Add("Celeste::PlayerPlayback::pr_DashDirection", this->pr_DashDirection);
    result.Add("Celeste::PlayerPlayback::start", this->start);
}
#endif

} // namespace Celeste
