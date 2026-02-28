#include "CS03_OshiroRooftop.h"

#include <system/setters_wrap.h>
#include <system/random.h>
#include <system/object_ext.h>
#include <system/collections/ienumerator_ng.h>

#include "SoundSource.h"
#include "Solid.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "PlayerSprite.h"
#include "Player.h"
#include "NPC.h"
#include "Monocle/Tracker.h"
#include "Monocle/StateMachine.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "Level.h"
#include "Input.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "Facings.h"
#include "Distort.h"
#include "BadelineDummy.h"
#include "Audio.h"
#include "AngryOshiro.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(751585916u, ::Celeste::CS03_OshiroRooftop, ThisTypeBaseTypesInfo);

const System::String CS03_OshiroRooftop::Flag = u"oshiro_resort_roof";
const float CS03_OshiroRooftop::playerEndPosition = 170.f;

CS03_OshiroRooftop::CS03_OshiroRooftop(System::SharedPtr<NPC> oshiro) : CutsceneEntity(true, false), anxiety(0)
    , anxietyFlicker(0), bossSpriteOffset(0), oshiroRumble(false)
{
    this->bossSprite = GFX::SpriteBank->Create(u"oshiro_boss");
    
    this->oshiro = oshiro;
}

void CS03_OshiroRooftop::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    this->bossSpawnPosition = Microsoft::Xna::Framework::Vector2(this->oshiro->get_X(), (float)(level->get_Bounds().get_Bottom() - 40));
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Cutscene(level), true));
}

System::SharedPtr<System::Collections::IEnumerator> CS03_OshiroRooftop::Cutscene(System::SharedPtr<Celeste::Level> level)
{
    while (this->player == nullptr)
    {
        this->player = Celeste::CutsceneEntity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        if (this->player != nullptr)
        {
            break;
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->player->StateMachine->set_State(11);
    this->player->StateMachine->Locked = true;
    while (!this->player->OnGround(1) || this->player->Speed.Y < 0.f)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.6f;
    
    this->evil = System::MakeObject<BadelineDummy>(Microsoft::Xna::Framework::Vector2(this->oshiro->get_X() - 40.f, (float)(level->get_Bounds().get_Bottom() - 60)));
    this->evil->Sprite->Scale.X = 1.f;
    this->evil->Appear(level, false);
    level->Add(this->evil);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    this->player->Facing = Celeste::Facings::Left;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return Textbox.Say ("CH3_OSHIRO_START_CHASE", new Func<IEnumerator>[] {
    	new Func<IEnumerator> (this.MaddyWalkAway),
    	new Func<IEnumerator> (this.MaddyTurnAround),
    	new Func<IEnumerator> (this.EnterOshiro),
    	new Func<IEnumerator> (this.OshiroGetsAngry)
    });
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.OshiroTransform ();
    
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->AnxietyAndCameraOut(), true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return level.ZoomBack (0.5f);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    Celeste::CutsceneEntity::EndCutscene(level, true);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS03_OshiroRooftop::MaddyWalkAway()
{
    System::SharedPtr<Celeste::Level> level = System::AsCast<Celeste::Level>(Celeste::CutsceneEntity::get_Scene());
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->player->DummyWalkTo((float)level->get_Bounds().get_Left() + 170.f, false, 1.f, false), true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    Audio::Play(u"event:/game/03_resort/suite_bad_moveroof", this->evil->Position);
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->evil->FloatTo(this->evil->Position + Microsoft::Xna::Framework::Vector2(80.f, 30.f), nullptr, true, false, false), true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS03_OshiroRooftop::MaddyTurnAround()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    this->player->Facing = Celeste::Facings::Left;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    System::SharedPtr<Celeste::Level> level = Monocle::Entity::SceneAs<System::SharedPtr<Celeste::Level> >();
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return level.ZoomTo (new Vector2 (150f, this.bossSpawnPosition.Y - (float)level.Bounds.Y - 8f), 2f, 0.5f);
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS03_OshiroRooftop::EnterOshiro()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.3f;
    
    this->bossSpriteOffset = (this->bossSprite->Justify.get_Value().Y - this->oshiro->Sprite->Justify.get_Value().Y) * this->bossSprite->get_Height();
    this->oshiro->Visible = true;
    this->oshiro->Sprite->Scale.X = 1.f;
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->oshiro->MoveTo(this->bossSpawnPosition - Microsoft::Xna::Framework::Vector2(0.f, this->bossSpriteOffset), false, nullptr, false), true));
    this->oshiro->Add(System::MakeObject<SoundSource>(u"event:/char/oshiro/move_07_roof00_enter"));
    float from = this->Level->ZoomFocusPoint->X;
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() / 0.7f)
    {
        this->Level->ZoomFocusPoint->X = from + (126.f - from) * Ease::CubeInOut(p);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.3f;
    
    this->player->Facing = Celeste::Facings::Left;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    this->evil->Sprite->Scale.X = -1.f;
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS03_OshiroRooftop::OshiroGetsAngry()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    this->evil->Vanish();
    Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Medium);
    this->evil.reset();
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.8f;
    
    Audio::Play(u"event:/char/oshiro/boss_transform_begin", this->oshiro->Position);
    this->oshiro->Remove(this->oshiro->Sprite);
    this->oshiro->Sprite = this->bossSprite;
    this->oshiro->Sprite->Play(u"transformStart", false, false);
    System::setter_add_wrap(this->oshiro.GetPointer(), &NPC::get_Y, &NPC::set_Y, this->bossSpriteOffset);
    this->oshiro->Add(this->oshiro->Sprite);
    this->oshiro->set_Depth(-12500);
    this->oshiroRumble = true;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS03_OshiroRooftop::OshiroTransform()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    Audio::Play(u"event:/char/oshiro/boss_transform_burst", this->oshiro->Position);
    this->oshiro->Sprite->Play(u"transformFinish", false, false);
    Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Long);
    Monocle::Entity::SceneAs<System::SharedPtr<Celeste::Level> >()->Shake(0.5f);
    this->SetChaseMusic();
    while (this->anxiety < 0.5f)
    {
        this->anxiety = Calc::Approach(this->anxiety, 0.5f, Engine::get_DeltaTime() * 0.5f);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS03_OshiroRooftop::AnxietyAndCameraOut()
{
    System::SharedPtr<Celeste::Level> level = System::AsCast<Celeste::Level>(Celeste::CutsceneEntity::get_Scene());
    Microsoft::Xna::Framework::Vector2 from = level->Camera->Position;
    Microsoft::Xna::Framework::Vector2 to = this->player->get_CameraTarget();
    for (float t = 0.f; t < 1.f; t += Engine::get_DeltaTime() * 2.f)
    {
        this->anxiety = Calc::Approach(this->anxiety, 0.f, Engine::get_DeltaTime() * 4.f);
        level->Camera->Position = from + (to - from) * Ease::CubeInOut(t);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS03_OshiroRooftop::SetChaseMusic()
{
    System::SharedPtr<Celeste::Level> level = System::AsCast<Celeste::Level>(Celeste::CutsceneEntity::get_Scene());
    level->Session->Audio->Music->Event = u"event:/music/lvl3/oshiro_chase";
    level->Session->Audio->Apply(false);
}

void CS03_OshiroRooftop::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    Distort::set_Anxiety((this->anxiety = (this->anxietyFlicker = 0.f)));
    if (this->evil != nullptr)
    {
        level->Remove(this->evil);
    }
    this->player = Celeste::CutsceneEntity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (this->player != nullptr)
    {
        this->player->StateMachine->Locked = false;
        this->player->StateMachine->set_State(0);
        this->player->set_X((float)level->get_Bounds().get_Left() + 170.f);
        this->player->Speed.Y = 0.f;
        while (this->player->CollideCheck<System::SharedPtr<Solid> >())
        {
            System::SharedPtr<Player> player = this->player;
            float y = player->get_Y();
            player->set_Y(y - 1.f);
        }
        level->Camera->Position = this->player->get_CameraTarget();
    }
    if (this->WasSkipped)
    {
        this->SetChaseMusic();
    }
    this->oshiro->RemoveSelf();
    Celeste::CutsceneEntity::get_Scene()->Add(System::MakeObject<AngryOshiro>(this->bossSpawnPosition, true));
    level->Session->RespawnPoint = System::Nullable<Microsoft::Xna::Framework::Vector2>(Microsoft::Xna::Framework::Vector2((float)level->get_Bounds().get_Left() + 170.f, (float)(level->get_Bounds().get_Top() + 160)));
    level->Session->SetFlag(u"oshiro_resort_roof", true);
}

void CS03_OshiroRooftop::Update()
{
    Distort::set_Anxiety(this->anxiety + this->anxiety * this->anxietyFlicker);
    if (Celeste::CutsceneEntity::get_Scene()->OnInterval(0.05f))
    {
        this->anxietyFlicker = -0.2f + Calc::NextFloat(Calc::Random, 0.4f);
    }
    Celeste::CutsceneEntity::Update();
    if (this->oshiroRumble)
    {
        Input::Rumble(Celeste::RumbleStrength::Light, Celeste::RumbleLength::Short);
    }
}

CS03_OshiroRooftop::~CS03_OshiroRooftop()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS03_OshiroRooftop::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CutsceneEntity::GetSharedMembers(result);
    
    result.Add("Celeste::CS03_OshiroRooftop::player", this->player);
    result.Add("Celeste::CS03_OshiroRooftop::oshiro", this->oshiro);
    result.Add("Celeste::CS03_OshiroRooftop::evil", this->evil);
    result.Add("Celeste::CS03_OshiroRooftop::bossSpawnPosition", this->bossSpawnPosition);
    result.Add("Celeste::CS03_OshiroRooftop::bossSprite", this->bossSprite);
}
#endif

} // namespace Celeste
