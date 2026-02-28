#include "CS08_Ending.h"

#include <system/version.h>
#include <system/timespan.h>
#include <system/setters_wrap.h>
#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/default.h>
#include <system/convert.h>
#include <system/collections/ienumerator_ng.h>
#include <system/action.h>

#include "Textbox.h"
#include "Tags.h"
#include "StrawberriesCounter.h"
#include "SpeedrunType.h"
#include "SpeedrunTimerDisplay.h"
#include "Settings.h"
#include "SaveData.h"
#include "PlayerSprite.h"
#include "Player.h"
#include "OshiroSprite.h"
#include "NPC08_Theo.h"
#include "NPC08_Granny.h"
#include "Monocle/VirtualButton.h"
#include "Monocle/Tracker.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/EntityList.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "Input.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "FadeWipe.h"
#include "Facings.h"
#include "DeathsCounter.h"
#include "Celeste.h"
#include "BadelineDummy.h"
#include "Audio.h"
#include "AreaMode.h"
#include "AreaComplete.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1534212272u, ::Celeste::CS08_Ending::TimeDisplay, ThisTypeBaseTypesInfo);

Microsoft::Xna::Framework::Vector2 CS08_Ending::TimeDisplay::get_RenderPosition()
{
    return Calc::Round((((Monocle::Component::get_Entity() != nullptr) ? Monocle::Component::get_Entity()->Position : Microsoft::Xna::Framework::Vector2::get_Zero()) + this->Position));
}

CS08_Ending::TimeDisplay::TimeDisplay(System::String time) : Component(true, true)
{
    this->Time = time;
}

void CS08_Ending::TimeDisplay::Render()
{
    SpeedrunTimerDisplay::DrawTime(this->get_RenderPosition(), this->Time, 1.f, true, false, false, 1.f);
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS08_Ending::TimeDisplay::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Component::GetSharedMembers(result);
    
    result.Add("Celeste::CS08_Ending::TimeDisplay::Position", this->Position);
}
#endif


RTTI_INFO_IMPL_HASH(4170228453u, ::Celeste::CS08_Ending, ThisTypeBaseTypesInfo);

CS08_Ending::CS08_Ending() : CutsceneEntity(false, true), fade(0), showVersion(false), versionAlpha(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->version = System::ObjectExt::ToString(Celeste::Celeste::Instance->Version);
    
    Celeste::CutsceneEntity::set_Tag((BitTag::to_Int32(Tags::HUD) | BitTag::to_Int32(Tags::PauseUpdate)));
    this->RemoveOnSkipped = false;
}

void CS08_Ending::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    level->SaveQuitDisabled = true;
    int32_t totalStrawberries = SaveData::Instance->TotalStrawberries;
    System::String id;
    if (totalStrawberries < 20)
    {
        id = u"final1";
        this->endingDialog = u"EP_PIE_DISAPPOINTED";
    }
    else if (totalStrawberries < 50)
    {
        id = u"final2";
        this->endingDialog = u"EP_PIE_GROSSED_OUT";
    }
    else if (totalStrawberries < 90)
    {
        id = u"final3";
        this->endingDialog = u"EP_PIE_OKAY";
    }
    else if (totalStrawberries < 150)
    {
        id = u"final4";
        this->endingDialog = u"EP_PIE_REALLY_GOOD";
    }
    else
    {
        id = u"final5";
        this->endingDialog = u"EP_PIE_AMAZING";
    }
    Monocle::Entity::Add(this->vignettebg = System::MakeObject<Image>(GFX::Portraits->idx_get(u"finalbg")));
    this->vignettebg->Visible = false;
    Monocle::Entity::Add(this->vignette = System::MakeObject<Image>(GFX::Portraits->idx_get(id)));
    this->vignette->Visible = false;
    this->vignette->CenterOrigin();
    this->vignette->Position = Celeste::Celeste::get_TargetCenter();
    Monocle::Entity::Add(this->cutscene = System::MakeObject<Coroutine>(this->Cutscene(level), true));
}

System::SharedPtr<System::Collections::IEnumerator> CS08_Ending::Cutscene(System::SharedPtr<Celeste::Level> level)
{
    level->ZoomSnap(Microsoft::Xna::Framework::Vector2(164.f, 120.f), 2.f);
    level->Wipe->Cancel();
    System::MakeObject<FadeWipe>(level, true, static_cast<System::Action<>>(nullptr));
    while (this->player == nullptr)
    {
        this->granny = level->get_Entities()->FindFirst<System::SharedPtr<NPC08_Granny> >();
        this->theo = level->get_Entities()->FindFirst<System::SharedPtr<NPC08_Theo> >();
        this->player = level->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->player->StateMachine->set_State(11);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkToExact ((int)this.player.X + 16, false, 1f, false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return Textbox.Say ("EP_CABIN", new Func<IEnumerator>[] {
    	new Func<IEnumerator> (this.BadelineEmerges),
    	new Func<IEnumerator> (this.OshiroEnters),
    	new Func<IEnumerator> (this.OshiroSettles),
    	new Func<IEnumerator> (this.MaddyTurns)
    });
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return new FadeWipe (this.Level, false, null) {
    	Duration = 1.5f
    }.Wait ();
    
    this->fade = 1.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return Textbox.Say ("EP_PIE_START", new Func<IEnumerator>[0]);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    this->vignettebg->Visible = true;
    this->vignette->Visible = true;
    this->vignettebg->Color = Microsoft::Xna::Framework::Color::get_Black();
    this->vignette->Color = Microsoft::Xna::Framework::Color::get_White() * 0.f;
    Monocle::Entity::Add(this->vignette);
    float p;
    for (p = 0.f; p < 1.f; p += Engine::get_DeltaTime())
    {
        this->vignette->Color = Microsoft::Xna::Framework::Color::get_White() * Ease::CubeIn(p);
        this->vignette->Scale = Microsoft::Xna::Framework::Vector2::get_One() * (1.f + 0.25f * (1.f - p));
        this->vignette->Rotation = 0.05f * (1.f - p);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->vignette->Color = Microsoft::Xna::Framework::Color::get_White();
    this->vignettebg->Color = Microsoft::Xna::Framework::Color::get_White();
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 2f;
    
    p = 1.f;
    float p2;
    for (p2 = 0.f; p2 < 1.f; p2 += Engine::get_DeltaTime() / p)
    {
        float num = Ease::CubeOut(p2);
        this->vignette->Position = Microsoft::Xna::Framework::Vector2::Lerp(Celeste::Celeste::get_TargetCenter(), Celeste::Celeste::get_TargetCenter() + Microsoft::Xna::Framework::Vector2(0.f, 140.f), num);
        this->vignette->Scale = Microsoft::Xna::Framework::Vector2::get_One() * (0.65f + 0.35f * (1.f - num));
        this->vignette->Rotation = -0.025f * num;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return Textbox.Say (this.endingDialog, new Func<IEnumerator>[0]);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    p = 2.f;
    Microsoft::Xna::Framework::Vector2 posFrom = this->vignette->Position;
    p2 = this->vignette->Rotation;
    float scaleFrom = this->vignette->Scale.X;
    for (float p3 = 0.f; p3 < 1.f; p3 += Engine::get_DeltaTime() / p)
    {
        float amount = Ease::CubeOut(p3);
        this->vignette->Position = Microsoft::Xna::Framework::Vector2::Lerp(posFrom, Celeste::Celeste::get_TargetCenter(), amount);
        this->vignette->Scale = Microsoft::Xna::Framework::Vector2::get_One() * Microsoft::Xna::Framework::MathHelper::Lerp(scaleFrom, 1.f, amount);
        this->vignette->Rotation = Microsoft::Xna::Framework::MathHelper::Lerp(p2, 0.f, amount);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    posFrom = System::Default<Microsoft::Xna::Framework::Vector2>();
    Celeste::CutsceneEntity::EndCutscene(level, false);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS08_Ending::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    this->vignette->Visible = true;
    this->vignette->Color = Microsoft::Xna::Framework::Color::get_White();
    this->vignette->Position = Celeste::Celeste::get_TargetCenter();
    this->vignette->Scale = Microsoft::Xna::Framework::Vector2::get_One();
    this->vignette->Rotation = 0.f;
    if (this->player != nullptr)
    {
        this->player->Speed = Microsoft::Xna::Framework::Vector2::get_Zero();
    }
    System::SharedPtr<Textbox> textbox = Celeste::CutsceneEntity::get_Scene()->get_Entities()->FindFirst<System::SharedPtr<Textbox> >();
    if (textbox != nullptr)
    {
        textbox->RemoveSelf();
    }
    this->cutscene->RemoveSelf();
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->EndingRoutine(), true));
}

System::SharedPtr<System::Collections::IEnumerator> CS08_Ending::EndingRoutine()
{
    this->Level->InCutscene = true;
    this->Level->PauseLock = true;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    System::TimeSpan timeSpan = System::TimeSpan::FromTicks(SaveData::Instance->Time);
    System::String text = System::Convert::ToString(((int32_t)timeSpan.get_TotalHours())) + timeSpan.ToString(u"\\:mm\\:ss\\.fff");
    System::SharedPtr<StrawberriesCounter> strawbs = System::MakeObject<StrawberriesCounter>(true, SaveData::Instance->TotalStrawberries, 175, true);
    System::SharedPtr<DeathsCounter> deaths = System::MakeObject<DeathsCounter>(Celeste::AreaMode::Normal, true, SaveData::Instance->TotalDeaths, 0);
    System::SharedPtr<CS08_Ending::TimeDisplay> time = System::MakeObject<CS08_Ending::TimeDisplay>(text);
    float timeWidth = SpeedrunTimerDisplay::GetTimeWidth(text, 1.f);
    Monocle::Entity::Add(strawbs);
    Monocle::Entity::Add(deaths);
    Monocle::Entity::Add(time);
    Microsoft::Xna::Framework::Vector2 from(960.f, 1180.f);
    Microsoft::Xna::Framework::Vector2 to(960.f, 940.f);
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() / 0.5f)
    {
        Microsoft::Xna::Framework::Vector2 value = Microsoft::Xna::Framework::Vector2::Lerp(from, to, Ease::CubeOut(p));
        strawbs->Position = value + Microsoft::Xna::Framework::Vector2(-170.f, 0.f);
        deaths->Position = value + Microsoft::Xna::Framework::Vector2(170.f, 0.f);
        time->Position = value + Microsoft::Xna::Framework::Vector2(-timeWidth / 2.f, 100.f);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    strawbs.reset();
    deaths.reset();
    time.reset();
    from = System::Default<Microsoft::Xna::Framework::Vector2>();
    to = System::Default<Microsoft::Xna::Framework::Vector2>();
    this->showVersion = true;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    while (!Input::MenuConfirm->get_Pressed())
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->showVersion = false;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    this->Level->CompleteArea(false, false, false);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS08_Ending::MaddyTurns()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    this->player->Facing = (Facings)-this->player->Facing;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS08_Ending::BadelineEmerges()
{
    this->Level->Displacement->AddBurst(this->player->get_Center(), 0.5f, 8.f, 32.f, 0.5f, nullptr, nullptr);
    this->Level->Session->Inventory->Dashes = 1;
    this->player->Dashes = 1;
    this->Level->Add(this->badeline = System::MakeObject<BadelineDummy>(this->player->Position));
    Audio::Play(u"event:/char/badeline/maddy_split", this->player->Position);
    this->badeline->Sprite->Scale.X = 1.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.badeline.FloatTo (this.player.Position + new Vector2 (-12f, -16f), new int? (1), false, false, false);
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS08_Ending::OshiroEnters()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return new FadeWipe (this.Level, false, null) {
    	Duration = 1.5f
    }.Wait ();
    
    this->fade = 1.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    float x = this->player->get_X();
    this->player->set_X(this->granny->get_X() + 8.f);
    this->badeline->set_X(this->player->get_X() + 12.f);
    this->player->Facing = Celeste::Facings::Left;
    this->badeline->Sprite->Scale.X = -1.f;
    this->granny->set_X(x + 8.f);
    System::setter_add_wrap(this->theo.GetPointer(), &NPC08_Theo::get_X, &NPC08_Theo::set_X, 16.f);
    this->Level->Add(this->oshiro = System::MakeObject<Entity>(Microsoft::Xna::Framework::Vector2(this->granny->get_X() - 24.f, this->granny->get_Y() + 4.f)));
    System::SharedPtr<OshiroSprite> component = System::MakeObject<OshiroSprite>(1);
    this->oshiro->Add(component);
    this->fade = 0.f;
    System::SharedPtr<FadeWipe> fadeWipe = System::MakeObject<FadeWipe>(this->Level, true, static_cast<System::Action<>>(nullptr));
    fadeWipe->Duration = 1.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    while (this->oshiro->get_Y() > this->granny->get_Y() - 4.f)
    {
        System::setter_sub_wrap(static_cast<Entity*>(this->oshiro.GetPointer()), &Entity::get_Y, &Entity::set_Y, Engine::get_DeltaTime() * 32.f);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS08_Ending::OshiroSettles()
{
    Microsoft::Xna::Framework::Vector2 from = this->oshiro->Position;
    Microsoft::Xna::Framework::Vector2 to = this->oshiro->Position + Microsoft::Xna::Framework::Vector2(40.f, 8.f);
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime())
    {
        this->oshiro->Position = Microsoft::Xna::Framework::Vector2::Lerp(from, to, p);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->granny->Sprite->Scale.X = 1.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS08_Ending::Update()
{
    this->versionAlpha = Calc::Approach(this->versionAlpha, (float)(this->showVersion ? 1 : 0), Engine::get_DeltaTime() * 5.f);
    Celeste::CutsceneEntity::Update();
}

void CS08_Ending::Render()
{
    if (this->fade > 0.f)
    {
        Draw::Rect(-10.f, -10.f, 1940.f, 1100.f, Microsoft::Xna::Framework::Color::get_Black() * this->fade);
    }
    Monocle::Entity::Render();
    if (Settings::Instance->SpeedrunClock != Celeste::SpeedrunType::Off && this->versionAlpha > 0.f)
    {
        AreaComplete::VersionNumberAndVariants(this->version, this->versionAlpha, 1.f);
    }
}

CS08_Ending::~CS08_Ending()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS08_Ending::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CutsceneEntity::GetSharedMembers(result);
    
    result.Add("Celeste::CS08_Ending::player", this->player);
    result.Add("Celeste::CS08_Ending::granny", this->granny);
    result.Add("Celeste::CS08_Ending::theo", this->theo);
    result.Add("Celeste::CS08_Ending::badeline", this->badeline);
    result.Add("Celeste::CS08_Ending::oshiro", this->oshiro);
    result.Add("Celeste::CS08_Ending::vignette", this->vignette);
    result.Add("Celeste::CS08_Ending::vignettebg", this->vignettebg);
    result.Add("Celeste::CS08_Ending::cutscene", this->cutscene);
}
#endif

} // namespace Celeste
