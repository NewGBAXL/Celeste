#include "CS06_Campfire.h"

#include <xml/xml_element.h>
#include <system/scope_guard.h>
#include <system/primitive_types.h>
#include <system/object_ext.h>
#include <system/details/lambda_capture_holder.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator_ng.h>
#include <system/collections/ienumerator.h>
#include <system/collections/hashset.h>
#include <system/collections/dictionary.h>
#include <system/action.h>
#include <functional>

#include "VertexLight.h"
#include "Tags.h"
#include "StarJumpController.h"
#include "SpotlightWipe.h"
#include "Selfie.h"
#include "SaveData.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "PlayerSprite.h"
#include "Player.h"
#include "Plateau.h"
#include "Payphone.h"
#include "NPC01_Theo.h"
#include "NPC.h"
#include "Monocle/Wiggler.h"
#include "Monocle/VirtualButton.h"
#include "Monocle/Tracker.h"
#include "Monocle/StateMachine.h"
#include "Monocle/SpriteDataSource.h"
#include "Monocle/SpriteData.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/MTexture.h"
#include "Monocle/EntityList.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Monocle/Atlas.h"
#include "Monocle/Alarm.h"
#include "Level.h"
#include "Language.h"
#include "Input.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "FlyFeather.h"
#include "FadeWipe.h"
#include "Facings.h"
#include "Dialog.h"
#include "CS06_StarJumpEnd.h"
#include "Bonfire.h"
#include "Audio.h"
#include "Assists.h"
#include "AreaData.h"
#include "ActiveFont.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1928935212u, ::Celeste::CS06_Campfire::Option, ThisTypeBaseTypesInfo);

const float CS06_Campfire::Option::Width = 1400.f;
const float CS06_Campfire::Option::Height = 140.f;
const float CS06_Campfire::Option::Padding = 20.f;
const float CS06_Campfire::Option::TextScale = 0.7f;

CS06_Campfire::Option::Option(System::SharedPtr<Celeste::CS06_Campfire::Question> question, System::String go)
    : CanRepeat(false), Highlight(0)
{
    this->Question = question;
    this->Goto = go;
}

System::SharedPtr<CS06_Campfire::Option> CS06_Campfire::Option::Require(const System::ArrayPtr<System::SharedPtr<Celeste::CS06_Campfire::Question>>& onlyAppearIfAsked)
{
    this->OnlyAppearIfAsked = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Celeste::CS06_Campfire::Question>>>(onlyAppearIfAsked);
    return System::MakeSharedPtr(this);
}

System::SharedPtr<CS06_Campfire::Option> CS06_Campfire::Option::ExcludedBy(const System::ArrayPtr<System::SharedPtr<Celeste::CS06_Campfire::Question>>& doNotAppearIfAsked)
{
    this->DoNotAppearIfAsked = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Celeste::CS06_Campfire::Question>>>(doNotAppearIfAsked);
    return System::MakeSharedPtr(this);
}

System::SharedPtr<CS06_Campfire::Option> CS06_Campfire::Option::Repeatable()
{
    this->CanRepeat = true;
    return System::MakeSharedPtr(this);
}

bool CS06_Campfire::Option::CanAsk(System::SharedPtr<System::Collections::Generic::HashSet<System::SharedPtr<Celeste::CS06_Campfire::Question>>> asked)
{
    if (!this->CanRepeat && asked->Contains(this->Question))
    {
        return false;
    }
    if (this->OnlyAppearIfAsked != nullptr)
    {
        auto item_enumerator = (this->OnlyAppearIfAsked)->GetEnumerator();
        while (item_enumerator->MoveNext())
        {
            auto&& item = item_enumerator->get_Current();
            
            if (!asked->Contains(item))
            {
                return false;
            }
        }
    }
    if (this->DoNotAppearIfAsked != nullptr)
    {
        bool flag = true;
        
        {
            auto item2_enumerator = (this->DoNotAppearIfAsked)->GetEnumerator();
            while (item2_enumerator->MoveNext())
            {
                auto&& item2 = item2_enumerator->get_Current();
                
                if (!asked->Contains(item2))
                {
                    flag = false;
                    break;
                }
            }
        }
        if (flag)
        {
            return false;
        }
    }
    return true;
}

void CS06_Campfire::Option::Update()
{
    this->Question->Portrait->Update();
}

void CS06_Campfire::Option::Render(Microsoft::Xna::Framework::Vector2 position, float ease)
{
    float num = Ease::CubeOut(ease);
    float num2 = Ease::CubeInOut(this->Highlight);
    position.Y += -32.f * (1.f - num);
    position.X += num2 * 32.f;
    Microsoft::Xna::Framework::Color color = Microsoft::Xna::Framework::Color::Lerp(Microsoft::Xna::Framework::Color::get_Gray(), Microsoft::Xna::Framework::Color::get_White(), num2) * num;
    float alpha = Microsoft::Xna::Framework::MathHelper::Lerp(0.6f, 1.f, num2) * num;
    Microsoft::Xna::Framework::Color value = Microsoft::Xna::Framework::Color::get_White() * (0.5f + num2 * 0.5f);
    GFX::Portraits->idx_get(this->Question->Textbox)->Draw(position, Microsoft::Xna::Framework::Vector2::get_Zero(), color);
    Facings facings = this->Question->PortraitSide;
    if (SaveData::Instance != nullptr && SaveData::Instance->Assists.MirrorMode)
    {
        facings = (Facings)-facings;
    }
    float num3 = 100.f;
    this->Question->Portrait->Scale = Microsoft::Xna::Framework::Vector2::get_One() * (num3 / this->Question->PortraitSize);
    if (facings == Celeste::Facings::Right)
    {
        this->Question->Portrait->Position = position + Microsoft::Xna::Framework::Vector2(1380.f - num3 * 0.5f, 70.f);
        System::SharedPtr<Sprite> portrait = this->Question->Portrait;
        portrait->Scale.X = portrait->Scale.X * -1.f;
    }
    else
    {
        this->Question->Portrait->Position = position + Microsoft::Xna::Framework::Vector2(20.f + num3 * 0.5f, 70.f);
    }
    this->Question->Portrait->Color = value * num;
    this->Question->Portrait->Render();
    float num4 = (140.f - ActiveFont::get_LineHeight() * 0.7f) / 2.f;
    Microsoft::Xna::Framework::Vector2 position2(0.f, position.Y + 70.f);
    Microsoft::Xna::Framework::Vector2 justify(0.f, 0.5f);
    if (facings == Celeste::Facings::Right)
    {
        justify.X = 1.f;
        position2.X = position.X + 1400.f - 20.f - num4 - num3;
    }
    else
    {
        position2.X = position.X + 20.f + num4 + num3;
    }
    this->Question->AskText->Draw(position2, justify, Microsoft::Xna::Framework::Vector2::get_One() * 0.7f, alpha, 0, std::numeric_limits<int32_t>::max());
}

CS06_Campfire::Option::~Option()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS06_Campfire::Option::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::CS06_Campfire::Option::Question", this->Question);
    result.Add("Celeste::CS06_Campfire::Option::OnlyAppearIfAsked", this->OnlyAppearIfAsked);
    result.Add("Celeste::CS06_Campfire::Option::DoNotAppearIfAsked", this->DoNotAppearIfAsked);
}
#endif

RTTI_INFO_IMPL_HASH(1739543165u, ::Celeste::CS06_Campfire::Question, ThisTypeBaseTypesInfo);

CS06_Campfire::Question::Question(System::String id) : PortraitSide(((Celeste::Facings)0)), PortraitSize(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    int32_t maxLineWidth = 1828;
    this->Ask = System::String(u"ch6_theo_ask_") + id;
    this->Answer = System::String(u"ch6_theo_say_") + id;
    this->AskText = FancyText::Parse(Dialog::Get(this->Ask, nullptr), maxLineWidth, -1, 1.f, nullptr, nullptr);
    
    {
        auto node_enumerator = (this->AskText->Nodes)->GetEnumerator();
        while (node_enumerator->MoveNext())
        {
            auto&& node = node_enumerator->get_Current();
            
            if (System::ObjectExt::Is<Celeste::FancyText::Portrait>(node))
            {
                System::SharedPtr<Celeste::FancyText::Portrait> portrait = System::AsCast<Celeste::FancyText::Portrait>(node);
                this->Portrait = GFX::PortraitsSpriteBank->Create(portrait->get_SpriteId());
                this->Portrait->Play(portrait->get_IdleAnimation(), false, false);
                this->PortraitSide = (Facings)portrait->Side;
                this->Textbox = System::String(u"textbox/") + portrait->Sprite + u"_ask";
                System::SharedPtr<System::Xml::XmlElement> xml = GFX::PortraitsSpriteBank->SpriteData->idx_get(portrait->get_SpriteId())->Sources->idx_get(0)->XML;
                if (xml != nullptr)
                {
                    this->PortraitSize = (float)Calc::AttrInt(xml, u"size", 160);
                    break;
                }
                break;
            }
        }
    }
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS06_Campfire::Question::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::CS06_Campfire::Question::AskText", this->AskText);
    result.Add("Celeste::CS06_Campfire::Question::Portrait", this->Portrait);
    result.Add("Celeste::CS06_Campfire::Question::PortraitSide", this->PortraitSide);
}
#endif


RTTI_INFO_IMPL_HASH(2388800919u, ::Celeste::CS06_Campfire, ThisTypeBaseTypesInfo);

const System::String CS06_Campfire::Flag = u"campfire_chat";
const System::String CS06_Campfire::DuskBackgroundFlag = u"duskbg";
const System::String CS06_Campfire::StarsBackgrundFlag = u"starsbg";

CS06_Campfire::CS06_Campfire(System::SharedPtr<NPC> theo, System::SharedPtr<Player> player)
    : CutsceneEntity(true, false), optionEase(0)
    , nodes(System::MakeObject<System::Collections::Generic::Dictionary<System::String, System::ArrayPtr<System::SharedPtr<CS06_Campfire::Option>>>>())
    , asked(System::MakeObject<System::Collections::Generic::HashSet<System::SharedPtr<CS06_Campfire::Question>>>())
    , currentOptions(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<CS06_Campfire::Option>>>())
    , currentOptionIndex(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Celeste::CutsceneEntity::set_Tag(BitTag::to_Int32(Tags::HUD));
    this->theo = theo;
    this->player = player;
    System::SharedPtr<CS06_Campfire::Question> question = System::MakeObject<CS06_Campfire::Question>(u"outfor");
    System::SharedPtr<CS06_Campfire::Question> question2 = System::MakeObject<CS06_Campfire::Question>(u"temple");
    System::SharedPtr<CS06_Campfire::Question> question3 = System::MakeObject<CS06_Campfire::Question>(u"explain");
    System::SharedPtr<CS06_Campfire::Question> question4 = System::MakeObject<CS06_Campfire::Question>(u"thankyou");
    System::SharedPtr<CS06_Campfire::Question> question5 = System::MakeObject<CS06_Campfire::Question>(u"why");
    System::SharedPtr<CS06_Campfire::Question> question6 = System::MakeObject<CS06_Campfire::Question>(u"depression");
    System::SharedPtr<CS06_Campfire::Question> question7 = System::MakeObject<CS06_Campfire::Question>(u"defense");
    System::SharedPtr<CS06_Campfire::Question> question8 = System::MakeObject<CS06_Campfire::Question>(u"vacation");
    System::SharedPtr<CS06_Campfire::Question> question9 = System::MakeObject<CS06_Campfire::Question>(u"trust");
    System::SharedPtr<CS06_Campfire::Question> question10 = System::MakeObject<CS06_Campfire::Question>(u"family");
    System::SharedPtr<CS06_Campfire::Question> question11 = System::MakeObject<CS06_Campfire::Question>(u"grandpa");
    System::SharedPtr<CS06_Campfire::Question> question12 = System::MakeObject<CS06_Campfire::Question>(u"tips");
    System::SharedPtr<CS06_Campfire::Question> question13 = System::MakeObject<CS06_Campfire::Question>(u"selfie");
    System::SharedPtr<CS06_Campfire::Question> question14 = System::MakeObject<CS06_Campfire::Question>(u"sleep");
    System::SharedPtr<CS06_Campfire::Question> question15 = System::MakeObject<CS06_Campfire::Question>(u"sleep_confirm");
    System::SharedPtr<CS06_Campfire::Question> question16 = System::MakeObject<CS06_Campfire::Question>(u"sleep_cancel");
    this->nodes->Add(u"start", System::MakeArray<System::SharedPtr<Celeste::CS06_Campfire::Option>>({System::MakeObject<CS06_Campfire::Option>(question, u"start")->ExcludedBy(System::MakeArray<System::SharedPtr<Celeste::CS06_Campfire::Question>>({question5})), System::MakeObject<CS06_Campfire::Option>(question2, u"start")->Require(System::MakeArray<System::SharedPtr<Celeste::CS06_Campfire::Question>>({question9})), System::MakeObject<CS06_Campfire::Option>(question9, u"start")->Require(System::MakeArray<System::SharedPtr<Celeste::CS06_Campfire::Question>>({question3})), System::MakeObject<CS06_Campfire::Option>(question10, u"start")->Require(System::MakeArray<System::SharedPtr<Celeste::CS06_Campfire::Question>>({question9, question5})), System::MakeObject<CS06_Campfire::Option>(question11, u"start")->Require(System::MakeArray<System::SharedPtr<Celeste::CS06_Campfire::Question>>({question10, question7})), System::MakeObject<CS06_Campfire::Option>(question12, u"start")->Require(System::MakeArray<System::SharedPtr<Celeste::CS06_Campfire::Question>>({question11})), System::MakeObject<CS06_Campfire::Option>(question3, u"start"), System::MakeObject<CS06_Campfire::Option>(question4, u"start")->Require(System::MakeArray<System::SharedPtr<Celeste::CS06_Campfire::Question>>({question3})), System::MakeObject<CS06_Campfire::Option>(question5, u"start")->Require(System::MakeArray<System::SharedPtr<Celeste::CS06_Campfire::Question>>({question3, question9})), System::MakeObject<CS06_Campfire::Option>(question6, u"start")->Require(System::MakeArray<System::SharedPtr<Celeste::CS06_Campfire::Question>>({question5})), System::MakeObject<CS06_Campfire::Option>(question7, u"start")->Require(System::MakeArray<System::SharedPtr<Celeste::CS06_Campfire::Question>>({question6})), System::MakeObject<CS06_Campfire::Option>(question8, u"start")->Require(System::MakeArray<System::SharedPtr<Celeste::CS06_Campfire::Question>>({question6})), System::MakeObject<CS06_Campfire::Option>(question13, u"")->Require(System::MakeArray<System::SharedPtr<Celeste::CS06_Campfire::Question>>({question7, question11})), System::MakeObject<CS06_Campfire::Option>(question14, u"sleep")->Require(System::MakeArray<System::SharedPtr<Celeste::CS06_Campfire::Question>>({question5}))->ExcludedBy(System::MakeArray<System::SharedPtr<Celeste::CS06_Campfire::Question>>({question7, question11}))->Repeatable()}));
    this->nodes->Add(u"sleep", System::MakeArray<System::SharedPtr<Celeste::CS06_Campfire::Option>>({System::MakeObject<CS06_Campfire::Option>(question16, u"start")->Repeatable(), System::MakeObject<CS06_Campfire::Option>(question15, u"")}));
}

void CS06_Campfire::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    Audio::SetMusic(nullptr, false, false);
    level->SnapColorGrade(nullptr);
    level->Bloom->Base = 0.f;
    level->Session->SetFlag(u"duskbg", true);
    this->plateau = Celeste::CutsceneEntity::get_Scene()->get_Entities()->FindFirst<System::SharedPtr<Plateau> >();
    this->bonfire = Celeste::CutsceneEntity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Bonfire> >();
    level->Camera->Position = Microsoft::Xna::Framework::Vector2((float)level->get_Bounds().get_Left(), this->bonfire->get_Y() - 144.f);
    level->ZoomSnap(Microsoft::Xna::Framework::Vector2(80.f, 120.f), 2.f);
    this->cameraStart = level->Camera->Position;
    this->theo->set_X(level->Camera->X - 48.f);
    this->theoCampfirePosition = Microsoft::Xna::Framework::Vector2(this->bonfire->get_X() - 16.f, this->bonfire->get_Y());
    this->player->Light->Alpha = 0.f;
    this->player->set_X((float)(level->get_Bounds().get_Left() - 40));
    this->player->StateMachine->set_State(11);
    this->player->StateMachine->Locked = true;
    this->playerCampfirePosition = Microsoft::Xna::Framework::Vector2(this->bonfire->get_X() + 20.f, this->bonfire->get_Y());
    if (level->Session->GetFlag(u"campfire_chat"))
    {
        this->WasSkipped = true;
        level->ResetZoom();
        level->EndCutscene();
        Celeste::CutsceneEntity::EndCutscene(level, true);
        return;
    }
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Cutscene(level), true));
}

System::SharedPtr<System::Collections::IEnumerator> CS06_Campfire::PlayerLightApproach()
{
    while (this->player->Light->Alpha < 1.f)
    {
        this->player->Light->Alpha = Calc::Approach(this->player->Light->Alpha, 1.f, Engine::get_DeltaTime() * 2.f);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS06_Campfire::_anonymous_method_0(System::SharedPtr<CS06_Campfire> self, float v)
{
    this->theo->Sprite->Scale = Microsoft::Xna::Framework::Vector2::get_One() * (1.f + 0.1f * v);
}

System::SharedPtr<System::Collections::IEnumerator> CS06_Campfire::Cutscene(System::SharedPtr<Celeste::Level> level)
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->PlayerLightApproach(), true));
    System::SharedPtr<Coroutine> camTo;
    Monocle::Entity::Add(camTo = System::MakeObject<Coroutine>(CutsceneEntity::CameraTo(Microsoft::Xna::Framework::Vector2(level->Camera->X + 90.f, level->Camera->Y), 6.f, Ease::CubeIn, 0.f), true));
    this->player->DummyAutoAnimate = false;
    this->player->Sprite->Play(u"carryTheoWalk", false, false);
    for (float p = 0.f; p < 3.5f; p += Engine::get_DeltaTime())
    {
        SpotlightWipe::FocusPoint = Microsoft::Xna::Framework::Vector2(40.f, 120.f);
        this->player->NaiveMove(Microsoft::Xna::Framework::Vector2(32.f * Engine::get_DeltaTime(), 0.f));
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->player->Sprite->Play(u"carryTheoCollapse", false, false);
    Audio::Play(u"event:/char/madeline/theo_collapse", this->player->Position);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.3f;
    
    Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Medium);
    Microsoft::Xna::Framework::Vector2 position = this->player->Position + Microsoft::Xna::Framework::Vector2(16.f, 1.f);
    this->Level->ParticlesFG->Emit(Payphone::P_Snow, 2, position, Microsoft::Xna::Framework::Vector2::get_UnitX() * 4.f);
    this->Level->ParticlesFG->Emit(Payphone::P_SnowB, 12, position, Microsoft::Xna::Framework::Vector2::get_UnitX() * 10.f);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.7f;
    
    System::SharedPtr<FadeWipe> fade = System::MakeObject<FadeWipe>(level, false, static_cast<System::Action<>>(nullptr));
    fade->Duration = 1.5f;
    fade->EndTimer = 2.5f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return fade.Wait ();
    
    this->bonfire->SetMode(Celeste::Bonfire::Mode::Lit);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 2.45f;
    
    camTo->Cancel();
    this->theo->Position = this->theoCampfirePosition;
    this->theo->Sprite->Play(u"sleep", false, false);
    this->theo->Sprite->SetAnimationFrame(this->theo->Sprite->get_CurrentAnimationTotalFrames() - 1);
    this->player->Position = this->playerCampfirePosition;
    this->player->Facing = Celeste::Facings::Left;
    this->player->Sprite->Play(u"asleep", false, false);
    level->Session->SetFlag(u"starsbg", true);
    level->Session->SetFlag(u"duskbg", false);
    fade->EndTimer = 0.f;
    System::MakeObject<FadeWipe>(level, true, static_cast<System::Action<>>(nullptr));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    level->ResetZoom();
    level->Camera->Position = Microsoft::Xna::Framework::Vector2(this->bonfire->get_X() - 160.f, this->bonfire->get_Y() - 140.f);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 3f;
    
    Audio::SetMusic(u"event:/music/lvl6/madeline_and_theo", true, true);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1.5f;
    
    Monocle::Entity::Add(Wiggler::Create(0.6f, 3.f, static_cast<System::Action<float>>(std::bind(&CS06_Campfire::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1)), true, true));
    this->Level->Particles->Emit(NPC01_Theo::P_YOLO, 4, this->theo->Position + Microsoft::Xna::Framework::Vector2(-4.f, -14.f), Microsoft::Xna::Framework::Vector2::get_One() * 3.f);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    this->theo->Sprite->Play(u"wakeup", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    this->player->Sprite->Play(u"halfWakeUp", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return Textbox.Say ("ch6_theo_intro", new Func<IEnumerator>[0]);
    
    System::String text = u"start";
    while (!System::String::IsNullOrEmpty(text) && this->nodes->ContainsKey(text))
    {
        this->currentOptionIndex = 0;
        this->currentOptions = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<CS06_Campfire::Option>>>();
        
        {
            for (System::SharedPtr<CS06_Campfire::Option> option : this->nodes->idx_get(text))
            {
                if (option->CanAsk(this->asked))
                {
                    this->currentOptions->Add(option);
                }
            }
            
        }
        if (this->currentOptions->get_Count() <= 0)
        {
            break;
        }
        Audio::Play(u"event:/ui/game/chatoptions_appear");
        while ((this->optionEase += Engine::get_DeltaTime() * 4.f) < 1.f)
        {
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
        this->optionEase = 1.f;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.25f;
        
        while (!Input::MenuConfirm->get_Pressed())
        {
            if (Input::MenuUp->get_Pressed() && this->currentOptionIndex > 0)
            {
                Audio::Play(u"event:/ui/game/chatoptions_roll_up");
                this->currentOptionIndex--;
            }
            else if (Input::MenuDown->get_Pressed() && this->currentOptionIndex < this->currentOptions->get_Count() - 1)
            {
                Audio::Play(u"event:/ui/game/chatoptions_roll_down");
                this->currentOptionIndex++;
            }
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
        Audio::Play(u"event:/ui/game/chatoptions_select");
        while ((this->optionEase -= Engine::get_DeltaTime() * 4.f) > 0.f)
        {
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
        System::SharedPtr<CS06_Campfire::Option> selected = this->currentOptions->idx_get(this->currentOptionIndex);
        this->asked->TryAdd(selected->Question);
        this->currentOptions.reset();
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return Textbox.Say (selected.Question.Answer, new Func<IEnumerator>[] {
        	new Func<IEnumerator> (this.WaitABit),
        	new Func<IEnumerator> (this.SelfieSequence),
        	new Func<IEnumerator> (this.BeerSequence)
        });
        
        text = selected->Goto;
        if (System::String::IsNullOrEmpty(text))
        {
            break;
        }
        selected.reset();
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return new FadeWipe (level, false, null) {
    	Duration = 3f
    }.Wait ();
    
    Celeste::CutsceneEntity::EndCutscene(level, true);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS06_Campfire::WaitABit()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.8f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS06_Campfire::_anonymous_method_1(System::SharedPtr<CS06_Campfire> self)
{
    this->theo->Sprite->Scale.X = -1.f;
}

System::SharedPtr<System::Collections::IEnumerator> CS06_Campfire::SelfieSequence()
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Level->ZoomTo(Microsoft::Xna::Framework::Vector2(160.f, 105.f), 2.f, 0.5f), true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    this->theo->Sprite->Play(u"idle", false, false);
    Monocle::Entity::Add(Alarm::Create(Monocle::Alarm::AlarmMode::Oneshot, static_cast<System::Action<>>(std::bind(&CS06_Campfire::_anonymous_method_1, this, System::MakeSharedPtr(this))), 0.25f, true));
    this->player->DummyAutoAnimate = true;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkToExact ((int)(this.theo.X + 5f), false, 0.7f, false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    Audio::Play(u"event:/game/02_old_site/theoselfie_foley", this->theo->Position);
    this->theo->Sprite->Play(u"takeSelfie", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    this->selfie = System::MakeObject<Selfie>(Monocle::Entity::SceneAs<System::SharedPtr<Celeste::Level> >());
    Celeste::CutsceneEntity::get_Scene()->Add(this->selfie);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.selfie.PictureRoutine ("selfieCampfire");
    
    this->selfie.reset();
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Level.ZoomBack (0.5f);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    this->theo->Sprite->Scale.X = 1.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.player.DummyWalkToExact ((int)this.playerCampfirePosition.X, false, 0.7f, false);
    
    this->theo->Sprite->Play(u"wakeup", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1;
    
    this->player->DummyAutoAnimate = false;
    this->player->Facing = Celeste::Facings::Left;
    this->player->Sprite->Play(u"sleep", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 2f;
    
    this->player->Sprite->Play(u"halfWakeUp", false, false);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS06_Campfire::BeerSequence()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS06_Campfire::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    if (!this->WasSkipped)
    {
        level->ZoomSnap(Microsoft::Xna::Framework::Vector2(160.f, 120.f), 2.f);
        System::SharedPtr<FadeWipe> fadeWipe = System::MakeObject<FadeWipe>(level, true, static_cast<System::Action<>>(nullptr));
        fadeWipe->Duration = 3.f;
        System::Details::LambdaCaptureHolder<System::SharedPtr<Coroutine>> _lch_zoom = System::MakeObject<Coroutine>(level->ZoomBack(fadeWipe->Duration), true);
        System::SharedPtr<Coroutine> &zoom = _lch_zoom.GetCapture();
        fadeWipe->OnUpdate = System::Action<float>(static_cast<std::function<void(float f)>>([_lch_zoom, &zoom](float f) -> void
        {
            zoom->Update();
        })).template AddHeldVariable<System::Action<float>>("zoom", zoom);
    }
    if (this->selfie != nullptr)
    {
        this->selfie->RemoveSelf();
    }
    level->Session->SetFlag(u"campfire_chat", true);
    level->Session->SetFlag(u"starsbg", false);
    level->Session->SetFlag(u"duskbg", false);
    level->Session->Dreaming = true;
    level->Add(System::MakeObject<StarJumpController>());
    level->Add(System::MakeObject<CS06_StarJumpEnd>(this->theo, this->player, this->playerCampfirePosition, this->cameraStart));
    level->Add(System::MakeObject<FlyFeather>(level->get_LevelOffset() + Microsoft::Xna::Framework::Vector2(272.f, 2616.f), false, false));
    this->SetBloom(1.f);
    this->bonfire->Activated = false;
    this->bonfire->SetMode(Celeste::Bonfire::Mode::Lit);
    this->theo->Sprite->Play(u"sleep", false, false);
    this->theo->Sprite->SetAnimationFrame(this->theo->Sprite->get_CurrentAnimationTotalFrames() - 1);
    this->theo->Sprite->Scale.X = 1.f;
    this->theo->Position = this->theoCampfirePosition;
    this->player->Sprite->Play(u"asleep", false, false);
    this->player->Position = this->playerCampfirePosition;
    this->player->StateMachine->Locked = false;
    this->player->StateMachine->set_State(15);
    this->player->Speed = Microsoft::Xna::Framework::Vector2::get_Zero();
    this->player->Facing = Celeste::Facings::Left;
    level->Camera->Position = this->player->get_CameraTarget();
    if (this->WasSkipped)
    {
        this->player->StateMachine->set_State(0);
    }
    Monocle::Entity::RemoveSelf();
}

void CS06_Campfire::SetBloom(float add)
{
    this->Level->Session->BloomBaseAdd = add;
    this->Level->Bloom->Base = AreaData::Get(this->Level)->BloomBase + add;
}

void CS06_Campfire::Update()
{
    if (this->currentOptions != nullptr)
    {
        for (int32_t i = 0; i < this->currentOptions->get_Count(); i++)
        {
            this->currentOptions->idx_get(i)->Update();
            this->currentOptions->idx_get(i)->Highlight = Calc::Approach(this->currentOptions->idx_get(i)->Highlight, (float)((this->currentOptionIndex == i) ? 1 : 0), Engine::get_DeltaTime() * 4.f);
        }
    }
    Celeste::CutsceneEntity::Update();
}

void CS06_Campfire::Render()
{
    if (this->Level->Paused)
    {
        return;
    }
    if (this->currentOptions != nullptr)
    {
        int32_t num = 0;
        
        {
            auto option_enumerator = (this->currentOptions)->GetEnumerator();
            while (option_enumerator->MoveNext())
            {
                auto&& option = option_enumerator->get_Current();
                
                Microsoft::Xna::Framework::Vector2 position(260.f, 120.f + 160.f * (float)num);
                option->Render(position, this->optionEase);
                num++;
            }
        }
    }
}

CS06_Campfire::~CS06_Campfire()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS06_Campfire::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CutsceneEntity::GetSharedMembers(result);
    
    result.Add("Celeste::CS06_Campfire::theo", this->theo);
    result.Add("Celeste::CS06_Campfire::player", this->player);
    result.Add("Celeste::CS06_Campfire::bonfire", this->bonfire);
    result.Add("Celeste::CS06_Campfire::plateau", this->plateau);
    result.Add("Celeste::CS06_Campfire::cameraStart", this->cameraStart);
    result.Add("Celeste::CS06_Campfire::playerCampfirePosition", this->playerCampfirePosition);
    result.Add("Celeste::CS06_Campfire::theoCampfirePosition", this->theoCampfirePosition);
    result.Add("Celeste::CS06_Campfire::selfie", this->selfie);
    result.Add("Celeste::CS06_Campfire::nodes", this->nodes);
    result.Add("Celeste::CS06_Campfire::asked", this->asked);
    result.Add("Celeste::CS06_Campfire::currentOptions", this->currentOptions);
}
#endif

} // namespace Celeste
