#include "CS03_OshiroBreakdown.h"

#include <system/setters_wrap.h>
#include <system/random.h>
#include <system/object_ext.h>
#include <system/nullable.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator_ng.h>
#include <system/collections/ienumerator.h>

#include "SoundSource.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "Player.h"
#include "OshiroSprite.h"
#include "NPC.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Sprite.h"
#include "Monocle/SimpleCurve.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/EntityList.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "Level.h"
#include "Input.h"
#include "FMOD/Studio/EventInstance.h"
#include "DustStaticSpinner.h"
#include "DustGraphic.h"
#include "Distort.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3158542684u, ::Celeste::CS03_OshiroBreakdown, ThisTypeBaseTypesInfo);

const System::String CS03_OshiroBreakdown::Flag = u"oshiro_breakdown";
const int32_t CS03_OshiroBreakdown::PlayerWalkTo = 200;
const int32_t CS03_OshiroBreakdown::DustAmountA = 4;

CS03_OshiroBreakdown::CS03_OshiroBreakdown(System::SharedPtr<Player> player, System::SharedPtr<NPC> oshiro)
    : CutsceneEntity(true, false)
    , creatures(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<DustStaticSpinner>>>())
    , creatureHomes(System::MakeObject<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>>())
{
    this->oshiro = oshiro;
    this->player = player;
    this->origin = oshiro->Position;
}

void CS03_OshiroBreakdown::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Cutscene(level), true));
}

System::SharedPtr<System::Collections::IEnumerator> CS03_OshiroBreakdown::Cutscene(System::SharedPtr<Celeste::Level> level)
{
    this->player->StateMachine->set_State(11);
    this->player->StateMachine->Locked = true;
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->player->DummyWalkTo(this->player->get_X() - 64.f, false, 1.f, false), true));
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<DustStaticSpinner>>> list = level->get_Entities()->FindAll<System::SharedPtr<DustStaticSpinner> >();
    Calc::Shuffle<System::SharedPtr<DustStaticSpinner> >(list);
    
    {
        auto dustStaticSpinner_enumerator = (list)->GetEnumerator();
        while (dustStaticSpinner_enumerator->MoveNext())
        {
            auto&& dustStaticSpinner = dustStaticSpinner_enumerator->get_Current();
            
            if ((dustStaticSpinner->Position - this->oshiro->Position).Length() < 128.f)
            {
                this->creatures->Add(dustStaticSpinner);
                this->creatureHomes->Add(dustStaticSpinner->Position);
                dustStaticSpinner->Visible = false;
            }
        }
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.PanCamera ((float)level.Bounds.Left);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Level.ZoomTo (new Vector2 (100f, 120f), 2f, 0.5f);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return Textbox.Say ("CH3_OSHIRO_BREAKDOWN", new Func<IEnumerator>[] {
    	new Func<IEnumerator> (this.WalkLeft),
    	new Func<IEnumerator> (this.WalkRight),
    	new Func<IEnumerator> (this.CreateDustA),
    	new Func<IEnumerator> (this.CreateDustB)
    });
    
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->oshiro->MoveTo(Microsoft::Xna::Framework::Vector2((float)(level->get_Bounds().get_Left() - 64), this->oshiro->get_Y()), false, nullptr, false), true));
    this->oshiro->Add(System::MakeObject<SoundSource>(u"event:/char/oshiro/move_06_04d_exit"));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.PanCamera (this.player.CameraTarget.X);
    
    Celeste::CutsceneEntity::EndCutscene(level, true);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS03_OshiroBreakdown::PanCamera(float to)
{
    float from = this->Level->Camera->X;
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime())
    {
        this->Level->Camera->X = from + (to - from) * Ease::CubeInOut(p);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS03_OshiroBreakdown::WalkLeft()
{
    (System::AsCast<Celeste::OshiroSprite>(this->oshiro->Sprite))->AllowSpriteChanges = false;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.oshiro.MoveTo (this.origin + new Vector2 (-24f, 0f), false, null, false);
    
    (System::AsCast<Celeste::OshiroSprite>(this->oshiro->Sprite))->AllowSpriteChanges = true;
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS03_OshiroBreakdown::WalkRight()
{
    (System::AsCast<Celeste::OshiroSprite>(this->oshiro->Sprite))->AllowSpriteChanges = false;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.oshiro.MoveTo (this.origin + new Vector2 (0f, 0f), false, null, false);
    
    (System::AsCast<Celeste::OshiroSprite>(this->oshiro->Sprite))->AllowSpriteChanges = true;
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS03_OshiroBreakdown::CreateDustA()
{
    Monocle::Entity::Add(System::MakeObject<SoundSource>(this->oshiro->Position, u"event:/game/03_resort/sequence_oshirofluff_pt1"));
    (System::AsCast<Celeste::OshiroSprite>(this->oshiro->Sprite))->AllowSpriteChanges = false;
    this->oshiro->Sprite->Play(u"fall", false, false);
    Audio::Play(u"event:/char/oshiro/chat_collapse", this->oshiro->Position);
    Distort::set_AnxietyOrigin(Microsoft::Xna::Framework::Vector2(0.5f, 0.5f));
    int32_t num;
    for (int32_t i = 0; i < 4; i = num + 1)
    {
        Monocle::Entity::Add(System::MakeObject<Coroutine>(this->MoveDust(this->creatures->idx_get(i), this->creatureHomes->idx_get(i)), true));
        Distort::set_Anxiety(0.1f + Calc::NextFloat(Calc::Random, 0.1f));
        if (i % 4 == 0)
        {
            Distort::set_Anxiety(0.1f + Calc::NextFloat(Calc::Random, 0.1f));
            this->Level->Shake(0.3f);
            Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Medium);
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return 0.4f;
            
        }
        else
        {
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return 0.1f;
            
        }
        num = i;
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS03_OshiroBreakdown::CreateDustB()
{
    Monocle::Entity::Add(System::MakeObject<SoundSource>(this->oshiro->Position, u"event:/game/03_resort/sequence_oshirofluff_pt2"));
    int32_t num;
    for (int32_t i = 4; i < this->creatures->get_Count(); i = num + 1)
    {
        Monocle::Entity::Add(System::MakeObject<Coroutine>(this->MoveDust(this->creatures->idx_get(i), this->creatureHomes->idx_get(i)), true));
        Distort::set_Anxiety(0.1f + Calc::NextFloat(Calc::Random, 0.1f));
        this->Level->Shake(0.3f);
        Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Medium);
        if ((i - 4) % 4 == 0)
        {
            Distort::set_Anxiety(0.1f + Calc::NextFloat(Calc::Random, 0.1f));
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return 0.4f;
            
        }
        else
        {
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return 0.1f;
            
        }
        num = i;
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    while (Distort::get_Anxiety() > 0.f)
    {
        System::setter_sub_wrap(&Distort::get_Anxiety, &Distort::set_Anxiety, Engine::get_DeltaTime());
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Level.ZoomBack (0.5f);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkToExact (this.Level.Bounds.Left + 200, false, 1f, false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    Audio::Play(u"event:/char/oshiro/chat_get_up", this->oshiro->Position);
    this->oshiro->Sprite->Play(u"recover", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.7f;
    
    this->oshiro->Sprite->Scale.X = 1.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS03_OshiroBreakdown::MoveDust(System::SharedPtr<DustStaticSpinner> creature, Microsoft::Xna::Framework::Vector2 to)
{
    Microsoft::Xna::Framework::Vector2 vector = this->oshiro->Position + Microsoft::Xna::Framework::Vector2(0.f, -12.f);
    SimpleCurve curve(vector, to, (to + vector) / 2.f + Microsoft::Xna::Framework::Vector2::get_UnitY() * (-30.f + Calc::NextFloat(Calc::Random, 60.f)));
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime())
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
        creature->Sprite->Scale = 0.5f + p * 0.5f;
        creature->Position = curve.GetPoint(Ease::CubeOut(p));
        creature->Visible = true;
        if (Celeste::CutsceneEntity::get_Scene()->OnInterval(0.02f))
        {
            Monocle::Entity::SceneAs<System::SharedPtr<Celeste::Level> >()->ParticlesBG->Emit(DustStaticSpinner::P_Move, 1, creature->Position, Microsoft::Xna::Framework::Vector2::get_One() * 4.f);
        }
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS03_OshiroBreakdown::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    this->player->StateMachine->Locked = false;
    this->player->StateMachine->set_State(0);
    if (this->WasSkipped)
    {
        this->player->set_X((float)(level->get_Bounds().get_Left() + 200));
        while (!this->player->OnGround(1))
        {
            System::SharedPtr<Player> player = this->player;
            float y = player->get_Y();
            player->set_Y(y + 1.f);
        }
        for (int32_t i = 0; i < this->creatures->get_Count(); i++)
        {
            this->creatures->idx_get(i)->ForceInstantiate();
            this->creatures->idx_get(i)->Visible = true;
            this->creatures->idx_get(i)->Position = this->creatureHomes->idx_get(i);
        }
    }
    level->Camera->Position = this->player->get_CameraTarget();
    level->Remove(this->oshiro);
    level->Session->SetFlag(u"oshiro_breakdown", true);
}

CS03_OshiroBreakdown::~CS03_OshiroBreakdown()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS03_OshiroBreakdown::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CutsceneEntity::GetSharedMembers(result);
    
    result.Add("Celeste::CS03_OshiroBreakdown::creatures", this->creatures);
    result.Add("Celeste::CS03_OshiroBreakdown::creatureHomes", this->creatureHomes);
    result.Add("Celeste::CS03_OshiroBreakdown::oshiro", this->oshiro);
    result.Add("Celeste::CS03_OshiroBreakdown::player", this->player);
    result.Add("Celeste::CS03_OshiroBreakdown::origin", this->origin);
}
#endif

} // namespace Celeste
