#include "CS02_DreamingPhonecall.h"

#include <system/setters_wrap.h>
#include <system/object_ext.h>
#include <system/details/lambda_capture_holder.h>
#include <system/collections/ienumerator_ng.h>
#include <system/action.h>
#include <functional>

#include "Wire.h"
#include "VertexLight.h"
#include "SoundSource.h"
#include "Player.h"
#include "Payphone.h"
#include "Monocle/Tween.h"
#include "Monocle/Tracker.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Sprite.h"
#include "Monocle/SimpleCurve.h"
#include "Monocle/Scene.h"
#include "Monocle/Image.h"
#include "Monocle/GraphicsComponent.h"
#include "Monocle/EntityList.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Alarm.h"
#include "Level.h"
#include "Leader.h"
#include "FMOD/Studio/EventInstance.h"
#include "FadeWipe.h"
#include "Facings.h"
#include "BadelineDummy.h"
#include "Audio.h"
#include "AreaMode.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2156476841u, ::Celeste::CS02_DreamingPhonecall, ThisTypeBaseTypesInfo);

CS02_DreamingPhonecall::CS02_DreamingPhonecall(System::SharedPtr<Player> player) : CutsceneEntity(false, false)
{
    this->player = player;
}

void CS02_DreamingPhonecall::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    this->payphone = Celeste::CutsceneEntity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Payphone> >();
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Cutscene(level), true));
    Monocle::Entity::Add(this->ringtone = System::MakeObject<SoundSource>());
    this->ringtone->Position = this->payphone->Position;
}

void CS02_DreamingPhonecall::_anonymous_method_0(System::SharedPtr<CS02_DreamingPhonecall> self)
{
    this->ringtone->Param(u"end", 1.f);
}

System::SharedPtr<System::Collections::IEnumerator> CS02_DreamingPhonecall::Cutscene(System::SharedPtr<Celeste::Level> level)
{
    System::Details::LambdaCaptureHolder<System::SharedPtr<Celeste::Level>> _lch_level = level;
    System::SharedPtr<Celeste::Level>& _level = _lch_level.GetCapture();
    this->player->StateMachine->set_State(11);
    this->player->Dashes = 1;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.3f;
    
    this->ringtone->Play(u"event:/game/02_old_site/sequence_phone_ring_loop", nullptr, 0.f);
    while (this->player->Light->Alpha > 0.f)
    {
        this->player->Light->Alpha -= Engine::get_DeltaTime() * 2.f;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 3.2f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkTo (this.payphone.X - 24f, false, 1f, false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1.5f;
    
    this->player->Facing = Celeste::Facings::Left;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1.5f;
    
    this->player->Facing = Celeste::Facings::Right;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkTo (this.payphone.X - 4f, false, 1f, false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1.5f;
    
    Monocle::Entity::Add(Alarm::Create(Monocle::Alarm::AlarmMode::Oneshot, static_cast<System::Action<>>(std::bind(&CS02_DreamingPhonecall::_anonymous_method_0, this, System::MakeSharedPtr(this))), 0.43f, true));
    this->player->Visible = false;
    Audio::Play(u"event:/game/02_old_site/sequence_phone_pickup", this->player->Position);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.payphone.Sprite.PlayRoutine ("pickUp", false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    if (static_cast<AreaMode>(level->Session->Area->Mode) == Celeste::AreaMode::Normal)
    {
        Audio::SetMusic(u"event:/music/lvl2/phone_loop", true, true);
    }
    this->payphone->Sprite->Play(u"talkPhone", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return Textbox.Say ("CH2_DREAM_PHONECALL", new Func<IEnumerator>[] {
    	new Func<IEnumerator> (this.ShowShadowMadeline)
    });
    
    if (this->evil != nullptr)
    {
        if (static_cast<AreaMode>(level->Session->Area->Mode) == Celeste::AreaMode::Normal)
        {
            Audio::SetMusic(u"event:/music/lvl2/phone_end", true, true);
        }
        this->evil->Vanish();
        this->evil.reset();
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 1f;
        
    }
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->WireFalls(), true));
    this->payphone->Broken = true;
    level->Shake(0.2f);
    System::Details::LambdaCaptureHolder<System::SharedPtr<VertexLight>> _lch_light = System::MakeObject<VertexLight>(Microsoft::Xna::Framework::Vector2(16.f, -28.f), Microsoft::Xna::Framework::Color::get_White(), 0.f, 32, 48);
    System::SharedPtr<VertexLight> &light = _lch_light.GetCapture();
    this->payphone->Add(light);
    System::SharedPtr<Tween> tween = Tween::Create(Monocle::Tween::TweenMode::Oneshot, static_cast<Ease::Easer>(nullptr), 2.f, true);
    tween->OnUpdate = System::Action<System::SharedPtr<Tween>>(static_cast<std::function<void(System::SharedPtr<Tween> t)>>([_lch_light, &light](System::SharedPtr<Tween> t) -> void
    {
        light->Alpha = t->get_Eased();
    })).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("light", light);
    Monocle::Entity::Add(tween);
    Audio::Play(u"event:/game/02_old_site/sequence_phone_transform", this->payphone->Position);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.payphone.Sprite.PlayRoutine ("transform", false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.4f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.payphone.Sprite.PlayRoutine ("eat", false);
    
    this->payphone->Sprite->Play(u"monsterIdle", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1.2f;
    
    level->EndCutscene();
    auto self = System::SharedPtr<CS02_DreamingPhonecall>(this);
    System::MakeObject<FadeWipe>(level, false, static_cast<System::Action<>>(static_cast<std::function<void()>>([_lch_level, &_level, self]() -> void
    {
        self->EndCutscene(_level, true);
    })).template AddHeldVariable<System::Action<>>("_level", _level).template AddHeldVariable<System::Action<>>("self", self));
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS02_DreamingPhonecall::ShowShadowMadeline()
{
    System::SharedPtr<Payphone> payphone = Celeste::CutsceneEntity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Payphone> >();
    System::SharedPtr<Celeste::Level> level = System::AsCast<Celeste::Level>(Celeste::CutsceneEntity::get_Scene());
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return level.ZoomTo (new Vector2 (240f, 116f), 2f, 0.5f);
    
    this->evil = System::MakeObject<BadelineDummy>(payphone->Position + Microsoft::Xna::Framework::Vector2(32.f, -24.f));
    this->evil->Appear(level, false);
    Celeste::CutsceneEntity::get_Scene()->Add(this->evil);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    System::setter_add_wrap(payphone->Blink.GetPointer(), &GraphicsComponent::get_X, &GraphicsComponent::set_X, 1.f);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return payphone.Sprite.PlayRoutine ("jumpBack", false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return payphone.Sprite.PlayRoutine ("scare", false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1.2f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS02_DreamingPhonecall::WireFalls()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    System::SharedPtr<Wire> wire = Celeste::CutsceneEntity::get_Scene()->get_Entities()->FindFirst<System::SharedPtr<Wire> >();
    Microsoft::Xna::Framework::Vector2 speed = Microsoft::Xna::Framework::Vector2::get_Zero();
    System::SharedPtr<Celeste::Level> level = Monocle::Entity::SceneAs<System::SharedPtr<Celeste::Level> >();
    while (wire != nullptr && wire->Curve.Begin.X < (float)level->get_Bounds().get_Right())
    {
        speed += Microsoft::Xna::Framework::Vector2(0.7f, 1.f) * 200.f * Engine::get_DeltaTime();
        System::SharedPtr<Wire> wire2 = wire;
        wire2->Curve.Begin = wire2->Curve.Begin + speed * Engine::get_DeltaTime();
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS02_DreamingPhonecall::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    Leader::StoreStrawberries(this->player->Leader);
    level->ResetZoom();
    level->Bloom->Base = 0.f;
    level->Remove(this->player);
    level->UnloadLevel();
    level->Session->Dreaming = false;
    level->Session->Level = u"end_0";
    level->Session->RespawnPoint = System::Nullable<Microsoft::Xna::Framework::Vector2>(level->GetSpawnPoint(Microsoft::Xna::Framework::Vector2((float)level->get_Bounds().get_Left(), (float)level->get_Bounds().get_Bottom())));
    level->Session->Audio->Music->Event = u"event:/music/lvl2/awake";
    level->Session->Audio->Ambience->Event = u"event:/env/amb/02_awake";
    level->LoadLevel(Celeste::Player::IntroTypes::WakeUp, false);
    level->EndCutscene();
    Leader::RestoreStrawberries(level->get_Tracker()->GetEntity<System::SharedPtr<Player> >()->Leader);
}

CS02_DreamingPhonecall::~CS02_DreamingPhonecall()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS02_DreamingPhonecall::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CutsceneEntity::GetSharedMembers(result);
    
    result.Add("Celeste::CS02_DreamingPhonecall::evil", this->evil);
    result.Add("Celeste::CS02_DreamingPhonecall::player", this->player);
    result.Add("Celeste::CS02_DreamingPhonecall::payphone", this->payphone);
    result.Add("Celeste::CS02_DreamingPhonecall::ringtone", this->ringtone);
}
#endif

} // namespace Celeste
