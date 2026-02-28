#include "Textbox.h"

#include <xml/xml_element.h>
#include <system/string_comparison.h>
#include <system/setters_wrap.h>
#include <system/scope_guard.h>
#include <system/primitive_types.h>

#include "Tags.h"
#include "SoundSource.h"
#include "SaveData.h"
#include "Monocle/Wiggler.h"
#include "Monocle/VirtualButton.h"
#include "Monocle/SpriteDataSource.h"
#include "Monocle/SpriteData.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/PixelFontSize.h"
#include "Monocle/PixelFont.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "Language.h"
#include "Input.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "Dialog.h"
#include "Audio.h"
#include "Assists.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(812806869u, ::Celeste::Textbox, ThisTypeBaseTypesInfo);

const int32_t Textbox::textboxInnerWidth = 1688;
const int32_t Textbox::textboxInnerHeight = 272;
const float Textbox::portraitPadding = 16.f;
const float Textbox::tweenDuration = 0.4f;
const float Textbox::switchToIdleAnimationDelay = 0.5f;
const int32_t Textbox::stopVoiceCharactersEarly = 4;

bool Textbox::get_Opened()
{
    return pr_Opened;
}

void Textbox::set_Opened(bool value)
{
    pr_Opened = value;
}

int32_t Textbox::get_Page()
{
    return pr_Page;
}

void Textbox::set_Page(int32_t value)
{
    pr_Page = value;
}

System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<FancyText::Node>>> Textbox::get_Nodes()
{
    return this->text->Nodes;
}

void Textbox::set_UseRawDeltaTime(bool value)
{
    this->runRoutine->UseRawDeltaTime = value;
}

int32_t Textbox::get_Start()
{
    return pr_Start;
}

void Textbox::set_Start(int32_t value)
{
    pr_Start = value;
}

System::String Textbox::get_PortraitName()
{
    if (this->portrait == nullptr || this->portrait->Sprite == nullptr)
    {
        return u"";
    }
    return this->portrait->Sprite;
}

System::String Textbox::get_PortraitAnimation()
{
    if (this->portrait == nullptr || this->portrait->Sprite == nullptr)
    {
        return u"";
    }
    return this->portrait->Animation;
}

Textbox::Textbox(System::String dialog, const System::ArrayPtr<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>& events)
    : Textbox(dialog, nullptr, events)
{
}

Textbox::Textbox(System::String dialog, System::SharedPtr<Language> language, const System::ArrayPtr<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>& events)
    : pr_Opened(false), pr_Page(0), pr_Start(0), textbox(GFX::Portraits->idx_get(u"textbox/default"))
    , innerTextPadding(0), maxLineWidthNoPortrait(0), maxLineWidth(0), linesPerPage(0), ease(0), lineHeight(0)
    , anchor(((Celeste::FancyText::Anchors)0)), index(0), waitingForInput(false), disableInput(false), shakeSeed(0)
    , timer(0), gradientFade(0), isInTrigger(false), canSkip(true), easingClose(false), easingOpen(false)
    , autoPressContinue(false), lastChar(0), portraitSprite(System::MakeObject<Sprite>(nullptr, nullptr))
    , portraitExists(false), portraitIdling(false), portraitScale(1.5f), isPortraitGlitchy(false)
    , talkers(System::MakeObject<System::Collections::Generic::Dictionary<System::String, System::SharedPtr<SoundSource>>>())
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Tag((BitTag::to_Int32(Tags::PauseUpdate) | BitTag::to_Int32(Tags::HUD)));
    this->set_Opened(true);
    this->font = Dialog::Language->get_Font();
    this->lineHeight = (float)(Dialog::Language->get_FontSize()->LineHeight - 1);
    this->portraitSprite->UseRawDeltaTime = true;
    Monocle::Entity::Add(this->portraitWiggle = Wiggler::Create(0.4f, 4.f, static_cast<System::Action<float>>(nullptr), false, false));
    this->events = events;
    this->linesPerPage = (int32_t)(240.f / this->lineHeight);
    this->innerTextPadding = (272.f - this->lineHeight * (float)this->linesPerPage) / 2.f;
    this->maxLineWidthNoPortrait = 1688.f - this->innerTextPadding * 2.f;
    this->maxLineWidth = this->maxLineWidthNoPortrait - 240.f - 32.f;
    this->text = FancyText::Parse(Dialog::Get(dialog, language), (int32_t)this->maxLineWidth, this->linesPerPage, 0.f, nullptr, language);
    this->index = 0;
    this->set_Start(0);
    this->skipRoutine = System::MakeObject<Coroutine>(this->SkipDialog(), true);
    this->runRoutine = System::MakeObject<Coroutine>(this->RunRoutine(), true);
    this->runRoutine->UseRawDeltaTime = true;
    if (Level::DialogSnapshot == nullptr)
    {
        Level::DialogSnapshot = Audio::CreateSnapshot(u"snapshot:/dialogue_in_progress", false);
    }
    Audio::ResumeSnapshot(Level::DialogSnapshot);
    Monocle::Entity::Add(this->phonestatic = System::MakeObject<SoundSource>());
}

void Textbox::SetStart(int32_t value)
{
    this->set_Start(value);
    this->index = value;
}

System::SharedPtr<System::Collections::IEnumerator> Textbox::RunRoutine()
{
    System::SharedPtr<FancyText::Node> last;
    float delayBuildup = 0.f;
    while (this->index < this->get_Nodes()->get_Count())
    {
        System::SharedPtr<FancyText::Node> current = this->get_Nodes()->idx_get(this->index);
        float delay = 0.f;
        if (System::ObjectExt::Is<FancyText::Anchor>(current))
        {
            if (this->RenderOffset == Microsoft::Xna::Framework::Vector2::get_Zero())
            {
                FancyText::Anchors next = (System::AsCast<Celeste::FancyText::Anchor>(current))->Position;
                if (this->ease >= 1.f && next != this->anchor)
                {
                    // CSPORTCPP: Unsupported statement type YieldReturnStatement
                    //yield return this.EaseClose (false);
                    
                }
                this->anchor = next;
            }
        }
        else if (System::ObjectExt::Is<FancyText::Portrait>(current))
        {
            System::SharedPtr<FancyText::Portrait> next2 = System::AsCast<Celeste::FancyText::Portrait>(current);
            this->phonestatic->Stop(true);
            if (this->ease >= 1.f && (this->portrait == nullptr || next2->Sprite != this->portrait->Sprite || next2->Side != this->portrait->Side))
            {
                // CSPORTCPP: Unsupported statement type YieldReturnStatement
                //yield return this.EaseClose (false);
                
            }
            this->textbox = GFX::Portraits->idx_get(u"textbox/default");
            this->textboxOverlay.reset();
            this->portraitExists = false;
            this->activeTalker.reset();
            this->isPortraitGlitchy = false;
            System::SharedPtr<System::Xml::XmlElement> xmlElement;
            if (!System::String::IsNullOrEmpty(next2->Sprite))
            {
                if (GFX::PortraitsSpriteBank->Has(next2->get_SpriteId()))
                {
                    xmlElement = GFX::PortraitsSpriteBank->SpriteData->idx_get(next2->get_SpriteId())->Sources->idx_get(0)->XML;
                }
                this->portraitExists = (xmlElement != nullptr);
                this->isPortraitGlitchy = next2->Glitchy;
                if (this->isPortraitGlitchy && this->portraitGlitchy == nullptr)
                {
                    this->portraitGlitchy = System::MakeObject<Sprite>(GFX::Portraits, u"noise/");
                    this->portraitGlitchy->AddLoop(u"noise", u"", 0.1f);
                    this->portraitGlitchy->Play(u"noise", false, false);
                }
            }
            if (this->portraitExists)
            {
                if (this->portrait == nullptr || next2->Sprite != this->portrait->Sprite)
                {
                    GFX::PortraitsSpriteBank->CreateOn(this->portraitSprite, next2->get_SpriteId());
                    this->portraitScale = 240.f / (float)Calc::AttrInt(xmlElement, u"size", 160);
                    if (!this->talkers->ContainsKey(next2->SfxEvent))
                    {
                        System::SharedPtr<SoundSource> soundSource = System::MakeObject<SoundSource>()->Play(next2->SfxEvent, nullptr, 0.f);
                        this->talkers->Add(next2->SfxEvent, soundSource);
                        Monocle::Entity::Add(soundSource);
                    }
                }
                if (this->talkers->ContainsKey(next2->SfxEvent))
                {
                    this->activeTalker = this->talkers->idx_get(next2->SfxEvent);
                }
                System::String text = System::String(u"textbox/") + Calc::Attr(xmlElement, u"textbox", u"default");
                this->textbox = GFX::Portraits->idx_get(text);
                if (GFX::Portraits->Has(text + u"_overlay"))
                {
                    this->textboxOverlay = GFX::Portraits->idx_get(text + u"_overlay");
                }
                System::String text2 = Calc::Attr(xmlElement, u"phonestatic", u"");
                if (!System::String::IsNullOrEmpty(text2))
                {
                    if (text2 == u"ex")
                    {
                        this->phonestatic->Play(u"event:/char/dialogue/sfx_support/phone_static_ex", nullptr, 0.f);
                    }
                    else if (text2 == u"mom")
                    {
                        this->phonestatic->Play(u"event:/char/dialogue/sfx_support/phone_static_mom", nullptr, 0.f);
                    }
                }
                this->canSkip = false;
                System::SharedPtr<FancyText::Portrait> portrait = this->portrait;
                this->portrait = next2;
                if (next2->Pop)
                {
                    this->portraitWiggle->Start();
                }
                if (portrait == nullptr || portrait->Sprite != next2->Sprite || portrait->Animation != next2->Animation)
                {
                    if (this->portraitSprite->Has(next2->get_BeginAnimation()))
                    {
                        this->portraitSprite->Play(next2->get_BeginAnimation(), true, false);
                        // CSPORTCPP: Unsupported statement type YieldReturnStatement
                        //yield return this.EaseOpen ();
                        
                        while (this->portraitSprite->get_CurrentAnimationID() == next2->get_BeginAnimation() && this->portraitSprite->get_Animating())
                        {
                            // CSPORTCPP: Unsupported statement type YieldReturnStatement
                            //yield return null;
                            
                        }
                    }
                    if (this->portraitSprite->Has(next2->get_IdleAnimation()))
                    {
                        this->portraitIdling = true;
                        this->portraitSprite->Play(next2->get_IdleAnimation(), true, false);
                    }
                }
                // CSPORTCPP: Unsupported statement type YieldReturnStatement
                //yield return this.EaseOpen ();
                
                this->canSkip = true;
            }
            else
            {
                this->portrait.reset();
                // CSPORTCPP: Unsupported statement type YieldReturnStatement
                //yield return this.EaseOpen ();
                
            }
            next2.reset();
        }
        else if (System::ObjectExt::Is<FancyText::NewPage>(current))
        {
            this->PlayIdleAnimation();
            if (this->ease >= 1.f)
            {
                this->waitingForInput = true;
                // CSPORTCPP: Unsupported statement type YieldReturnStatement
                //yield return 0.1f;
                
                while (!this->ContinuePressed())
                {
                    // CSPORTCPP: Unsupported statement type YieldReturnStatement
                    //yield return null;
                    
                }
                this->waitingForInput = false;
            }
            this->set_Start(this->index + 1);
            int32_t page = this->get_Page();
            this->set_Page(page + 1);
        }
        else if (System::ObjectExt::Is<FancyText::Wait>(current))
        {
            this->PlayIdleAnimation();
            delay = (System::AsCast<Celeste::FancyText::Wait>(current))->Duration;
        }
        else if (System::ObjectExt::Is<FancyText::Trigger>(current))
        {
            this->isInTrigger = true;
            this->PlayIdleAnimation();
            System::SharedPtr<FancyText::Trigger> trigger = System::AsCast<Celeste::FancyText::Trigger>(current);
            if (!trigger->Silent)
            {
                // CSPORTCPP: Unsupported statement type YieldReturnStatement
                //yield return this.EaseClose (false);
                
            }
            int32_t num = trigger->Index;
            if (this->events != nullptr && num >= 0 && num < this->events->get_Length())
            {
                // CSPORTCPP: Unsupported statement type YieldReturnStatement
                //yield return this.events [num] ();
                
            }
            this->isInTrigger = false;
            trigger.reset();
        }
        else if (System::ObjectExt::Is<FancyText::Char>(current))
        {
            System::SharedPtr<FancyText::Char> ch = System::AsCast<Celeste::FancyText::Char>(current);
            this->lastChar = (char16_t)ch->Character;
            if (this->ease < 1.f)
            {
                // CSPORTCPP: Unsupported statement type YieldReturnStatement
                //yield return this.EaseOpen ();
                
            }
            bool flag = false;
            if (this->index - 5 > this->get_Start())
            {
                for (int32_t i = this->index; i < System::Math::Min(this->index + 4, this->get_Nodes()->get_Count()); i++)
                {
                    if (System::ObjectExt::Is<FancyText::NewPage>(this->get_Nodes()->idx_get(i)))
                    {
                        flag = true;
                        this->PlayIdleAnimation();
                    }
                }
            }
            if (!flag && !ch->IsPunctuation)
            {
                this->PlayTalkAnimation();
            }
            if (last != nullptr && System::ObjectExt::Is<FancyText::NewPage>(last))
            {
                this->index--;
                // CSPORTCPP: Unsupported statement type YieldReturnStatement
                //yield return 0.2f;
                
                this->index++;
            }
            delay = ch->Delay + delayBuildup;
            ch.reset();
        }
        last = current;
        this->index++;
        if (delay < 0.016f)
        {
            delayBuildup += delay;
        }
        else
        {
            delayBuildup = 0.f;
            if (delay > 0.5f)
            {
                this->PlayIdleAnimation();
            }
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return delay;
            
        }
        current.reset();
    }
    this->PlayIdleAnimation();
    if (this->ease > 0.f)
    {
        this->waitingForInput = true;
        while (!this->ContinuePressed())
        {
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
        this->waitingForInput = false;
        this->set_Start(this->get_Nodes()->get_Count());
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.EaseClose (true);
        
    }
    this->Close();
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void Textbox::PlayIdleAnimation()
{
    this->StopTalker();
    if (!this->portraitIdling && this->portraitSprite != nullptr && this->portrait != nullptr && this->portraitSprite->Has(this->portrait->get_IdleAnimation()))
    {
        this->portraitSprite->Play(this->portrait->get_IdleAnimation(), false, false);
        this->portraitIdling = true;
    }
}

void Textbox::StopTalker()
{
    if (this->activeTalker != nullptr)
    {
        this->activeTalker->Param(u"dialogue_portrait", 0.f);
        this->activeTalker->Param(u"dialogue_end", 1.f);
    }
}

void Textbox::PlayTalkAnimation()
{
    this->StartTalker();
    if (this->portraitIdling && this->portraitSprite != nullptr && this->portrait != nullptr && this->portraitSprite->Has(this->portrait->get_TalkAnimation()))
    {
        this->portraitSprite->Play(this->portrait->get_TalkAnimation(), false, false);
        this->portraitIdling = false;
    }
}

void Textbox::StartTalker()
{
    if (this->activeTalker != nullptr)
    {
        this->activeTalker->Param(u"dialogue_portrait", (float)((this->portrait != nullptr) ? this->portrait->SfxExpression : 1));
        this->activeTalker->Param(u"dialogue_end", 0.f);
    }
}

System::SharedPtr<System::Collections::IEnumerator> Textbox::EaseOpen()
{
    if (this->ease < 1.f)
    {
        this->easingOpen = true;
        if (this->portrait != nullptr && this->portrait->Sprite.IndexOf(u"madeline", System::StringComparison::InvariantCultureIgnoreCase) >= 0)
        {
            Audio::Play(u"event:/ui/game/textbox_madeline_in");
        }
        else
        {
            Audio::Play(u"event:/ui/game/textbox_other_in");
        }
        while ((this->ease += (this->runRoutine->UseRawDeltaTime ? Engine::get_RawDeltaTime() : Engine::get_DeltaTime()) / 0.4f) < 1.f)
        {
            this->gradientFade = System::Math::Max(this->gradientFade, this->ease);
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
        this->ease = (this->gradientFade = 1.f);
        this->easingOpen = false;
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> Textbox::EaseClose(bool final)
{
    this->easingClose = true;
    if (this->portrait != nullptr && this->portrait->Sprite.IndexOf(u"madeline", System::StringComparison::InvariantCultureIgnoreCase) >= 0)
    {
        Audio::Play(u"event:/ui/game/textbox_madeline_out");
    }
    else
    {
        Audio::Play(u"event:/ui/game/textbox_other_out");
    }
    while ((this->ease -= (this->runRoutine->UseRawDeltaTime ? Engine::get_RawDeltaTime() : Engine::get_DeltaTime()) / 0.4f) > 0.f)
    {
        if (final)
        {
            this->gradientFade = this->ease;
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->ease = 0.f;
    this->easingClose = false;
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> Textbox::SkipDialog()
{
    for (; ; )
    {
        if (!this->waitingForInput && this->canSkip && !this->easingOpen && !this->easingClose && this->ContinuePressed())
        {
            this->StopTalker();
            this->disableInput = true;
            while (!this->waitingForInput && this->canSkip && !this->easingOpen && !this->easingClose && !this->isInTrigger && !this->runRoutine->get_Finished())
            {
                this->runRoutine->Update();
            }
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
        this->disableInput = false;
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

bool Textbox::SkipToPage(int32_t page)
{
    this->autoPressContinue = true;
    while (this->get_Page() != page && !this->runRoutine->get_Finished())
    {
        this->Update();
    }
    this->autoPressContinue = false;
    this->Update();
    while (this->get_Opened() && this->ease < 1.f)
    {
        this->Update();
    }
    return this->get_Page() == page && this->get_Opened();
}

void Textbox::Close()
{
    this->set_Opened(false);
    if (Monocle::Entity::get_Scene() != nullptr)
    {
        Monocle::Entity::get_Scene()->Remove(System::MakeSharedPtr(this));
    }
}

bool Textbox::ContinuePressed()
{
    return this->autoPressContinue || ((Input::MenuConfirm->get_Pressed() || Input::MenuCancel->get_Pressed()) && !this->disableInput);
}

void Textbox::Update()
{
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
    if (level != nullptr && (level->get_FrozenOrPaused() || level->RetryPlayerCorpse != nullptr))
    {
        return;
    }
    if (!this->autoPressContinue)
    {
        this->skipRoutine->Update();
    }
    this->runRoutine->Update();
    if (Monocle::Entity::get_Scene() != nullptr && Monocle::Entity::get_Scene()->OnInterval(0.05f))
    {
        this->shakeSeed = Calc::Random->Next();
    }
    if (this->portraitSprite != nullptr && this->ease >= 1.f)
    {
        this->portraitSprite->Update();
    }
    if (this->portraitGlitchy != nullptr && this->ease >= 1.f)
    {
        this->portraitGlitchy->Update();
    }
    this->timer += Engine::get_DeltaTime();
    this->portraitWiggle->Update();
    int32_t num = System::Math::Min(this->index, this->get_Nodes()->get_Count());
    for (int32_t i = this->get_Start(); i < num; i++)
    {
        if (System::ObjectExt::Is<FancyText::Char>(this->get_Nodes()->idx_get(i)))
        {
            System::SharedPtr<FancyText::Char> char_ = System::AsCast<Celeste::FancyText::Char>(this->get_Nodes()->idx_get(i));
            if (char_->Fade < 1.f)
            {
                char_->Fade = Calc::Clamp(char_->Fade + 8.f * Engine::get_DeltaTime(), 0.f, 1.f);
            }
        }
    }
}

void Textbox::Render()
{
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
    if (level != nullptr && (level->get_FrozenOrPaused() || level->RetryPlayerCorpse != nullptr || level->SkippingCutscene))
    {
        return;
    }
    float num = Ease::CubeInOut(this->ease);
    if (num < 0.05f)
    {
        return;
    }
    float num2 = 116.f;
    Microsoft::Xna::Framework::Vector2 vector = Microsoft::Xna::Framework::Vector2(num2, num2 / 2.f) + this->RenderOffset;
    if (this->RenderOffset == Microsoft::Xna::Framework::Vector2::get_Zero())
    {
        if (this->anchor == Celeste::FancyText::Anchors::Bottom)
        {
            vector = Microsoft::Xna::Framework::Vector2(num2, 1080.f - num2 / 2.f - 272.f);
        }
        else if (this->anchor == Celeste::FancyText::Anchors::Middle)
        {
            vector = Microsoft::Xna::Framework::Vector2(num2, 404.f);
        }
        vector.Y += (float)((int32_t)(136.f * (1.f - num)));
    }
    this->textbox->DrawCentered(vector + Microsoft::Xna::Framework::Vector2(1688.f, 272.f * num) / 2.f, Microsoft::Xna::Framework::Color::get_White(), Microsoft::Xna::Framework::Vector2(1.f, num));
    if (this->waitingForInput)
    {
        float num3 = (this->portrait == nullptr || this->PortraitSide(this->portrait) < 0) ? 1688.f : 1432.f;
        Microsoft::Xna::Framework::Vector2 position = Microsoft::Xna::Framework::Vector2(vector.X + num3, vector.Y + 272.f) + Microsoft::Xna::Framework::Vector2(-48.f, (float)(-40 + ((System::Math::Modulus(this->timer,1.f) < 0.25f) ? 6 : 0)));
        GFX::Gui->idx_get(u"textboxbutton")->DrawCentered(position);
    }
    if (this->portraitExists)
    {
        if (this->PortraitSide(this->portrait) > 0)
        {
            this->portraitSprite->Position = Microsoft::Xna::Framework::Vector2(vector.X + 1688.f - 240.f - 16.f, vector.Y);
            this->portraitSprite->Scale.X = -this->portraitScale;
        }
        else
        {
            this->portraitSprite->Position = Microsoft::Xna::Framework::Vector2(vector.X + 16.f, vector.Y);
            this->portraitSprite->Scale.X = this->portraitScale;
        }
        System::SharedPtr<Sprite> sprite = this->portraitSprite;
        sprite->Scale.X = sprite->Scale.X * (float)(this->portrait->Flipped ? -1 : 1);
        this->portraitSprite->Scale.Y = this->portraitScale * ((272.f * num - 32.f) / 240.f) * (float)(this->portrait->UpsideDown ? -1 : 1);
        this->portraitSprite->Scale *= 0.9f + this->portraitWiggle->get_Value() * 0.1f;
        this->portraitSprite->Position += Microsoft::Xna::Framework::Vector2(120.f, 272.f * num * 0.5f);
        this->portraitSprite->Color = Microsoft::Xna::Framework::Color::get_White() * num;
        if (System::Math::Abs(this->portraitSprite->Scale.Y) > 0.05f)
        {
            this->portraitSprite->Render();
            if (this->isPortraitGlitchy && this->portraitGlitchy != nullptr)
            {
                this->portraitGlitchy->Position = this->portraitSprite->Position;
                this->portraitGlitchy->Origin = this->portraitSprite->Origin;
                this->portraitGlitchy->Scale = this->portraitSprite->Scale;
                this->portraitGlitchy->Color = Microsoft::Xna::Framework::Color::get_White() * 0.2f * num;
                this->portraitGlitchy->Render();
            }
        }
    }
    if (this->textboxOverlay != nullptr)
    {
        int32_t num4 = 1;
        if (this->portrait != nullptr && this->PortraitSide(this->portrait) > 0)
        {
            num4 = -1;
        }
        this->textboxOverlay->DrawCentered(vector + Microsoft::Xna::Framework::Vector2(1688.f, 272.f * num) / 2.f, Microsoft::Xna::Framework::Color::get_White(), Microsoft::Xna::Framework::Vector2((float)num4, num));
    }
    Calc::PushRandom(this->shakeSeed);
    int32_t num5 = 1;
    for (int32_t i = this->get_Start(); i < this->text->Nodes->get_Count(); i++)
    {
        if (System::ObjectExt::Is<FancyText::NewLine>(this->text->Nodes->idx_get(i)))
        {
            num5++;
        }
        else if (System::ObjectExt::Is<FancyText::NewPage>(this->text->Nodes->idx_get(i)))
        {
            break;
        }
    }
    Microsoft::Xna::Framework::Vector2 value(this->innerTextPadding + ((this->portrait != nullptr && this->PortraitSide(this->portrait) < 0) ? 256.f : 0.f), this->innerTextPadding);
    Microsoft::Xna::Framework::Vector2 value2 = Microsoft::Xna::Framework::Vector2((this->portrait == nullptr) ? this->maxLineWidthNoPortrait : this->maxLineWidth, (float)this->linesPerPage * this->lineHeight * num) / 2.f;
    float scaleFactor = (num5 >= 4) ? 0.75f : 1.f;
    this->text->Draw(vector + value + value2, Microsoft::Xna::Framework::Vector2(0.5f, 0.5f), Microsoft::Xna::Framework::Vector2(1.f, num) * scaleFactor, num, this->get_Start(), std::numeric_limits<int32_t>::max());
    Calc::PopRandom();
}

int32_t Textbox::PortraitSide(System::SharedPtr<FancyText::Portrait> portrait)
{
    if (SaveData::Instance != nullptr && SaveData::Instance->Assists.MirrorMode)
    {
        return -portrait->Side;
    }
    return portrait->Side;
}

void Textbox::Removed(System::SharedPtr<Monocle::Scene> scene)
{
    Audio::EndSnapshot(Level::DialogSnapshot);
    Monocle::Entity::Removed(scene);
}

void Textbox::SceneEnd(System::SharedPtr<Monocle::Scene> scene)
{
    Audio::EndSnapshot(Level::DialogSnapshot);
    Monocle::Entity::SceneEnd(scene);
}

System::SharedPtr<System::Collections::IEnumerator> Textbox::Say(System::String dialog, const System::ArrayPtr<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>& events)
{
    System::SharedPtr<Textbox> textbox = System::MakeObject<Textbox>(dialog, events);
    Engine::get_Scene()->Add(textbox);
    while (textbox->get_Opened())
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> Textbox::SayWhileFrozen(System::String dialog, const System::ArrayPtr<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>& events)
{
    System::SharedPtr<Textbox> textbox = System::MakeObject<Textbox>(dialog, events);
    System::setter_or_wrap(textbox.GetPointer(), &Textbox::get_Tag, &Textbox::set_Tag, Tags::FrozenUpdate);
    Engine::get_Scene()->Add(textbox);
    while (textbox->get_Opened())
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

Textbox::~Textbox()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Textbox::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::Textbox::RenderOffset", this->RenderOffset);
    result.Add("Celeste::Textbox::textbox", this->textbox);
    result.Add("Celeste::Textbox::textboxOverlay", this->textboxOverlay);
    result.Add("Celeste::Textbox::text", this->text);
    result.Add("Celeste::Textbox::events", this->events);
    result.Add("Celeste::Textbox::runRoutine", this->runRoutine);
    result.Add("Celeste::Textbox::skipRoutine", this->skipRoutine);
    result.Add("Celeste::Textbox::font", this->font);
    result.Add("Celeste::Textbox::anchor", this->anchor);
    result.Add("Celeste::Textbox::portrait", this->portrait);
    result.Add("Celeste::Textbox::portraitSprite", this->portraitSprite);
    result.Add("Celeste::Textbox::portraitWiggle", this->portraitWiggle);
    result.Add("Celeste::Textbox::portraitGlitchy", this->portraitGlitchy);
    result.Add("Celeste::Textbox::talkers", this->talkers);
    result.Add("Celeste::Textbox::activeTalker", this->activeTalker);
    result.Add("Celeste::Textbox::phonestatic", this->phonestatic);
}
#endif

} // namespace Celeste
