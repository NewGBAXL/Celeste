#include "CS10_HubIntro.h"

#include <system/setters_wrap.h>
#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/comparison.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator_ng.h>
#include <system/collections/ienumerator.h>
#include <system/action.h>
#include <functional>
#include <cstdint>

#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "PlayerSprite.h"
#include "Player.h"
#include "Monocle/StateMachine.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/EntityList.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Coroutine.h"
#include "LockBlock.h"
#include "Level.h"
#include "Input.h"
#include "Holdable.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "Booster.h"
#include "BirdNPC.h"
#include "Audio.h"


using namespace FMOD::Studio;
using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2887836983u, ::Celeste::CS10_HubIntro::Bird, ThisTypeBaseTypesInfo);

void CS10_HubIntro::Bird::_anonymous_method_0(System::SharedPtr<CS10_HubIntro::Bird> self, System::String spr)
{
    BirdNPC::FlapSfxCheck(this->sprite);
}

CS10_HubIntro::Bird::Bird(Microsoft::Xna::Framework::Vector2 position)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Position = position;
    Monocle::Entity::set_Depth(-8500);
    Monocle::Entity::Add(this->sprite = GFX::SpriteBank->Create(u"bird"));
    this->sprite->Play(u"hover", false, false);
    this->sprite->OnFrameChange = std::bind(&CS10_HubIntro::Bird::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1);
}

System::SharedPtr<System::Collections::IEnumerator> CS10_HubIntro::Bird::IdleRoutine()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS10_HubIntro::Bird::FlyAwayRoutine()
{
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
    this->sfx = Audio::Play(u"event:/new_content/game/10_farewell/bird_fly_uptonext", this->Position);
    this->sprite->Play(u"flyup", false, false);
    float spd = -32.f;
    while (Monocle::Entity::get_Y() > (float)(level->get_Bounds().get_Top() - 32))
    {
        spd -= 400.f * Engine::get_DeltaTime();
        System::setter_add_wrap(static_cast<Entity*>(this), &Entity::get_Y, &Entity::set_Y, spd * Engine::get_DeltaTime());
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

CS10_HubIntro::Bird::~Bird()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS10_HubIntro::Bird::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::CS10_HubIntro::Bird::sfx", this->sfx);
    result.Add("Celeste::CS10_HubIntro::Bird::sprite", this->sprite);
}
#endif


RTTI_INFO_IMPL_HASH(3831241246u, ::Celeste::CS10_HubIntro, ThisTypeBaseTypesInfo);

const System::String CS10_HubIntro::Flag = u"hub_intro";
const float CS10_HubIntro::BirdOffset = 190.f;

CS10_HubIntro::CS10_HubIntro(System::SharedPtr<Monocle::Scene> scene, System::SharedPtr<Player> player)
    : CutsceneEntity(true, false)
    , sfxs(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<EventInstance>>>())
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->player = player;
    this->spawn = (System::AsCast<Celeste::Level>(scene))->GetSpawnPoint(player->Position);
    this->locks = scene->get_Entities()->FindAll<System::SharedPtr<LockBlock> >();
    this->locks->Sort(static_cast<System::Comparison<System::SharedPtr<LockBlock>>>(static_cast<std::function<int32_t(System::SharedPtr<LockBlock> a, System::SharedPtr<LockBlock> b)>>([](System::SharedPtr<LockBlock> a, System::SharedPtr<LockBlock> b) -> int32_t
    {
        return (int32_t)(a->get_Y() - b->get_Y());
    })), true);
    
    {
        auto lockBlock_enumerator = (this->locks)->GetEnumerator();
        while (lockBlock_enumerator->MoveNext())
        {
            auto&& lockBlock = lockBlock_enumerator->get_Current();
            
            lockBlock->Visible = false;
        }
    }
    this->booster = scene->get_Entities()->FindFirst<System::SharedPtr<Booster> >();
    if (this->booster != nullptr)
    {
        this->booster->Visible = false;
    }
}

void CS10_HubIntro::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Cutscene(level), true));
}

System::SharedPtr<System::Collections::IEnumerator> CS10_HubIntro::Cutscene(System::SharedPtr<Celeste::Level> level)
{
    if (this->player->get_Holding() != nullptr)
    {
        this->player->Throw();
    }
    this->player->StateMachine->set_State(11);
    this->player->ForceCameraUpdate = true;
    while (!this->player->OnGround(1))
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->player->ForceCameraUpdate = false;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    this->player->DummyAutoAnimate = false;
    this->player->Sprite->Play(u"lookUp", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    level->Add(this->bird = System::MakeObject<CS10_HubIntro::Bird>(Microsoft::Xna::Framework::Vector2(this->spawn.X, (float)level->get_Bounds().get_Top() + 190.f)));
    Audio::Play(u"event:/new_content/game/10_farewell/bird_camera_pan_up");
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return CutsceneEntity.CameraTo (new Vector2 (this.spawn.X - 160f, (float)level.Bounds.Top + 190f - 90f), 2f, Ease.CubeInOut, 0f);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.bird.IdleRoutine ();
    
    Monocle::Entity::Add(System::MakeObject<Coroutine>(CutsceneEntity::CameraTo(Microsoft::Xna::Framework::Vector2(level->Camera->X, (float)level->get_Bounds().get_Top()), 0.8f, Ease::CubeInOut, 0.1f), true));
    Input::Rumble(Celeste::RumbleStrength::Light, Celeste::RumbleLength::Long);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.bird.FlyAwayRoutine ();
    
    this->bird->RemoveSelf();
    this->bird.reset();
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    float duration = 6.f;
    System::String sfx = System::String(u"event:/new_content/game/10_farewell/locked_door_appear_1").Substring(0, System::String(u"event:/new_content/game/10_farewell/locked_door_appear_1").get_Length() - 1);
    int32_t doorIndex = 1;
    Monocle::Entity::Add(System::MakeObject<Coroutine>(CutsceneEntity::CameraTo(Microsoft::Xna::Framework::Vector2(level->Camera->X, (float)(level->get_Bounds().get_Bottom() - 180)), duration, Ease::SineInOut, 0.f), true));
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Level->ZoomTo(Microsoft::Xna::Framework::Vector2(160.f, 90.f), 1.5f, duration), true));
    for (float t = 0.f; t < duration; t += Engine::get_DeltaTime())
    {
        
        {
            auto lockBlock_enumerator = (this->locks)->GetEnumerator();
            while (lockBlock_enumerator->MoveNext())
            {
                auto&& lockBlock = lockBlock_enumerator->get_Current();
                
                if (!lockBlock->Visible && level->Camera->Y + 90.f > lockBlock->get_Y() - 20.f)
                {
                    this->sfxs->Add(Audio::Play(sfx + doorIndex, lockBlock->get_Center()));
                    lockBlock->Appear();
                    Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Medium);
                    int32_t num = doorIndex;
                    doorIndex = num + 1;
                }
            }
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    sfx.reset();
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    if (this->booster != nullptr)
    {
        Input::Rumble(Celeste::RumbleStrength::Light, Celeste::RumbleLength::Medium);
        this->booster->Appear();
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.3f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Level.ZoomBack (0.3f);
    
    Celeste::CutsceneEntity::EndCutscene(level, true);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS10_HubIntro::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    if (this->WasSkipped)
    {
        
        {
            auto instance_enumerator = (this->sfxs)->GetEnumerator();
            while (instance_enumerator->MoveNext())
            {
                auto&& instance = instance_enumerator->get_Current();
                
                Audio::Stop(instance, true);
            }
        }
        if (this->bird != nullptr)
        {
            Audio::Stop(this->bird->sfx, true);
        }
    }
    
    {
        auto lockBlock_enumerator = (this->locks)->GetEnumerator();
        while (lockBlock_enumerator->MoveNext())
        {
            auto&& lockBlock = lockBlock_enumerator->get_Current();
            
            lockBlock->Visible = true;
        }
    }
    if (this->booster != nullptr)
    {
        this->booster->Visible = true;
    }
    if (this->bird != nullptr)
    {
        this->bird->RemoveSelf();
    }
    if (this->WasSkipped)
    {
        this->player->Position = this->spawn;
    }
    this->player->Speed = Microsoft::Xna::Framework::Vector2::get_Zero();
    this->player->DummyAutoAnimate = true;
    this->player->ForceCameraUpdate = false;
    this->player->StateMachine->set_State(0);
    level->Camera->Y = (float)(level->get_Bounds().get_Bottom() - 180);
    level->Session->SetFlag(u"hub_intro", true);
    level->ResetZoom();
}

CS10_HubIntro::~CS10_HubIntro()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS10_HubIntro::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CutsceneEntity::GetSharedMembers(result);
    
    result.Add("Celeste::CS10_HubIntro::player", this->player);
    result.Add("Celeste::CS10_HubIntro::locks", this->locks);
    result.Add("Celeste::CS10_HubIntro::booster", this->booster);
    result.Add("Celeste::CS10_HubIntro::bird", this->bird);
    result.Add("Celeste::CS10_HubIntro::spawn", this->spawn);
    result.Add("Celeste::CS10_HubIntro::sfxs", this->sfxs);
}
#endif

} // namespace Celeste
