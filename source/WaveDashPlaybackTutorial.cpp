#include "WaveDashPlaybackTutorial.h"

#include <system/scope_guard.h>
#include <system/random.h>

#include "TrailManager.h"
#include "SpeedRing.h"
#include "SlashFx.h"
#include "PlayerSpriteMode.h"
#include "PlayerSprite.h"
#include "PlayerPlayback.h"
#include "PlayerHair.h"
#include "Player.h"
#include "PlaybackData.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/Pooler.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Calc.h"
#include "Celeste.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3449503469u, ::Celeste::WaveDashPlaybackTutorial, ThisTypeBaseTypesInfo);

System::SharedPtr<PlayerPlayback> WaveDashPlaybackTutorial::get_Playback()
{
    return pr_Playback;
}

void WaveDashPlaybackTutorial::set_Playback(System::SharedPtr<PlayerPlayback> value)
{
    pr_Playback = value;
}

WaveDashPlaybackTutorial::WaveDashPlaybackTutorial(System::String name, Microsoft::Xna::Framework::Vector2 offset, Microsoft::Xna::Framework::Vector2 dashDirection0, Microsoft::Xna::Framework::Vector2 dashDirection1)
    : hasUpdated(false), dashTrailTimer(0), dashTrailCounter(0), dashing(false), firstDash(true), launched(false)
    , launchedDelay(0), launchedTimer(0), tag(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    System::SharedPtr<System::Collections::Generic::List<Player::ChaserState>> timeline = PlaybackData::Tutorials->idx_get(name);
    this->set_Playback(System::MakeObject<PlayerPlayback>(offset, Celeste::PlayerSpriteMode::MadelineNoBackpack, timeline));
    this->tag = Calc::Random->Next();
    this->dashDirection0 = dashDirection0;
    this->dashDirection1 = dashDirection1;
}

void WaveDashPlaybackTutorial::Update()
{
    this->get_Playback()->Update();
    this->get_Playback()->Hair->AfterUpdate();
    if (this->get_Playback()->Sprite->get_CurrentAnimationID() == u"dash" && this->get_Playback()->Sprite->get_CurrentAnimationFrame() == 0)
    {
        if (!this->dashing)
        {
            this->dashing = true;
            Celeste::Celeste::Freeze(0.05f);
            SlashFx::Burst(this->get_Playback()->get_Center(), Calc::Angle((this->firstDash ? this->dashDirection0 : this->dashDirection1)))->set_Tag(this->tag);
            this->dashTrailTimer = 0.1f;
            this->dashTrailCounter = 2;
            this->CreateTrail();
            if (this->firstDash)
            {
                this->launchedDelay = 0.15f;
            }
            this->firstDash = !this->firstDash;
        }
    }
    else
    {
        this->dashing = false;
    }
    if (this->dashTrailTimer > 0.f)
    {
        this->dashTrailTimer -= Engine::get_DeltaTime();
        if (this->dashTrailTimer <= 0.f)
        {
            this->CreateTrail();
            this->dashTrailCounter--;
            if (this->dashTrailCounter > 0)
            {
                this->dashTrailTimer = 0.1f;
            }
        }
    }
    if (this->launchedDelay > 0.f)
    {
        this->launchedDelay -= Engine::get_DeltaTime();
        if (this->launchedDelay <= 0.f)
        {
            this->launched = true;
            this->launchedTimer = 0.f;
        }
    }
    if (this->launched)
    {
        float prevVal = this->launchedTimer;
        this->launchedTimer += Engine::get_DeltaTime();
        if (this->launchedTimer >= 0.5f)
        {
            this->launched = false;
            this->launchedTimer = 0.f;
        }
        else if (Calc::OnInterval(this->launchedTimer, prevVal, 0.15f))
        {
            System::SharedPtr<SpeedRing> speedRing = Engine::get_Pooler()->Create<System::SharedPtr<SpeedRing> >()->Init(this->get_Playback()->get_Center(), Calc::Angle((this->get_Playback()->Position - this->get_Playback()->LastPosition)), Microsoft::Xna::Framework::Color::get_White());
            speedRing->set_Tag(this->tag);
            Engine::get_Scene()->Add(speedRing);
        }
    }
    this->hasUpdated = true;
}

void WaveDashPlaybackTutorial::Render(Microsoft::Xna::Framework::Vector2 position, float scale)
{
    Microsoft::Xna::Framework::Matrix transformMatrix = Microsoft::Xna::Framework::Matrix::CreateScale(4.f) * Microsoft::Xna::Framework::Matrix::CreateTranslation(position.X, position.Y, 0.f);
    Draw::get_SpriteBatch()->End();
    Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend, Microsoft::Xna::Framework::Graphics::SamplerState::PointClamp, nullptr, nullptr, nullptr, transformMatrix);
    
    {
        auto entity_enumerator = (Engine::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<TrailManager::Snapshot> >())->GetEnumerator();
        while (entity_enumerator->MoveNext())
        {
            auto&& entity = entity_enumerator->get_Current();
            
            if (entity->get_Tag() == this->tag)
            {
                entity->Render();
            }
        }
    }
    
    {
        auto entity2_enumerator = (Engine::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<SlashFx> >())->GetEnumerator();
        while (entity2_enumerator->MoveNext())
        {
            auto&& entity2 = entity2_enumerator->get_Current();
            
            if (entity2->get_Tag() == this->tag && entity2->Visible)
            {
                entity2->Render();
            }
        }
    }
    
    {
        auto entity3_enumerator = (Engine::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<SpeedRing> >())->GetEnumerator();
        while (entity3_enumerator->MoveNext())
        {
            auto&& entity3 = entity3_enumerator->get_Current();
            
            if (entity3->get_Tag() == this->tag)
            {
                entity3->Render();
            }
        }
    }
    if (this->get_Playback()->Visible && this->hasUpdated)
    {
        this->get_Playback()->Render();
    }
    if (this->OnRender != nullptr)
    {
        this->OnRender();
    }
    Draw::get_SpriteBatch()->End();
    Draw::get_SpriteBatch()->Begin();
}

void WaveDashPlaybackTutorial::CreateTrail()
{
    TrailManager::Add(this->get_Playback()->Position, this->get_Playback()->Sprite, this->get_Playback()->Hair, this->get_Playback()->Sprite->Scale, Player::UsedHairColor, 0, 1.f, false, false)->set_Tag(this->tag);
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void WaveDashPlaybackTutorial::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::WaveDashPlaybackTutorial::OnRender", this->OnRender);
    result.Add("Celeste::WaveDashPlaybackTutorial::pr_Playback", this->pr_Playback);
    result.Add("Celeste::WaveDashPlaybackTutorial::dashDirection0", this->dashDirection0);
    result.Add("Celeste::WaveDashPlaybackTutorial::dashDirection1", this->dashDirection1);
}
#endif

} // namespace Celeste
