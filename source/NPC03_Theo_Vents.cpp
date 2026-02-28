#include "NPC03_Theo_Vents.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/collections/ienumerator_ng.h>

#include "TalkComponent.h"
#include "Tags.h"
#include "Solid.h"
#include "Session.h"
#include "PlayerSprite.h"
#include "Player.h"
#include "ParticleTypes.h"
#include "Monocle/Tracker.h"
#include "Monocle/StateMachine.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Collider.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3522522150u, ::Celeste::NPC03_Theo_Vents::Grate, ThisTypeBaseTypesInfo);

NPC03_Theo_Vents::Grate::Grate(Microsoft::Xna::Framework::Vector2 position) : Entity(position), shake(0)
    , falling(false), alpha(1.f)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->sprite = System::MakeObject<Image>(GFX::Game->idx_get(u"scenery/grate")));
    this->sprite->JustifyOrigin(0.5f, 0.f);
}

void NPC03_Theo_Vents::Grate::Shake()
{
    if (!this->falling)
    {
        Audio::Play(u"event:/char/theo/resort_ceilingvent_shake", this->Position);
        this->shake = 0.5f;
    }
}

void NPC03_Theo_Vents::Grate::Fall()
{
    Audio::Play(u"event:/char/theo/resort_ceilingvent_popoff", this->Position);
    this->falling = true;
    this->speed = Microsoft::Xna::Framework::Vector2(40.f, 200.f);
    Monocle::Entity::set_Collider(System::MakeObject<Hitbox>(2.f, 2.f, -1.f, 0.f));
}

void NPC03_Theo_Vents::Grate::Update()
{
    if (this->shake > 0.f)
    {
        this->shake -= Engine::get_DeltaTime();
        if (Monocle::Entity::get_Scene()->OnInterval(0.05f))
        {
            this->sprite->set_X(1.f - this->sprite->get_X());
        }
    }
    if (this->falling)
    {
        this->speed.X = Calc::Approach(this->speed.X, 0.f, Engine::get_DeltaTime() * 80.f);
        this->speed.Y = this->speed.Y + 200.f * Engine::get_DeltaTime();
        this->Position += this->speed * Engine::get_DeltaTime();
        if (Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >(this->Position + Microsoft::Xna::Framework::Vector2(0.f, 2.f)) && this->speed.Y > 0.f)
        {
            this->speed.Y = -this->speed.Y * 0.25f;
        }
        this->alpha -= Engine::get_DeltaTime();
        this->sprite->Rotation += Engine::get_DeltaTime();
        this->sprite->Color = Microsoft::Xna::Framework::Color::get_White() * this->alpha;
        if (this->alpha <= 0.f)
        {
            Monocle::Entity::RemoveSelf();
        }
    }
    Monocle::Entity::Update();
}

NPC03_Theo_Vents::Grate::~Grate()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void NPC03_Theo_Vents::Grate::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::NPC03_Theo_Vents::Grate::sprite", this->sprite);
    result.Add("Celeste::NPC03_Theo_Vents::Grate::speed", this->speed);
}
#endif


RTTI_INFO_IMPL_HASH(1438618177u, ::Celeste::NPC03_Theo_Vents, ThisTypeBaseTypesInfo);

const System::String NPC03_Theo_Vents::AppeardFlag = u"theoVentsAppeared";
const System::String NPC03_Theo_Vents::TalkedFlag = u"theoVentsTalked";
const int32_t NPC03_Theo_Vents::SpriteAppearY = -8;

NPC03_Theo_Vents::NPC03_Theo_Vents(Microsoft::Xna::Framework::Vector2 position) : NPC(position), particleDelay(0)
    , appeared(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Celeste::NPC::set_Tag(BitTag::to_Int32(Tags::TransitionUpdate));
    Monocle::Entity::Add(this->Sprite = GFX::SpriteBank->Create(u"theo"));
    this->Sprite->Scale.Y = -1.f;
    this->Sprite->Scale.X = -1.f;
    this->Visible = false;
    this->Maxspeed = 48.f;
}

void NPC03_Theo_Vents::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::NPC::Added(scene);
    if (Celeste::NPC::get_Session()->GetFlag(u"theoVentsTalked"))
    {
        Monocle::Entity::RemoveSelf();
        return;
    }
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Appear(), true));
}

void NPC03_Theo_Vents::Update()
{
    Celeste::NPC::Update();
    if (!this->appeared)
    {
        this->particleDelay -= Engine::get_DeltaTime();
        if (this->particleDelay <= 0.f)
        {
            this->Level->ParticlesFG->Emit(ParticleTypes::VentDust, 8, this->Position, Microsoft::Xna::Framework::Vector2(6.f, 0.f));
            if (this->grate != nullptr)
            {
                this->grate->Shake();
            }
            this->particleDelay = Calc::Choose(Calc::Random, 1.f, 2.f, 3.f);
        }
    }
}

System::SharedPtr<System::Collections::IEnumerator> NPC03_Theo_Vents::Appear()
{
    if (!Celeste::NPC::get_Session()->GetFlag(u"theoVentsAppeared"))
    {
        this->grate = System::MakeObject<NPC03_Theo_Vents::Grate>(this->Position);
        Celeste::NPC::get_Scene()->Add(this->grate);
        System::SharedPtr<Player> entity;
        do
        {
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
            entity = Celeste::NPC::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        } while (entity == nullptr || entity->get_X() <= Celeste::NPC::get_X() - 32.f);
        Audio::Play(u"event:/char/theo/resort_ceilingvent_hey", this->Position);
        this->Level->ParticlesFG->Emit(ParticleTypes::VentDust, 24, this->Position, Microsoft::Xna::Framework::Vector2(6.f, 0.f));
        this->grate->Fall();
        int32_t from = -24;
        for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() * 2.f)
        {
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
            this->Visible = true;
            this->Sprite->set_Y((float)from + (float)(-8 - from) * Ease::CubeOut(p));
        }
        Celeste::NPC::get_Session()->SetFlag(u"theoVentsAppeared", true);
    }
    this->appeared = true;
    this->Sprite->set_Y(-8.f);
    this->Visible = true;
    Monocle::Entity::Add(this->Talker = System::MakeObject<TalkComponent>(Microsoft::Xna::Framework::Rectangle(-16, 0, 32, 100), Microsoft::Xna::Framework::Vector2(0.f, -8.f), static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&NPC03_Theo_Vents::OnTalk, this)), nullptr));
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void NPC03_Theo_Vents::OnTalk(System::SharedPtr<Player> player)
{
    this->Level->StartCutscene(System::Action<System::SharedPtr<Celeste::Level>>(std::bind(&Celeste::NPC03_Theo_Vents::OnTalkEnd, System::WeakPtr<NPC03_Theo_Vents>(this), std::placeholders::_1)), true, false, true);
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Talk(player), true));
}

System::SharedPtr<System::Collections::IEnumerator> NPC03_Theo_Vents::Talk(System::SharedPtr<Player> player)
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return base.PlayerApproach (player, true, new float? ((float)10), new int? (-1));
    
    player->DummyAutoAnimate = false;
    player->Sprite->Play(u"lookUp", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return CutsceneEntity.CameraTo (new Vector2 ((float)(this.Level.Bounds.Right - 320), (float)this.Level.Bounds.Top), 0.5f, null, 0f);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Level.ZoomTo (new Vector2 (240f, 70f), 2f, 0.5f);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return Textbox.Say ("CH3_THEO_VENTS", new Func<IEnumerator>[0]);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Disappear ();
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Level.ZoomBack (0.5f);
    
    this->Level->EndCutscene();
    this->OnTalkEnd(this->Level);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void NPC03_Theo_Vents::OnTalkEnd(System::SharedPtr<Celeste::Level> level)
{
    System::SharedPtr<Player> entity = Celeste::NPC::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (entity != nullptr)
    {
        entity->DummyAutoAnimate = true;
        entity->StateMachine->Locked = false;
        entity->StateMachine->set_State(0);
    }
    Celeste::NPC::get_Session()->SetFlag(u"theoVentsTalked", true);
    Monocle::Entity::RemoveSelf();
}

System::SharedPtr<System::Collections::IEnumerator> NPC03_Theo_Vents::Disappear()
{
    Audio::Play(u"event:/char/theo/resort_ceilingvent_seeya", this->Position);
    int32_t to = -24;
    float from = this->Sprite->get_Y();
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() * 2.f)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
        this->Level->ParticlesFG->Emit(ParticleTypes::VentDust, 1, this->Position, Microsoft::Xna::Framework::Vector2(6.f, 0.f));
        this->Sprite->set_Y(from + ((float)to - from) * Ease::BackIn(p));
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

NPC03_Theo_Vents::~NPC03_Theo_Vents()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void NPC03_Theo_Vents::GetSharedMembers(System::Object::shared_members_type& result) const
{
    NPC::GetSharedMembers(result);
    
    result.Add("Celeste::NPC03_Theo_Vents::grate", this->grate);
}
#endif

} // namespace Celeste
