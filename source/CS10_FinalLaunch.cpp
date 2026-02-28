#include "CS10_FinalLaunch.h"

#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/math.h>
#include <system/details/lambda_capture_holder.h>
#include <system/default.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator_ng.h>
#include <system/collections/ienumerator.h>
#include <system/action.h>
#include <functional>

#include "Strawberry.h"
#include "ScreenWipe.h"
#include "Player.h"
#include "Parallax.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Sprite.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Camera.h"
#include "Level.h"
#include "Leader.h"
#include "Follower.h"
#include "FMOD/Studio/STOP_MODE.h"
#include "FMOD/Studio/EventInstance.h"
#include "FMOD/RESULT.h"
#include "FadeWipe.h"
#include "BlackholeBG.h"
#include "BirdNPC.h"
#include "BadelineBoost.h"
#include "Audio.h"


using namespace FMOD::Studio;
using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(4278059298u, ::Celeste::CS10_FinalLaunch, ThisTypeBaseTypesInfo);

CS10_FinalLaunch::CS10_FinalLaunch(System::SharedPtr<Player> player, System::SharedPtr<BadelineBoost> boost, bool sayDialog /* = true*/)
    : CutsceneEntity(false, false), fadeToWhite(0), timer(0), hasGolden(false), sayDialog(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->player = player;
    this->boost = boost;
    this->sayDialog = sayDialog;
    Celeste::CutsceneEntity::set_Depth(10010);
}

void CS10_FinalLaunch::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    Audio::SetMusic(nullptr, true, true);
    ScreenWipe::WipeColor = Microsoft::Xna::Framework::Color::get_White();
    
    {
        auto follower_enumerator = (this->player->Leader->Followers)->GetEnumerator();
        while (follower_enumerator->MoveNext())
        {
            auto&& follower = follower_enumerator->get_Current();
            
            System::SharedPtr<Strawberry> strawberry = System::AsCast<Celeste::Strawberry>(follower->get_Entity());
            if (strawberry != nullptr && strawberry->get_Golden())
            {
                this->hasGolden = true;
                break;
            }
        }
    }
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Cutscene(), true));
}

System::SharedPtr<System::Collections::IEnumerator> CS10_FinalLaunch::Cutscene()
{
    Engine::TimeRate = 1.f;
    this->boost->Active = false;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    if (this->sayDialog)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return Textbox.Say ("CH9_LAST_BOOST", new Func<IEnumerator>[0]);
        
    }
    else
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.152f;
        
    }
    this->cameraOffset = Microsoft::Xna::Framework::Vector2(0.f, -20.f);
    this->boost->Active = true;
    this->player->EnforceLevelBounds = false;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    System::SharedPtr<BlackholeBG> blackholeBG = this->Level->Background->Get<System::SharedPtr<BlackholeBG> >();
    blackholeBG->Direction = -2.5f;
    blackholeBG->SnapStrength(this->Level, Celeste::BlackholeBG::Strengths::High);
    blackholeBG->CenterOffset.Y = 100.f;
    blackholeBG->OffsetOffset.Y = -50.f;
    Monocle::Entity::Add(this->wave = System::MakeObject<Coroutine>(this->WaveCamera(), true));
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->BirdRoutine(0.8f), true));
    this->Level->Add(this->streaks = System::MakeObject<AscendManager::Streaks>(nullptr));
    float p;
    for (p = 0.f; p < 1.f; p += Engine::get_DeltaTime() / 12.f)
    {
        this->fadeToWhite = p;
        this->streaks->Alpha = p;
        
        {
            auto parallax_enumerator = (this->Level->Foreground->GetEach<System::SharedPtr<Parallax> >(u"blackhole"))->GetEnumerator();
            while (parallax_enumerator->MoveNext())
            {
                auto&& parallax = parallax_enumerator->get_Current();
                
                parallax->FadeAlphaMultiplier = 1.f - p;
            }
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    while (this->bird != nullptr)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    System::SharedPtr<FadeWipe> wipe = System::MakeObject<FadeWipe>(this->Level, false, static_cast<System::Action<>>(nullptr));
    wipe->Duration = 4.f;
    ScreenWipe::WipeColor = Microsoft::Xna::Framework::Color::get_White();
    if (!this->hasGolden)
    {
        Audio::SetMusic(u"event:/new_content/music/lvl10/granny_farewell", true, true);
    }
    p = this->cameraOffset.Y;
    int32_t to = 180;
    for (float p2 = 0.f; p2 < 1.f; p2 += Engine::get_DeltaTime() / 2.f)
    {
        this->cameraOffset.Y = p + ((float)to - p) * Ease::BigBackIn(p2);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    while (wipe->Percent < 1.f)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    Celeste::CutsceneEntity::EndCutscene(this->Level, true);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS10_FinalLaunch::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    System::Details::LambdaCaptureHolder<System::SharedPtr<Celeste::Level>> _lch_level = level;
    System::SharedPtr<Celeste::Level>& _level = _lch_level.GetCapture();
    if (this->WasSkipped && this->boost != nullptr && this->boost->Ch9FinalBoostSfx != nullptr)
    {
        this->boost->Ch9FinalBoostSfx->stop(FMOD::Studio::STOP_MODE::ALLOWFADEOUT);
        this->boost->Ch9FinalBoostSfx->release();
    }
    System::Details::LambdaCaptureHolder<System::String> _lch_nextLevelName = u"end-granny";
    System::String &nextLevelName = _lch_nextLevelName.GetCapture();
    System::Details::LambdaCaptureHolder<Player::IntroTypes> _lch_nextLevelIntro = Celeste::Player::IntroTypes::Transition;
    Player::IntroTypes &nextLevelIntro = _lch_nextLevelIntro.GetCapture();
    if (this->hasGolden)
    {
        nextLevelName = u"end-golden";
        nextLevelIntro = Celeste::Player::IntroTypes::Jump;
    }
    this->player->Active = true;
    this->player->Speed = Microsoft::Xna::Framework::Vector2::get_Zero();
    this->player->EnforceLevelBounds = true;
    this->player->StateMachine->set_State(0);
    this->player->DummyFriction = true;
    this->player->DummyGravity = true;
    this->player->DummyAutoAnimate = true;
    this->player->ForceCameraUpdate = false;
    Engine::TimeRate = 1.f;
    auto self = System::SharedPtr<CS10_FinalLaunch>(this);
    this->Level->OnEndOfFrame.connect(static_cast<std::function<void()>>([_lch_nextLevelName, &nextLevelName, _lch_nextLevelIntro, &nextLevelIntro, _lch_level, &_level, self]() -> void
    {
        self->Level->TeleportTo(self->player, nextLevelName, nextLevelIntro, nullptr);
        if (self->hasGolden)
        {
            if (self->Level->Wipe != nullptr)
            {
                self->Level->Wipe->Cancel();
            }
            self->Level->SnapColorGrade(u"golden");
            System::MakeObject<FadeWipe>(_level, true, static_cast<System::Action<>>(nullptr))->Duration = 2.f;
            ScreenWipe::WipeColor = Microsoft::Xna::Framework::Color::get_White();
        }
    }));
}

System::SharedPtr<System::Collections::IEnumerator> CS10_FinalLaunch::WaveCamera()
{
    float timer = 0.f;
    for (; ; )
    {
        this->cameraWaveOffset.X = (float)System::Math::Sin((double)timer) * 16.f;
        this->cameraWaveOffset.Y = (float)System::Math::Sin((double)(timer * 0.5f)) * 16.f + (float)System::Math::Sin((double)(timer * 0.25f)) * 8.f;
        timer += Engine::get_DeltaTime() * 2.f;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS10_FinalLaunch::BirdRoutine(float delay)
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return delay;
    
    this->Level->Add(this->bird = System::MakeObject<BirdNPC>(Microsoft::Xna::Framework::Vector2::get_Zero(), Celeste::BirdNPC::Modes::None));
    this->bird->Sprite->Play(u"flyupIdle", false, false);
    Microsoft::Xna::Framework::Vector2 vector = Microsoft::Xna::Framework::Vector2(320.f, 180.f) / 2.f;
    Microsoft::Xna::Framework::Vector2 topCenter(vector.X, 0.f);
    Microsoft::Xna::Framework::Vector2 value(vector.X, 180.f);
    Microsoft::Xna::Framework::Vector2 from = value + Microsoft::Xna::Framework::Vector2(40.f, 40.f);
    Microsoft::Xna::Framework::Vector2 to = vector + Microsoft::Xna::Framework::Vector2(-32.f, -24.f);
    for (float t = 0.f; t < 1.f; t += Engine::get_DeltaTime() / 4.f)
    {
        this->birdScreenPosition = from + (to - from) * Ease::BackOut(t);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->bird->Sprite->Play(u"flyupRoll", false, false);
    for (float t = 0.f; t < 1.f; t += Engine::get_DeltaTime() / 2.f)
    {
        this->birdScreenPosition = to + Microsoft::Xna::Framework::Vector2(64.f, 0.f) * Ease::CubeInOut(t);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    from = System::Default<Microsoft::Xna::Framework::Vector2>();
    to = System::Default<Microsoft::Xna::Framework::Vector2>();
    to = this->birdScreenPosition;
    from = topCenter + Microsoft::Xna::Framework::Vector2(-40.f, -100.f);
    bool playedAnim = false;
    for (float t = 0.f; t < 1.f; t += Engine::get_DeltaTime() / 4.f)
    {
        if (t >= 0.35f && !playedAnim)
        {
            this->bird->Sprite->Play(u"flyupRoll", false, false);
            playedAnim = true;
        }
        this->birdScreenPosition = to + (from - to) * Ease::BigBackIn(t);
        this->birdScreenPosition.X = this->birdScreenPosition.X + t * 32.f;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->bird->RemoveSelf();
    this->bird.reset();
    to = System::Default<Microsoft::Xna::Framework::Vector2>();
    from = System::Default<Microsoft::Xna::Framework::Vector2>();
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS10_FinalLaunch::Update()
{
    Celeste::CutsceneEntity::Update();
    this->timer += Engine::get_DeltaTime();
    if (this->bird != nullptr)
    {
        this->bird->Position = this->Level->Camera->Position + this->birdScreenPosition;
        System::SharedPtr<BirdNPC> birdNPC = this->bird;
        birdNPC->Position.X = birdNPC->Position.X + (float)System::Math::Sin((double)this->timer) * 4.f;
        System::SharedPtr<BirdNPC> birdNPC2 = this->bird;
        birdNPC2->Position.Y = birdNPC2->Position.Y + ((float)System::Math::Sin((double)(this->timer * 0.1f)) * 4.f + (float)System::Math::Sin((double)(this->timer * 0.25f)) * 4.f);
    }
    this->Level->CameraOffset = this->cameraOffset + this->cameraWaveOffset;
}

void CS10_FinalLaunch::Render()
{
    System::SharedPtr<Camera> camera = this->Level->Camera;
    Draw::Rect(camera->get_X() - 1.f, camera->get_Y() - 1.f, 322.f, 322.f, Microsoft::Xna::Framework::Color::get_White() * this->fadeToWhite);
}

CS10_FinalLaunch::~CS10_FinalLaunch()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS10_FinalLaunch::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CutsceneEntity::GetSharedMembers(result);
    
    result.Add("Celeste::CS10_FinalLaunch::player", this->player);
    result.Add("Celeste::CS10_FinalLaunch::boost", this->boost);
    result.Add("Celeste::CS10_FinalLaunch::bird", this->bird);
    result.Add("Celeste::CS10_FinalLaunch::birdScreenPosition", this->birdScreenPosition);
    result.Add("Celeste::CS10_FinalLaunch::streaks", this->streaks);
    result.Add("Celeste::CS10_FinalLaunch::cameraWaveOffset", this->cameraWaveOffset);
    result.Add("Celeste::CS10_FinalLaunch::cameraOffset", this->cameraOffset);
    result.Add("Celeste::CS10_FinalLaunch::wave", this->wave);
}
#endif

} // namespace Celeste
