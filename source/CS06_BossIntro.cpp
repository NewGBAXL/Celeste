#include "CS06_BossIntro.h"

#include <system/collections/ienumerator_ng.h>
#include <cstdint>

#include "Player.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Coroutine.h"
#include "Level.h"
#include "FMOD/Studio/EventInstance.h"
#include "FinalBoss.h"
#include "Facings.h"
#include "BadelineAutoAnimator.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3607845023u, ::Celeste::CS06_BossIntro, ThisTypeBaseTypesInfo);

const System::String CS06_BossIntro::Flag = u"boss_intro";

CS06_BossIntro::CS06_BossIntro(float playerTargetX, System::SharedPtr<Player> player, System::SharedPtr<FinalBoss> boss)
    : CutsceneEntity(true, false), playerTargetX(0)
{
    this->player = player;
    this->boss = boss;
    this->playerTargetX = playerTargetX;
    this->bossEndPosition = boss->Position + Microsoft::Xna::Framework::Vector2(0.f, -16.f);
}

void CS06_BossIntro::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Cutscene(level), true));
}

System::SharedPtr<System::Collections::IEnumerator> CS06_BossIntro::Cutscene(System::SharedPtr<Celeste::Level> level)
{
    this->player->StateMachine->set_State(11);
    this->player->StateMachine->Locked = true;
    while (!this->player->get_Dead())
    {
        if (this->player->OnGround(1))
        {
            break;
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    while (this->player->get_Dead())
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->player->Facing = Celeste::Facings::Right;
    Monocle::Entity::Add(System::MakeObject<Coroutine>(CutsceneEntity::CameraTo(Microsoft::Xna::Framework::Vector2((this->player->get_X() + this->boss->get_X()) / 2.f - 160.f, (float)(level->get_Bounds().get_Bottom() - 180)), 1.f, static_cast<Ease::Easer>(nullptr), 0.f), true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    if (!this->player->get_Dead())
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.player.DummyWalkToExact ((int)(this.playerTargetX - 8f), false, 1f, false);
        
    }
    this->player->Facing = Celeste::Facings::Right;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return Textbox.Say ("ch6_boss_start", new Func<IEnumerator>[] {
    	new Func<IEnumerator> (this.BadelineFloat),
    	new Func<IEnumerator> (this.PlayerStepForward)
    });
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return level.ZoomBack (0.5f);
    
    Celeste::CutsceneEntity::EndCutscene(level, true);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS06_BossIntro::BadelineFloat()
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Level->ZoomTo(Microsoft::Xna::Framework::Vector2(170.f, 110.f), 2.f, 1.f), true));
    Audio::Play(u"event:/char/badeline/boss_prefight_getup", this->boss->Position);
    this->boss->Sitting = false;
    this->boss->NormalSprite->Play(u"fallSlow", false, false);
    this->boss->NormalSprite->Scale->X = -1.f;
    this->boss->Add(this->animator = System::MakeObject<BadelineAutoAnimator>());
    float fromY = this->boss->get_Y();
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() * 4.f)
    {
        this->boss->Position.Y = Microsoft::Xna::Framework::MathHelper::Lerp(fromY, this->bossEndPosition.Y, Ease::CubeInOut(p));
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS06_BossIntro::PlayerStepForward()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkToExact ((int)this.player.X + 8, false, 1f, false);
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS06_BossIntro::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    if (this->WasSkipped && this->player != nullptr)
    {
        this->player->set_X(this->playerTargetX);
        while (!this->player->OnGround(1) && this->player->get_Y() < (float)level->get_Bounds().get_Bottom())
        {
            System::SharedPtr<Player> player = this->player;
            float y = player->get_Y();
            player->set_Y(y + 1.f);
        }
    }
    this->player->StateMachine->Locked = false;
    this->player->StateMachine->set_State(0);
    this->boss->Position = this->bossEndPosition;
    if (this->boss->NormalSprite != nullptr)
    {
        this->boss->NormalSprite->Scale->X = -1.f;
        this->boss->NormalSprite->Play(u"laugh", false, false);
    }
    this->boss->Sitting = false;
    if (this->animator != nullptr)
    {
        this->boss->Remove(this->animator);
    }
    level->Session->SetFlag(u"boss_intro", true);
}

CS06_BossIntro::~CS06_BossIntro()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS06_BossIntro::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CutsceneEntity::GetSharedMembers(result);
    
    result.Add("Celeste::CS06_BossIntro::player", this->player);
    result.Add("Celeste::CS06_BossIntro::boss", this->boss);
    result.Add("Celeste::CS06_BossIntro::bossEndPosition", this->bossEndPosition);
    result.Add("Celeste::CS06_BossIntro::animator", this->animator);
}
#endif

} // namespace Celeste
