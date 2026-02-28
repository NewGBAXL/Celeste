#include "CS10_Ending.h"

#include <system/version.h>
#include <system/timespan.h>
#include <system/scope_guard.h>
#include <system/primitive_types.h>
#include <system/object_ext.h>
#include <system/linq/enumerable.h>
#include <system/io/path.h>
#include <system/default.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator_ng.h>
#include <system/collections/ienumerator.h>
#include <system/collections/ienumerable.h>
#include <system/action.h>
#include <functional>

#include "Textbox.h"
#include "Tags.h"
#include "SpeedrunType.h"
#include "SpeedrunTimerDisplay.h"
#include "Settings.h"
#include "ScreenWipe.h"
#include "SaveData.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "PlayerSprite.h"
#include "Player.h"
#include "Monocle/VirtualButton.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/EntityList.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Coroutine.h"
#include "Monocle/ComponentList.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Monocle/Atlas.h"
#include "Monocle/Alarm.h"
#include "LevelEndingHook.h"
#include "Level.h"
#include "Language.h"
#include "Input.h"
#include "FMOD/Studio/EventInstance.h"
#include "Dialog.h"
#include "Celeste.h"
#include "Audio.h"
#include "AreaComplete.h"


using namespace FMOD::Studio;
using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3005010670u, ::Celeste::CS10_Ending, ThisTypeBaseTypesInfo);

const int32_t CS10_Ending::FPS = 12;
const float CS10_Ending::DELAY = 0.083333336f;
const float CS10_Ending::PictureIdleScale = 0.9f;

void CS10_Ending::_anonymous_method_0(System::SharedPtr<CS10_Ending> self)
{
    Audio::Stop(this->cinIntro, true);
}

CS10_Ending::CS10_Ending(System::SharedPtr<Player> player) : CutsceneEntity(false, true), frame(0), fade(1.f)
    , zoom(1.f), computerFade(0), center(Celeste::Celeste::get_TargetCenter())
    , fadeColor(Microsoft::Xna::Framework::Color::get_White()), speedrunTimerEase(0), showTimer(false)
    , counting(false), timer(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->chapterSpeedrunText = Dialog::Get(u"OPTIONS_SPEEDRUN_CHAPTER", nullptr) + u":";
    this->version = System::ObjectExt::ToString(Celeste::Celeste::Instance->Version);
    
    Celeste::CutsceneEntity::set_Tag(BitTag::to_Int32(Tags::HUD));
    player->StateMachine->set_State(11);
    player->DummyAutoAnimate = false;
    player->Sprite->Rate = 0.f;
    this->RemoveOnSkipped = false;
    Monocle::Entity::Add(System::MakeObject<LevelEndingHook>(static_cast<System::Action<>>(std::bind(&CS10_Ending::_anonymous_method_0, this, System::MakeSharedPtr(this)))));
}

void CS10_Ending::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Awake(scene);
    System::SharedPtr<Celeste::Level> level = System::AsCast<Celeste::Level>(scene);
    level->TimerStopped = true;
    level->TimerHidden = true;
    level->SaveQuitDisabled = true;
    level->PauseLock = true;
    level->AllowHudHide = false;
}

void CS10_Ending::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    Audio::SetAmbience(nullptr, true);
    level->AutoSave();
    this->speedrunTimerChapterString = Calc::ShortGameplayFormat(System::TimeSpan::FromTicks(level->Session->Time));
    this->speedrunTimerFileString = Dialog::FileTime(SaveData::Instance->Time);
    SpeedrunTimerDisplay::CalculateBaseSizes();
    Monocle::Entity::Add(this->cutscene = System::MakeObject<Coroutine>(this->Cutscene(level), true));
}

void CS10_Ending::_anonymous_method_1()
{
    Audio::Play(u"event:/new_content/game/10_farewell/endscene_dial_theo");
}

System::SharedPtr<System::Collections::IEnumerator> CS10_Ending::Cutscene(System::SharedPtr<Celeste::Level> level)
{
    if (level->Wipe != nullptr)
    {
        level->Wipe->Cancel();
    }
    while (level->IsAutoSaving())
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    this->Atlas = Monocle::Atlas::FromAtlas(System::IO::Path::Combine(u"Graphics", u"Atlases", u"Farewell"), Monocle::Atlas::AtlasDataFormat::PackerNoAtlas);
    this->Frames = this->Atlas->GetAtlasSubtextures(u"");
    Monocle::Entity::Add(this->attachment = System::MakeObject<Image>(this->Atlas->idx_get(u"21-window")));
    Monocle::Entity::Add(this->picture = System::MakeObject<Image>(this->Atlas->idx_get(u"21-picture")));
    Monocle::Entity::Add(this->ok = System::MakeObject<Image>(this->Atlas->idx_get(u"21-button")));
    Monocle::Entity::Add(this->cursor = System::MakeObject<Image>(this->Atlas->idx_get(u"21-cursor")));
    this->attachment->Visible = false;
    this->picture->Visible = false;
    this->ok->Visible = false;
    this->cursor->Visible = false;
    level->PauseLock = false;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 2f;
    
    this->cinIntro = Audio::Play(u"event:/new_content/music/lvl10/cinematic/end_intro");
    Audio::SetAmbience(nullptr, true);
    this->counting = true;
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Fade(1.f, 0.f, 4.f, 0.f), true));
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Zoom(1.38f, 1.2f, 4.f, static_cast<Ease::Easer>(nullptr)), true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Loop ("0", 2f);
    
    Input::Rumble(Celeste::RumbleStrength::Climb, Celeste::RumbleLength::TwoSeconds);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Loop ("0,1,1,0,0,1,1,0*8", 2f);
    
    Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Short);
    Audio::SetMusic(u"event:/new_content/music/lvl10/cinematic/end", true, false);
    this->endAmbience = Audio::Play(u"event:/new_content/env/10_endscene");
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Zoom(1.2f, 1.05f, 0.06f, Ease::CubeOut), true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Play ("2-7");
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Loop ("7", 1.5f);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Play ("8-10,10*20");
    
    System::SharedPtr<System::Collections::Generic::List<int32_t>> frameData = this->GetFrameData(u"10-13,13*16,14*28,14-17,14*24");
    float num = (float)(frameData->get_Count() + 3) * 0.083333336f;
    this->fadeColor = Microsoft::Xna::Framework::Color::get_Black();
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Zoom(1.05f, 1.f, num, Ease::Linear), true));
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Fade(0.f, 1.f, num * 0.1f, num * 0.85f), true));
    Monocle::Entity::Add(Alarm::Create(Monocle::Alarm::AlarmMode::Oneshot, static_cast<System::Action<>>(&CS10_Ending::_anonymous_method_1), num, true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Play (frameData);
    
    this->frame = 18;
    this->fade = 1.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Fade (1f, 0f, 1.2f, 0f);
    
    Monocle::Entity::Add(this->talkingLoop = System::MakeObject<Coroutine>(this->Loop(u"18*24,19,19,18*6,20,20", -1.f), true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return Textbox.Say ("CH9_END_CINEMATIC", new Func<IEnumerator>[] {
    	new Func<IEnumerator> (this.ShowPicture)
    });
    
    Audio::SetMusicParam(u"end", 1.f);
    Audio::Play(u"event:/new_content/game/10_farewell/endscene_photo_zoom");
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() / 4.f)
    {
        Audio::SetParameter(this->endAmbience, u"fade", 1.f - p);
        this->computerFade = p;
        this->picture->Scale = Microsoft::Xna::Framework::Vector2::get_One() * (0.9f + 0.100000024f * p);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    Celeste::CutsceneEntity::EndCutscene(level, false);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS10_Ending::ShowPicture()
{
    this->center = Microsoft::Xna::Framework::Vector2(1230.f, 312.f);
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Fade(0.f, 1.f, 0.25f, 0.f), true));
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Zoom(1.f, 1.1f, 0.25f, static_cast<Ease::Easer>(nullptr)), true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    if (this->talkingLoop != nullptr)
    {
        this->talkingLoop->RemoveSelf();
    }
    this->talkingLoop.reset();
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    this->frame = 21;
    this->cursor->Visible = true;
    this->center = Celeste::Celeste::get_TargetCenter();
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Fade(1.f, 0.f, 0.25f, 0.f), true));
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Zoom(1.1f, 1.f, 0.25f, static_cast<Ease::Easer>(nullptr)), true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    Audio::Play(u"event:/new_content/game/10_farewell/endscene_attachment_notify");
    this->attachment->Origin = Celeste::Celeste::get_TargetCenter();
    this->attachment->Position = Celeste::Celeste::get_TargetCenter();
    this->attachment->Visible = true;
    this->attachment->Scale = Microsoft::Xna::Framework::Vector2::get_Zero();
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() / 0.3f)
    {
        this->attachment->Scale.Y = 0.25f + 0.75f * Ease::BigBackOut(p);
        this->attachment->Scale.X = 1.5f - 0.5f * Ease::BigBackOut(p);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    this->ok->Position = Microsoft::Xna::Framework::Vector2(1208.f, 620.f);
    this->ok->Origin = this->ok->Position;
    this->ok->Visible = true;
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() / 0.25f)
    {
        this->ok->Scale.Y = 0.25f + 0.75f * Ease::BigBackOut(p);
        this->ok->Scale.X = 1.5f - 0.5f * Ease::BigBackOut(p);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.8f;
    
    Microsoft::Xna::Framework::Vector2 from = this->cursor->Position;
    Microsoft::Xna::Framework::Vector2 to = from + Microsoft::Xna::Framework::Vector2(-160.f, -190.f);
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() / 0.5f)
    {
        this->cursor->Position = from + (to - from) * Ease::CubeInOut(p);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    from = System::Default<Microsoft::Xna::Framework::Vector2>();
    to = System::Default<Microsoft::Xna::Framework::Vector2>();
    Audio::Play(u"event:/new_content/game/10_farewell/endscene_attachment_click");
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() / 0.25f)
    {
        this->ok->Scale.Y = 1.f - Ease::BigBackIn(p);
        this->ok->Scale.X = 1.f - Ease::BigBackIn(p);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->ok->Visible = false;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    this->picture->Origin = Celeste::Celeste::get_TargetCenter();
    this->picture->Position = Celeste::Celeste::get_TargetCenter();
    this->picture->Visible = true;
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() / 0.4f)
    {
        this->picture->Scale.Y = (0.9f + 0.1f * Ease::BigBackOut(p)) * 0.9f;
        this->picture->Scale.X = (1.1f - 0.1f * Ease::BigBackOut(p)) * 0.9f;
        this->picture->Position = Celeste::Celeste::get_TargetCenter() + Microsoft::Xna::Framework::Vector2::get_UnitY() * 120.f * (1.f - Ease::CubeOut(p));
        this->picture->Color = Microsoft::Xna::Framework::Color::get_White() * p;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->picture->Position = Celeste::Celeste::get_TargetCenter();
    this->attachment->Visible = false;
    to = this->cursor->Position;
    from = Microsoft::Xna::Framework::Vector2(120.f, 30.f);
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() / 0.5f)
    {
        this->cursor->Position = to + (from - to) * Ease::CubeInOut(p);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->cursor->Visible = false;
    to = System::Default<Microsoft::Xna::Framework::Vector2>();
    from = System::Default<Microsoft::Xna::Framework::Vector2>();
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 2f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS10_Ending::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    ScreenWipe::WipeColor = Microsoft::Xna::Framework::Color::get_Black();
    if (Audio::get_CurrentMusicEventInstance() == nullptr)
    {
        Audio::SetMusic(u"event:/new_content/music/lvl10/cinematic/end", true, true);
    }
    Audio::SetMusicParam(u"end", 1.f);
    this->frame = 21;
    this->zoom = 1.f;
    this->fade = 0.f;
    this->fadeColor = Microsoft::Xna::Framework::Color::get_Black();
    this->center = Celeste::Celeste::get_TargetCenter();
    this->picture->Scale = Microsoft::Xna::Framework::Vector2::get_One();
    this->picture->Visible = true;
    this->picture->Position = Celeste::Celeste::get_TargetCenter();
    this->picture->Origin = Celeste::Celeste::get_TargetCenter();
    this->computerFade = 1.f;
    this->attachment->Visible = false;
    this->cursor->Visible = false;
    this->ok->Visible = false;
    Audio::Stop(this->cinIntro, true);
    this->cinIntro.reset();
    Audio::Stop(this->endAmbience, true);
    this->endAmbience.reset();
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Coroutine>>> list = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Coroutine>>>();
    
    {
        auto item_enumerator = (Celeste::CutsceneEntity::get_Components()->GetAll<System::SharedPtr<Coroutine> >())->GetEnumerator();
        while (item_enumerator->MoveNext())
        {
            auto&& item = item_enumerator->get_Current();
            
            list->Add(item);
        }
    }
    
    {
        auto coroutine_enumerator = (list)->GetEnumerator();
        while (coroutine_enumerator->MoveNext())
        {
            auto&& coroutine = coroutine_enumerator->get_Current();
            
            coroutine->RemoveSelf();
        }
    }
    System::SharedPtr<Textbox> textbox = Celeste::CutsceneEntity::get_Scene()->get_Entities()->FindFirst<System::SharedPtr<Textbox> >();
    if (textbox != nullptr)
    {
        textbox->RemoveSelf();
    }
    this->Level->InCutscene = true;
    this->Level->PauseLock = true;
    this->Level->TimerHidden = true;
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->EndingRoutine(), true));
}

System::SharedPtr<System::Collections::IEnumerator> CS10_Ending::EndingRoutine()
{
    this->Level->InCutscene = true;
    this->Level->PauseLock = true;
    this->Level->TimerHidden = true;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    if (Settings::Instance->SpeedrunClock != Celeste::SpeedrunType::Off)
    {
        this->showTimer = true;
    }
    while (!Input::MenuConfirm->get_Pressed())
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    Audio::Play(u"event:/new_content/game/10_farewell/endscene_final_input");
    this->showTimer = false;
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Zoom(1.f, 0.75f, 5.f, Ease::CubeIn), true));
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Fade(0.f, 1.f, 5.f, 0.f), true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 4f;
    
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() / 3.f)
    {
        Audio::SetMusicParam(u"fade", 1.f - p);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    Audio::SetMusic(nullptr, true, true);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    if (this->Atlas != nullptr)
    {
        this->Atlas->Dispose();
    }
    this->Atlas.reset();
    this->Level->CompleteArea(false, true, true);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS10_Ending::Update()
{
    if (this->counting)
    {
        this->timer += Engine::get_DeltaTime();
    }
    this->speedrunTimerEase = Calc::Approach(this->speedrunTimerEase, this->showTimer ? 1.f : 0.f, Engine::get_DeltaTime() * 4.f);
    Celeste::CutsceneEntity::Update();
}

void CS10_Ending::Render()
{
    Draw::Rect(-100.f, -100.f, 2120.f, 1280.f, Microsoft::Xna::Framework::Color::get_Black());
    if (this->Atlas != nullptr && this->Frames != nullptr && this->frame < this->Frames->get_Count())
    {
        System::SharedPtr<MTexture> mtexture = this->Frames->idx_get(this->frame);
        System::SharedPtr<MTexture> linkedTexture = this->Atlas->GetLinkedTexture(mtexture->AtlasPath);
        if (linkedTexture != nullptr)
        {
            linkedTexture->DrawJustified(this->center, Microsoft::Xna::Framework::Vector2(this->center.X / (float)linkedTexture->get_Width(), this->center.Y / (float)linkedTexture->get_Height()), Microsoft::Xna::Framework::Color::get_White(), this->zoom);
        }
        mtexture->DrawJustified(this->center, Microsoft::Xna::Framework::Vector2(this->center.X / (float)mtexture->get_Width(), this->center.Y / (float)mtexture->get_Height()), Microsoft::Xna::Framework::Color::get_White(), this->zoom);
        if (this->computerFade > 0.f)
        {
            Draw::Rect(0.f, 0.f, 1920.f, 1080.f, Microsoft::Xna::Framework::Color::get_Black() * this->computerFade);
        }
        Monocle::Entity::Render();
        AreaComplete::Info(this->speedrunTimerEase, this->speedrunTimerChapterString, this->speedrunTimerFileString, this->chapterSpeedrunText, this->version);
    }
    Draw::Rect(0.f, 0.f, 1920.f, 1080.f, this->fadeColor * this->fade);
    if ((System::AsCast<Celeste::Level>(Celeste::CutsceneEntity::get_Scene()))->Paused)
    {
        Draw::Rect(0.f, 0.f, 1920.f, 1080.f, Microsoft::Xna::Framework::Color::get_Black() * 0.5f);
    }
}

System::SharedPtr<System::Collections::Generic::List<int32_t>> CS10_Ending::GetFrameData(System::String data)
{
    System::SharedPtr<System::Collections::Generic::List<int32_t>> list = System::MakeObject<System::Collections::Generic::List<int32_t>>();
    System::ArrayPtr<System::String> array = data.Split(System::MakeArray<char16_t>({u','}));
    for (int32_t i = 0; i < array->get_Length(); i++)
    {
        if (array[i].LINQ_Contains(u'*'))
        {
            System::ArrayPtr<System::String> array2 = array[i].Split(System::MakeArray<char16_t>({u'*'}));
            int32_t item = System::Int32::Parse(array2[0]);
            int32_t num = System::Int32::Parse(array2[1]);
            for (int32_t j = 0; j < num; j++)
            {
                list->Add(item);
            }
        }
        else if (array[i].LINQ_Contains(u'-'))
        {
            System::ArrayPtr<System::String> array3 = array[i].Split(System::MakeArray<char16_t>({u'-'}));
            int32_t num2 = System::Int32::Parse(array3[0]);
            int32_t num3 = System::Int32::Parse(array3[1]);
            for (int32_t k = num2; k <= num3; k++)
            {
                list->Add(k);
            }
        }
        else
        {
            list->Add(System::Int32::Parse(array[i]));
        }
    }
    return list;
}

System::SharedPtr<System::Collections::IEnumerator> CS10_Ending::Zoom(float from, float to, float duration, Monocle::Ease::Easer ease /* = nullptr*/)
{
    if (ease == nullptr)
    {
        ease = Ease::Linear;
    }
    this->zoom = from;
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() / duration)
    {
        this->zoom = from + (to - from) * ease(p);
        if (this->picture != nullptr)
        {
            this->picture->Scale = Microsoft::Xna::Framework::Vector2::get_One() * this->zoom;
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->zoom = to;
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS10_Ending::Play(System::String data)
{
    return this->Play(this->GetFrameData(data));
}

System::SharedPtr<System::Collections::IEnumerator> CS10_Ending::Play(System::SharedPtr<System::Collections::Generic::List<int32_t>> frames)
{
    int32_t num;
    for (int32_t i = 0; i < frames->get_Count(); i = num + 1)
    {
        this->frame = frames->idx_get(i);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.083333336f;
        
        num = i;
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS10_Ending::Loop(System::String data, float duration /* = -1.f*/)
{
    System::SharedPtr<System::Collections::Generic::List<int32_t>> frames = this->GetFrameData(data);
    float time = 0.f;
    while (time < duration || duration < 0.f)
    {
        this->frame = frames->idx_get((int32_t)(time / 0.083333336f) % frames->get_Count());
        time += Engine::get_DeltaTime();
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS10_Ending::Fade(float from, float to, float duration, float delay /* = 0.f*/)
{
    this->fade = from;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return delay;
    
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() / duration)
    {
        this->fade = from + (to - from) * p;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->fade = to;
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

CS10_Ending::~CS10_Ending()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS10_Ending::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CutsceneEntity::GetSharedMembers(result);
    
    result.Add("Celeste::CS10_Ending::Atlas", this->Atlas);
    result.Add("Celeste::CS10_Ending::Frames", this->Frames);
    result.Add("Celeste::CS10_Ending::talkingLoop", this->talkingLoop);
    result.Add("Celeste::CS10_Ending::center", this->center);
    result.Add("Celeste::CS10_Ending::cutscene", this->cutscene);
    result.Add("Celeste::CS10_Ending::fadeColor", this->fadeColor);
    result.Add("Celeste::CS10_Ending::attachment", this->attachment);
    result.Add("Celeste::CS10_Ending::cursor", this->cursor);
    result.Add("Celeste::CS10_Ending::ok", this->ok);
    result.Add("Celeste::CS10_Ending::picture", this->picture);
    result.Add("Celeste::CS10_Ending::endAmbience", this->endAmbience);
    result.Add("Celeste::CS10_Ending::cinIntro", this->cinIntro);
}
#endif

} // namespace Celeste
