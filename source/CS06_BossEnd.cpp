#include "CS06_BossEnd.h"

#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/math.h>
#include <system/collections/ienumerator_ng.h>
#include <cstdint>

#include "Tags.h"
#include "SoundSource.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "PlayerSprite.h"
#include "Player.h"
#include "NPC06_Badeline_Crying.h"
#include "Monocle/VirtualButton.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Monocle/Atlas.h"
#include "LevelUpEffect.h"
#include "Level.h"
#include "Input.h"
#include "HiresRenderer.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "FinalBossStarfield.h"
#include "Facings.h"
#include "Audio.h"


using namespace FMOD::Studio;
using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1944678158u, ::Celeste::CS06_BossEnd, ThisTypeBaseTypesInfo);

const System::String CS06_BossEnd::Flag = u"badeline_connection";

CS06_BossEnd::CS06_BossEnd(System::SharedPtr<Player> player, System::SharedPtr<NPC06_Badeline_Crying> badeline)
    : CutsceneEntity(true, false), fade(0), pictureFade(0), pictureGlow(0), waitForKeyPress(false), timer(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Celeste::CutsceneEntity::set_Tag(BitTag::to_Int32(Tags::HUD));
    this->player = player;
    this->badeline = badeline;
}

void CS06_BossEnd::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Cutscene(level), true));
}

System::SharedPtr<System::Collections::IEnumerator> CS06_BossEnd::Cutscene(System::SharedPtr<Celeste::Level> level)
{
    this->player->StateMachine->set_State(11);
    this->player->StateMachine->Locked = true;
    while (!this->player->OnGround(1))
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->player->Facing = Celeste::Facings::Right;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    System::SharedPtr<Celeste::Level> level2 = Monocle::Entity::SceneAs<System::SharedPtr<Celeste::Level> >();
    level2->Session->Audio->Music->Event = u"event:/music/lvl6/badeline_acoustic";
    level2->Session->Audio->Apply(false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return Textbox.Say ("ch6_boss_ending", new Func<IEnumerator>[] {
    	new Func<IEnumerator> (this.StartMusic),
    	new Func<IEnumerator> (this.PlayerHug),
    	new Func<IEnumerator> (this.BadelineCalmDown)
    });
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    while ((this->fade += Engine::get_DeltaTime()) < 1.f)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->picture = GFX::Portraits->idx_get(u"hug1");
    this->sfx = Audio::Play(u"event:/game/06_reflection/hug_image_1");
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.PictureFade (1f, 1f);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.WaitForPress ();
    
    this->sfx = Audio::Play(u"event:/game/06_reflection/hug_image_2");
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.PictureFade (0f, 0.5f);
    
    this->picture = GFX::Portraits->idx_get(u"hug2");
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.PictureFade (1f, 1f);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.WaitForPress ();
    
    this->sfx = Audio::Play(u"event:/game/06_reflection/hug_image_3");
    while ((this->pictureGlow += Engine::get_DeltaTime() / 2.f) < 1.f)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.PictureFade (0f, 0.5f);
    
    while ((this->fade -= Engine::get_DeltaTime() * 12.f) > 0.f)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    level->Session->Audio->Music->Param(u"levelup", 1.f);
    level->Session->Audio->Apply(false);
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->badeline->TurnWhite(1.f), true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    this->player->Sprite->Play(u"idle", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkToExact ((int)this.player.X - 8, true, 1f, false);
    
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->CenterCameraOnPlayer(), true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.badeline.Disperse ();
    
    (System::AsCast<Celeste::Level>(Celeste::CutsceneEntity::get_Scene()))->Session->SetFlag(u"badeline_connection", true);
    level->Flash(Microsoft::Xna::Framework::Color::get_White(), false);
    level->Session->Inventory->Dashes = 2;
    this->badeline->RemoveSelf();
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    level->Add(System::MakeObject<LevelUpEffect>(this->player->Position));
    Input::Rumble(Celeste::RumbleStrength::Light, Celeste::RumbleLength::Medium);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 2f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return level.ZoomBack (0.5f);
    
    Celeste::CutsceneEntity::EndCutscene(level, true);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS06_BossEnd::StartMusic()
{
    System::SharedPtr<Celeste::Level> level = Monocle::Entity::SceneAs<System::SharedPtr<Celeste::Level> >();
    level->Session->Audio->Music->Event = u"event:/music/lvl6/badeline_acoustic";
    level->Session->Audio->Apply(false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS06_BossEnd::PlayerHug()
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Level->ZoomTo(this->badeline->get_Center() + Microsoft::Xna::Framework::Vector2(0.f, -24.f) - this->Level->Camera->Position, 2.f, 0.5f), true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.6f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkToExact ((int)this.badeline.X - 10, false, 1f, false);
    
    this->player->Facing = Celeste::Facings::Right;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    this->player->DummyAutoAnimate = false;
    this->player->Sprite->Play(u"hug", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS06_BossEnd::BadelineCalmDown()
{
    Audio::SetParameter(Audio::get_CurrentAmbienceEventInstance(), u"postboss", 0.f);
    this->badeline->LoopingSfx->Param(u"end", 1.f);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    this->badeline->Sprite->Play(u"scaredTransition", false, false);
    Input::Rumble(Celeste::RumbleStrength::Light, Celeste::RumbleLength::Long);
    System::SharedPtr<FinalBossStarfield> bossBg = this->Level->Background->Get<System::SharedPtr<FinalBossStarfield> >();
    if (bossBg != nullptr)
    {
        while (bossBg->Alpha > 0.f)
        {
            bossBg->Alpha -= Engine::get_DeltaTime();
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1.5f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS06_BossEnd::CenterCameraOnPlayer()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    Microsoft::Xna::Framework::Vector2 from = this->Level->ZoomFocusPoint;
    Microsoft::Xna::Framework::Vector2 to = Microsoft::Xna::Framework::Vector2((float)(this->Level->get_Bounds().get_Left() + 580), (float)(this->Level->get_Bounds().get_Top() + 124)) - this->Level->Camera->Position;
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime())
    {
        this->Level->ZoomFocusPoint = from + (to - from) * Ease::SineInOut(p);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS06_BossEnd::PictureFade(float to, float duration /* = 1.f*/)
{
    while ((this->pictureFade = Calc::Approach(this->pictureFade, to, Engine::get_DeltaTime() / duration)) != to)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS06_BossEnd::WaitForPress()
{
    this->waitForKeyPress = true;
    while (!Input::MenuConfirm->get_Pressed())
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->waitForKeyPress = false;
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS06_BossEnd::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    if (this->WasSkipped && this->sfx != nullptr)
    {
        Audio::Stop(this->sfx, true);
    }
    Audio::SetParameter(Audio::get_CurrentAmbienceEventInstance(), u"postboss", 0.f);
    level->ResetZoom();
    level->Session->Inventory->Dashes = 2;
    level->Session->Audio->Music->Event = u"event:/music/lvl6/badeline_acoustic";
    if (this->WasSkipped)
    {
        level->Session->Audio->Music->Param(u"levelup", 2.f);
    }
    level->Session->Audio->Apply(false);
    if (this->WasSkipped)
    {
        level->Add(System::MakeObject<LevelUpEffect>(this->player->Position));
    }
    this->player->DummyAutoAnimate = true;
    this->player->StateMachine->Locked = false;
    this->player->StateMachine->set_State(0);
    System::SharedPtr<FinalBossStarfield> finalBossStarfield = this->Level->Background->Get<System::SharedPtr<FinalBossStarfield> >();
    if (finalBossStarfield != nullptr)
    {
        finalBossStarfield->Alpha = 0.f;
    }
    this->badeline->RemoveSelf();
    level->Session->SetFlag(u"badeline_connection", true);
}

void CS06_BossEnd::Update()
{
    this->timer += Engine::get_DeltaTime();
    Celeste::CutsceneEntity::Update();
}

void CS06_BossEnd::Render()
{
    if (this->fade > 0.f)
    {
        Draw::Rect(-10.f, -10.f, 1940.f, 1100.f, Microsoft::Xna::Framework::Color::get_Black() * Ease::CubeOut(this->fade) * 0.8f);
        if (this->picture != nullptr && this->pictureFade > 0.f)
        {
            float num = Ease::CubeOut(this->pictureFade);
            Microsoft::Xna::Framework::Vector2 position(960.f, 540.f);
            float scale = 1.f + (1.f - num) * 0.025f;
            this->picture->DrawCentered(position, Microsoft::Xna::Framework::Color::get_White() * Ease::CubeOut(this->pictureFade), scale, 0.f);
            if (this->pictureGlow > 0.f)
            {
                GFX::Portraits->idx_get(u"hug-light2a")->DrawCentered(position, Microsoft::Xna::Framework::Color::get_White() * Ease::CubeOut(this->pictureFade * this->pictureGlow), scale);
                GFX::Portraits->idx_get(u"hug-light2b")->DrawCentered(position, Microsoft::Xna::Framework::Color::get_White() * Ease::CubeOut(this->pictureFade * this->pictureGlow), scale);
                GFX::Portraits->idx_get(u"hug-light2c")->DrawCentered(position, Microsoft::Xna::Framework::Color::get_White() * Ease::CubeOut(this->pictureFade * this->pictureGlow), scale);
                HiresRenderer::EndRender();
                HiresRenderer::BeginRender(Microsoft::Xna::Framework::Graphics::BlendState::Additive, nullptr);
                GFX::Portraits->idx_get(u"hug-light2a")->DrawCentered(position, Microsoft::Xna::Framework::Color::get_White() * Ease::CubeOut(this->pictureFade * this->pictureGlow), scale);
                GFX::Portraits->idx_get(u"hug-light2b")->DrawCentered(position, Microsoft::Xna::Framework::Color::get_White() * Ease::CubeOut(this->pictureFade * this->pictureGlow), scale);
                GFX::Portraits->idx_get(u"hug-light2c")->DrawCentered(position, Microsoft::Xna::Framework::Color::get_White() * Ease::CubeOut(this->pictureFade * this->pictureGlow), scale);
                HiresRenderer::EndRender();
                HiresRenderer::BeginRender(nullptr, nullptr);
            }
            if (this->waitForKeyPress)
            {
                GFX::Gui->idx_get(u"textboxbutton")->DrawCentered(Microsoft::Xna::Framework::Vector2(1520.f, (float)(880 + ((System::Math::Modulus(this->timer,1.f) < 0.25f) ? 6 : 0))));
            }
        }
    }
}

CS06_BossEnd::~CS06_BossEnd()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS06_BossEnd::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CutsceneEntity::GetSharedMembers(result);
    
    result.Add("Celeste::CS06_BossEnd::player", this->player);
    result.Add("Celeste::CS06_BossEnd::badeline", this->badeline);
    result.Add("Celeste::CS06_BossEnd::picture", this->picture);
    result.Add("Celeste::CS06_BossEnd::sfx", this->sfx);
}
#endif

} // namespace Celeste
