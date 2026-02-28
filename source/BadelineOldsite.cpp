#include "BadelineOldsite.h"

#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/math.h>
#include <system/details/lambda_capture_holder.h>
#include <system/collections/list.h>
#include <system/collections/keyvalue_pair.h>
#include <system/collections/ienumerator_ng.h>
#include <system/collections/ienumerator.h>
#include <system/collections/dictionary.h>
#include <system/action.h>
#include <functional>

#include "TrailManager.h"
#include "SoundSource.h"
#include "Solid.h"
#include "Session.h"
#include "PlayerSpriteMode.h"
#include "PlayerSprite.h"
#include "PlayerHair.h"
#include "PlayerDeadBody.h"
#include "PlayerCollider.h"
#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Collider.h"
#include "Monocle/Calc.h"
#include "LightOcclude.h"
#include "Level.h"
#include "FMOD/Studio/EventInstance.h"
#include "Facings.h"
#include "EntityData.h"
#include "CS02_BadelineIntro.h"
#include "AudioTrackState.h"
#include "AudioState.h"
#include "Audio.h"
#include "AreaMode.h"
#include "AreaKey.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3055429329u, ::Celeste::BadelineOldsite, ThisTypeBaseTypesInfo);

System::SharedPtr<Monocle::ParticleType> BadelineOldsite::P_Vanish;
Microsoft::Xna::Framework::Color BadelineOldsite::HairColor;

BadelineOldsite::__StaticConstructor__ BadelineOldsite::s_constructor__;

BadelineOldsite::BadelineOldsite(Microsoft::Xna::Framework::Vector2 position, int32_t index) : Entity(position)
    , Hovering(false), ignorePlayerAnim(false), index(0), following(false), followBehindTime(0)
    , followBehindIndexDelay(0), hoveringTimer(0)
    , loopingSounds(System::MakeObject<System::Collections::Generic::Dictionary<System::String, System::SharedPtr<SoundSource>>>())
    , inactiveLoopingSounds(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<SoundSource>>>())
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->index = index;
    Monocle::Entity::set_Depth(-1);
    Monocle::Entity::set_Collider(System::MakeObject<Hitbox>(6.f, 6.f, -3.f, -7.f));
    this->Collidable = false;
    this->Sprite = System::MakeObject<PlayerSprite>(Celeste::PlayerSpriteMode::Badeline);
    this->Sprite->Play(u"fallSlow", true, false);
    this->Hair = System::MakeObject<PlayerHair>(this->Sprite);
    this->Hair->Color = Microsoft::Xna::Framework::Color::Lerp(BadelineOldsite::HairColor, Microsoft::Xna::Framework::Color::get_White(), (float)index / 6.f);
    this->Hair->Border = Microsoft::Xna::Framework::Color::get_Black();
    Monocle::Entity::Add(this->Hair);
    Monocle::Entity::Add(this->Sprite);
    this->Visible = false;
    this->followBehindTime = 1.55f;
    this->followBehindIndexDelay = 0.4f * (float)index;
    Monocle::Entity::Add(System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&BadelineOldsite::OnPlayer, this)), nullptr, nullptr));
}

BadelineOldsite::BadelineOldsite(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset, int32_t index)
    : BadelineOldsite(data->Position + offset, index)
{
}

void BadelineOldsite::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    System::SharedPtr<Session> session = Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Session;
    if (session->GetLevelFlag(u"11") && session->Area.Mode == Celeste::AreaMode::Normal)
    {
        Monocle::Entity::RemoveSelf();
        return;
    }
    if (!session->GetLevelFlag(u"3") && session->Area.Mode == Celeste::AreaMode::Normal)
    {
        Monocle::Entity::RemoveSelf();
        return;
    }
    if (!session->GetFlag(u"evil_maddy_intro") && session->Level == u"3" && session->Area.Mode == Celeste::AreaMode::Normal)
    {
        this->Hovering = false;
        this->Visible = true;
        this->Hair->Visible = false;
        this->Sprite->Play(u"pretendDead", false, false);
        if (session->Area.Mode == Celeste::AreaMode::Normal)
        {
            session->Audio->Music->set_Event(nullptr);
            session->Audio->Apply(false);
        }
        Monocle::Entity::get_Scene()->Add(System::MakeObject<CS02_BadelineIntro>(System::MakeSharedPtr(this)));
        return;
    }
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->StartChasingRoutine(System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene())), true));
}

System::SharedPtr<System::Collections::IEnumerator> BadelineOldsite::StartChasingRoutine(System::SharedPtr<Level> level)
{
    this->Hovering = true;
    while ((this->player = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >()) == nullptr || this->player->JustRespawned)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    Microsoft::Xna::Framework::Vector2 to = this->player->Position;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.followBehindIndexDelay;
    
    if (!this->Visible)
    {
        this->PopIntoExistance(0.5f);
    }
    this->Sprite->Play(u"fallSlow", false, false);
    this->Hair->Visible = true;
    this->Hovering = false;
    if (static_cast<AreaMode>(level->Session->Area->Mode) == Celeste::AreaMode::Normal)
    {
        level->Session->Audio->Music->Event = u"event:/music/lvl2/chase";
        level->Session->Audio->Apply(false);
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.TweenToPlayer (to);
    
    this->Collidable = true;
    this->following = true;
    Monocle::Entity::Add(this->occlude = System::MakeObject<LightOcclude>(1.f));
    if (level->Session->Level == u"2")
    {
        Monocle::Entity::Add(System::MakeObject<Coroutine>(this->StopChasing(), true));
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> BadelineOldsite::TweenToPlayer(Microsoft::Xna::Framework::Vector2 to)
{
    System::Details::LambdaCaptureHolder<Microsoft::Xna::Framework::Vector2> _lch_to = to;
    Microsoft::Xna::Framework::Vector2& _to = _lch_to.GetCapture();
    Audio::Play(u"event:/char/badeline/level_entry", this->Position, u"chaser_count", (float)this->index);
    System::Details::LambdaCaptureHolder<Microsoft::Xna::Framework::Vector2> _lch_from = this->Position;
    Microsoft::Xna::Framework::Vector2 &from = _lch_from.GetCapture();
    System::SharedPtr<Tween> tween = Tween::Create(Monocle::Tween::TweenMode::Oneshot, Ease::CubeIn, this->followBehindTime - 0.1f, true);
    auto self = System::SharedPtr<BadelineOldsite>(this);
    // TO DO: The lambda expression captures this by the strong reference, and is assigned to the class field or property
    tween->OnUpdate = System::Action<System::SharedPtr<Tween>>(static_cast<std::function<void(System::SharedPtr<Tween> t)>>([_lch_from, &from, _lch_to, &_to, self](System::SharedPtr<Tween> t) -> void
    {
        self->Position = Microsoft::Xna::Framework::Vector2::Lerp(from, _to, t->get_Eased());
        if (_to.X != from.X)
        {
            self->Sprite->Scale.X = System::Math::Abs(self->Sprite->Scale.X) * (float)System::Math::Sign(_to.X - from.X);
        }
        self->Trail();
    })).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("from", from).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("_to", _to).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("self", self);
    Monocle::Entity::Add(tween);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return tween.Duration;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> BadelineOldsite::StopChasing()
{
    System::SharedPtr<Level> level = Monocle::Entity::SceneAs<System::SharedPtr<Level> >();
    int32_t boundsRight = level->get_Bounds().X + 148;
    int32_t boundsBottom = level->get_Bounds().Y + 168 + 184;
    while (Monocle::Entity::get_X() != (float)boundsRight || Monocle::Entity::get_Y() != (float)boundsBottom)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
        if (Monocle::Entity::get_X() > (float)boundsRight)
        {
            Monocle::Entity::set_X((float)boundsRight);
        }
        if (Monocle::Entity::get_Y() > (float)boundsBottom)
        {
            Monocle::Entity::set_Y((float)boundsBottom);
        }
    }
    this->following = false;
    this->ignorePlayerAnim = true;
    this->Sprite->Play(u"laugh", false, false);
    this->Sprite->Scale.X = 1.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    Audio::Play(u"event:/char/badeline/disappear", this->Position);
    level->Displacement->AddBurst(Monocle::Entity::get_Center(), 0.5f, 24.f, 96.f, 0.4f, nullptr, nullptr);
    level->Particles->Emit(BadelineOldsite::P_Vanish, 12, Monocle::Entity::get_Center(), Microsoft::Xna::Framework::Vector2::get_One() * 6.f);
    Monocle::Entity::RemoveSelf();
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void BadelineOldsite::Update()
{
    Player::ChaserState chaserState;
    if (this->player != nullptr && this->player->get_Dead())
    {
        this->Sprite->Play(u"laugh", false, false);
        this->Sprite->set_X((float)(System::Math::Sin((double)this->hoveringTimer) * 4.0));
        this->Hovering = true;
        this->hoveringTimer += Engine::get_DeltaTime() * 2.f;
        Monocle::Entity::set_Depth(-12500);
        
        {
            auto keyValuePair_enumerator = (this->loopingSounds)->GetEnumerator();
            while (keyValuePair_enumerator->MoveNext())
            {
                auto&& keyValuePair = keyValuePair_enumerator->get_Current();
                
                keyValuePair.get_Value()->Stop(true);
            }
        }
        this->Trail();
    }
    else if (this->following && this->player->GetChasePosition(Monocle::Entity::get_Scene()->TimeActive, this->followBehindTime + this->followBehindIndexDelay, chaserState))
    {
        this->Position = Calc::Approach(this->Position, chaserState.Position, 500.f * Engine::get_DeltaTime());
        if (!this->ignorePlayerAnim && chaserState.Animation != this->Sprite->get_CurrentAnimationID() && chaserState.Animation != nullptr && this->Sprite->Has(chaserState.Animation))
        {
            this->Sprite->Play(chaserState.Animation, true, false);
        }
        if (!this->ignorePlayerAnim)
        {
            this->Sprite->Scale.X = System::Math::Abs(this->Sprite->Scale.X) * (float)chaserState.Facing;
        }
        for (int32_t i = 0; i < chaserState.Sounds; i++)
        {
            if (chaserState.idx_get(i).Action == Celeste::Player::ChaserStateSound::Actions::Oneshot)
            {
                Audio::Play(chaserState.idx_get(i).Event, this->Position, chaserState.idx_get(i).Parameter, chaserState.idx_get(i).ParameterValue, u"chaser_count", (float)this->index);
            }
            else if (chaserState.idx_get(i).Action == Celeste::Player::ChaserStateSound::Actions::Loop && !this->loopingSounds->ContainsKey(chaserState.idx_get(i).Event))
            {
                System::SharedPtr<SoundSource> soundSource;
                if (this->inactiveLoopingSounds->get_Count() > 0)
                {
                    soundSource = this->inactiveLoopingSounds->idx_get(0);
                    this->inactiveLoopingSounds->RemoveAt(0);
                }
                else
                {
                    Monocle::Entity::Add(soundSource = System::MakeObject<SoundSource>());
                }
                soundSource->Play(chaserState.idx_get(i).Event, u"chaser_count", (float)this->index);
                this->loopingSounds->Add(chaserState.idx_get(i).Event, soundSource);
            }
            else if (chaserState.idx_get(i).Action == Celeste::Player::ChaserStateSound::Actions::Stop)
            {
                System::SharedPtr<SoundSource> soundSource2;
                if (this->loopingSounds->TryGetValue(chaserState.idx_get(i).Event, soundSource2))
                {
                    soundSource2->Stop(true);
                    this->loopingSounds->Remove(chaserState.idx_get(i).Event);
                    this->inactiveLoopingSounds->Add(soundSource2);
                }
            }
        }
        Monocle::Entity::set_Depth(chaserState.Depth);
        this->Trail();
    }
    if (this->Sprite->Scale.X != 0.f)
    {
        this->Hair->Facing = (Facings)System::Math::Sign(this->Sprite->Scale.X);
    }
    if (this->Hovering)
    {
        this->hoveringTimer += Engine::get_DeltaTime();
        this->Sprite->set_Y((float)(System::Math::Sin((double)(this->hoveringTimer * 2.f)) * 4.0));
    }
    else
    {
        this->Sprite->set_Y(Calc::Approach(this->Sprite->get_Y(), 0.f, Engine::get_DeltaTime() * 4.f));
    }
    if (this->occlude != nullptr)
    {
        this->occlude->Visible = !Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >();
    }
    Monocle::Entity::Update();
}

void BadelineOldsite::Trail()
{
    if (Monocle::Entity::get_Scene()->OnInterval(0.1f))
    {
        TrailManager::Add(System::MakeSharedPtr(this), Player::NormalHairColor, 1.f, false, false);
    }
}

void BadelineOldsite::OnPlayer(System::SharedPtr<Player> player)
{
    player->Die(Calc::SafeNormalize((player->Position - this->Position)), false, true);
}

void BadelineOldsite::Die()
{
    Monocle::Entity::RemoveSelf();
}

void BadelineOldsite::_anonymous_method_0(System::SharedPtr<BadelineOldsite> self, System::SharedPtr<Monocle::Tween> t)
{
    this->Sprite->Scale = Microsoft::Xna::Framework::Vector2::get_One() * t->get_Eased();
    this->Sprite->Color = Microsoft::Xna::Framework::Color::get_White() * t->get_Eased();
    this->Hair->Alpha = t->get_Eased();
}

void BadelineOldsite::PopIntoExistance(float duration)
{
    this->Visible = true;
    this->Sprite->Scale = Microsoft::Xna::Framework::Vector2::get_Zero();
    this->Sprite->Color = Microsoft::Xna::Framework::Color::get_Transparent();
    this->Hair->Visible = true;
    this->Hair->Alpha = 0.f;
    System::SharedPtr<Tween> tween = Tween::Create(Monocle::Tween::TweenMode::Oneshot, Ease::CubeIn, duration, true);
    tween->OnUpdate = std::bind(&BadelineOldsite::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1);
    Monocle::Entity::Add(tween);
}

bool BadelineOldsite::OnGround(int32_t dist /* = 1*/)
{
    for (int32_t i = 1; i <= dist; i++)
    {
        if (Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >(this->Position + Microsoft::Xna::Framework::Vector2(0.f, (float)i)))
        {
            return true;
        }
    }
    return false;
}

BadelineOldsite::__StaticConstructor__::__StaticConstructor__()
{
    HairColor = Calc::HexToColor(u"9B3FB5");
}

BadelineOldsite::~BadelineOldsite()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void BadelineOldsite::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::BadelineOldsite::Sprite", this->Sprite);
    result.Add("Celeste::BadelineOldsite::Hair", this->Hair);
    result.Add("Celeste::BadelineOldsite::occlude", this->occlude);
    result.Add("Celeste::BadelineOldsite::player", this->player);
    result.Add("Celeste::BadelineOldsite::loopingSounds", this->loopingSounds);
    result.Add("Celeste::BadelineOldsite::inactiveLoopingSounds", this->inactiveLoopingSounds);
}
#endif

} // namespace Celeste
