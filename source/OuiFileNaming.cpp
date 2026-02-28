#include "OuiFileNaming.h"

#include <system/setters_wrap.h>
#include <system/scope_guard.h>
#include <system/linq/enumerable.h>
#include <system/convert.h>

#include "Settings.h"
#include "Overworld.h"
#include "OuiFileSelectSlot.h"
#include "OuiFileSelect.h"
#include "Monocle/Wiggler.h"
#include "Monocle/VirtualButton.h"
#include "Monocle/MTexture.h"
#include "Monocle/MInput.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Calc.h"
#include "Language.h"
#include "Input.h"
#include "FMOD/Studio/EventInstance.h"
#include "Dialog.h"
#include "Audio.h"
#include "ActiveFont.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(550760158u, ::Celeste::OuiFileNaming, ThisTypeBaseTypesInfo);

const int32_t OuiFileNaming::MinNameLength = 1;
const int32_t OuiFileNaming::MaxNameLengthNormal = 12;
const int32_t OuiFileNaming::MaxNameLengthJP = 8;
System::ArrayPtr<int32_t> OuiFileNaming::dakuten_able;
System::ArrayPtr<int32_t> OuiFileNaming::handakuten_able;

OuiFileNaming::__StaticConstructor__ OuiFileNaming::s_constructor__;

System::String OuiFileNaming::get_Name()
{
    return this->FileSlot->Name;
}

void OuiFileNaming::set_Name(System::String value)
{
    this->FileSlot->Name = value;
}

int32_t OuiFileNaming::get_MaxNameLength()
{
    if (!this->get_Japanese())
    {
        return 12;
    }
    return 8;
}

bool OuiFileNaming::get_Japanese()
{
    return Settings::Instance->Language == u"japanese";
}

Microsoft::Xna::Framework::Vector2 OuiFileNaming::get_boxtopleft()
{
    return this->Position + Microsoft::Xna::Framework::Vector2((1920.f - this->boxWidth) / 2.f, 360.f + (680.f - this->boxHeight) / 2.f);
}

OuiFileNaming::OuiFileNaming() : index(0), line(0), widestLetter(0), widestLine(0), widestLineCount(0)
    , selectingOptions(true), optionsIndex(0), hiragana(true), lineHeight(0), lineSpacing(0), boxPadding(0)
    , optionsScale(0), cancelWidth(0), spaceWidth(0), backspaceWidth(0), beginWidth(0), optionsWidth(0), boxWidth(0)
    , boxHeight(0), pressedTimer(0), timer(0), ease(0)
    , unselectColor(Microsoft::Xna::Framework::Color::get_LightGray())
    , disableColor(Microsoft::Xna::Framework::Color::get_DarkSlateBlue())
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->selectColorA = Calc::HexToColor(u"84FF54");
    this->selectColorB = Calc::HexToColor(u"FCFF59");
    
    this->wiggler = Wiggler::Create(0.25f, 4.f, static_cast<System::Action<float>>(nullptr), false, false);
    this->Position = Microsoft::Xna::Framework::Vector2(0.f, 1080.f);
    this->Visible = false;
}

System::SharedPtr<System::Collections::IEnumerator> OuiFileNaming::Enter(System::SharedPtr<Oui> from)
{
    if (this->get_Name() == Dialog::Clean(u"FILE_DEFAULT", nullptr) || (Settings::Instance != nullptr && this->get_Name() == Settings::Instance->DefaultFileName))
    {
        this->set_Name(u"");
    }
    Celeste::Oui::get_Overworld()->ShowInputUI = false;
    this->selectingOptions = false;
    this->optionsIndex = 0;
    this->index = 0;
    this->line = 0;
    this->ReloadLetters(Dialog::Clean(u"name_letters", nullptr));
    this->optionsScale = 0.75f;
    this->cancel = Dialog::Clean(u"name_back", nullptr);
    this->space = Dialog::Clean(u"name_space", nullptr);
    this->backspace = Dialog::Clean(u"name_backspace", nullptr);
    this->accept = Dialog::Clean(u"name_accept", nullptr);
    this->cancelWidth = ActiveFont::Measure(this->cancel).X * this->optionsScale;
    this->spaceWidth = ActiveFont::Measure(this->space).X * this->optionsScale;
    this->backspaceWidth = ActiveFont::Measure(this->backspace).X * this->optionsScale;
    this->beginWidth = ActiveFont::Measure(this->accept).X * this->optionsScale * 1.25f;
    this->optionsWidth = this->cancelWidth + this->spaceWidth + this->backspaceWidth + this->beginWidth + this->widestLetter * 3.f;
    this->Visible = true;
    Microsoft::Xna::Framework::Vector2 posFrom = this->Position;
    Microsoft::Xna::Framework::Vector2 posTo = Microsoft::Xna::Framework::Vector2::get_Zero();
    for (float t = 0.f; t < 1.f; t += Engine::get_DeltaTime() * 3.f)
    {
        this->ease = Ease::CubeIn(t);
        this->Position = posFrom + (posTo - posFrom) * Ease::CubeInOut(t);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->ease = 1.f;
    posFrom = System::Default<Microsoft::Xna::Framework::Vector2>();
    posTo = System::Default<Microsoft::Xna::Framework::Vector2>();
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.05f;
    
    this->Focused = true;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.05f;
    
    this->wiggler->Start();
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void OuiFileNaming::ReloadLetters(System::String chars)
{
    this->letters = chars.Split(System::MakeArray<char16_t>({u'\n'}));
    this->widestLetter = 0.f;
    for (int32_t i = 0; i < chars.get_Length(); i++)
    {
        float x = ActiveFont::Measure(chars[i]).X;
        if (x > this->widestLetter)
        {
            this->widestLetter = x;
        }
    }
    if (this->get_Japanese())
    {
        this->widestLetter *= 1.5f;
    }
    this->widestLineCount = 0;
    
    {
        for (System::String text : this->letters)
        {
            if (text.get_Length() > this->widestLineCount)
            {
                this->widestLineCount = text.get_Length();
            }
        }
        
    }
    this->widestLine = (float)this->widestLineCount * this->widestLetter;
    this->lineHeight = ActiveFont::get_LineHeight();
    this->lineSpacing = ActiveFont::get_LineHeight() * 0.1f;
    this->boxPadding = this->widestLetter;
    this->boxWidth = System::Math::Max(this->widestLine, this->optionsWidth) + this->boxPadding * 2.f;
    this->boxHeight = (float)(this->letters->get_Length() + 1) * this->lineHeight + (float)this->letters->get_Length() * this->lineSpacing + this->boxPadding * 3.f;
}

System::SharedPtr<System::Collections::IEnumerator> OuiFileNaming::Leave(System::SharedPtr<Oui> next)
{
    Celeste::Oui::get_Overworld()->ShowInputUI = true;
    this->Focused = false;
    Microsoft::Xna::Framework::Vector2 posFrom = this->Position;
    Microsoft::Xna::Framework::Vector2 posTo(0.f, 1080.f);
    for (float t = 0.f; t < 1.f; t += Engine::get_DeltaTime() * 2.f)
    {
        this->ease = 1.f - Ease::CubeIn(t);
        this->Position = posFrom + (posTo - posFrom) * Ease::CubeInOut(t);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->Visible = false;
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void OuiFileNaming::Update()
{
    Monocle::Entity::Update();
    if (Celeste::Oui::get_Selected() && this->Focused)
    {
        if (!System::String::IsNullOrWhiteSpace(this->get_Name()) && MInput::get_Keyboard()->Check(Microsoft::Xna::Framework::Input::Keys::LeftControl) && MInput::get_Keyboard()->Pressed(Microsoft::Xna::Framework::Input::Keys::S))
        {
            this->ResetDefaultName();
        }
        if (Input::MenuJournal->get_Pressed() && this->get_Japanese())
        {
            this->SwapType();
        }
        if (Input::MenuRight->get_Pressed() && (this->optionsIndex < 3 || !this->selectingOptions) && (this->get_Name().get_Length() > 0 || !this->selectingOptions))
        {
            if (this->selectingOptions)
            {
                this->optionsIndex = System::Math::Min(this->optionsIndex + 1, 3);
            }
            else
            {
                do
                {
                    this->index = (this->index + 1) % this->letters[this->line].get_Length();
                } while (this->letters[this->line][this->index] == u' ');
            }
            this->wiggler->Start();
            Audio::Play(u"event:/ui/main/rename_entry_rollover");
        }
        else if (Input::MenuLeft->get_Pressed() && (this->optionsIndex > 0 || !this->selectingOptions))
        {
            if (this->selectingOptions)
            {
                this->optionsIndex = System::Math::Max(this->optionsIndex - 1, 0);
            }
            else
            {
                do
                {
                    this->index = (this->index + this->letters[this->line].get_Length() - 1) % this->letters[this->line].get_Length();
                } while (this->letters[this->line][this->index] == u' ');
            }
            this->wiggler->Start();
            Audio::Play(u"event:/ui/main/rename_entry_rollover");
        }
        else
        {
            if (Input::MenuDown->get_Pressed() && !this->selectingOptions)
            {
                for (int32_t i = this->line + 1; i < this->letters->get_Length(); i++)
                {
                    if (this->index < this->letters[i].get_Length() && this->letters[i][this->index] != u' ')
                    {
                        this->line = i;
                        IL_235:
                        if (this->selectingOptions)
                        {
                            float num = (float)this->index * this->widestLetter;
                            float num2 = this->boxWidth - this->boxPadding * 2.f;
                            if (this->get_Name().get_Length() == 0 || num < this->cancelWidth + (num2 - this->cancelWidth - this->beginWidth - this->backspaceWidth - this->spaceWidth - this->widestLetter * 3.f) / 2.f)
                            {
                                this->optionsIndex = 0;
                            }
                            else if (num < num2 - this->beginWidth - this->backspaceWidth - this->widestLetter * 2.f)
                            {
                                this->optionsIndex = 1;
                            }
                            else if (num < num2 - this->beginWidth - this->widestLetter)
                            {
                                this->optionsIndex = 2;
                            }
                            else
                            {
                                this->optionsIndex = 3;
                            }
                        }
                        this->wiggler->Start();
                        Audio::Play(u"event:/ui/main/rename_entry_rollover");
                        goto IL_7FC;
                    }
                }
                this->selectingOptions = true;
                goto IL_235;
            }
            if ((Input::MenuUp->get_Pressed() || (this->selectingOptions && this->get_Name().get_Length() <= 0 && this->optionsIndex > 0)) && (this->line > 0 || this->selectingOptions))
            {
                if (this->selectingOptions)
                {
                    this->line = this->letters->get_Length();
                    this->selectingOptions = false;
                    float num3 = this->boxWidth - this->boxPadding * 2.f;
                    if (this->optionsIndex == 0)
                    {
                        this->index = (int32_t)(this->cancelWidth / 2.f / this->widestLetter);
                    }
                    else if (this->optionsIndex == 1)
                    {
                        this->index = (int32_t)((num3 - this->beginWidth - this->backspaceWidth - this->spaceWidth / 2.f - this->widestLetter * 2.f) / this->widestLetter);
                    }
                    else if (this->optionsIndex == 2)
                    {
                        this->index = (int32_t)((num3 - this->beginWidth - this->backspaceWidth / 2.f - this->widestLetter) / this->widestLetter);
                    }
                    else if (this->optionsIndex == 3)
                    {
                        this->index = (int32_t)((num3 - this->beginWidth / 2.f) / this->widestLetter);
                    }
                }
                this->line--;
                while (this->line > 0)
                {
                    if (this->index < this->letters[this->line].get_Length() && this->letters[this->line][this->index] != u' ')
                    {
                        break;
                    }
                    this->line--;
                }
                while (this->index >= this->letters[this->line].get_Length() || this->letters[this->line][this->index] == u' ')
                {
                    this->index--;
                }
                this->wiggler->Start();
                Audio::Play(u"event:/ui/main/rename_entry_rollover");
            }
            else if (Input::MenuConfirm->get_Pressed())
            {
                if (this->selectingOptions)
                {
                    if (this->optionsIndex == 0)
                    {
                        this->Cancel();
                    }
                    else if (this->optionsIndex == 1 && this->get_Name().get_Length() > 0)
                    {
                        this->Space();
                    }
                    else if (this->optionsIndex == 2)
                    {
                        this->Backspace();
                    }
                    else if (this->optionsIndex == 3)
                    {
                        this->Finish();
                    }
                }
                else if (this->get_Japanese() && this->letters[this->line][this->index] == u'゛' && this->get_Name().get_Length() > 0 && OuiFileNaming::dakuten_able->LINQ_Contains((int32_t)this->get_Name().LINQ_Last<char16_t>()))
                {
                    int32_t num4 = (int32_t)this->get_Name()[this->get_Name().get_Length() - 1];
                    num4++;
                    this->set_Name(this->get_Name().Substring(0, this->get_Name().get_Length() - 1));
                    System::setter_add_wrap(static_cast<OuiFileNaming*>(this), &OuiFileNaming::get_Name, &OuiFileNaming::set_Name, System::Convert::ToString(((char16_t)num4)));
                    this->wiggler->Start();
                    Audio::Play(u"event:/ui/main/rename_entry_char");
                }
                else if (this->get_Japanese() && this->letters[this->line][this->index] == u'゜' && this->get_Name().get_Length() > 0 && (OuiFileNaming::handakuten_able->LINQ_Contains((int32_t)this->get_Name().LINQ_Last<char16_t>()) || OuiFileNaming::handakuten_able->LINQ_Contains((int32_t)(this->get_Name().LINQ_Last<char16_t>() + u'\x0001'))))
                {
                    int32_t num5 = (int32_t)this->get_Name()[this->get_Name().get_Length() - 1];
                    if (OuiFileNaming::handakuten_able->LINQ_Contains(num5))
                    {
                        num5++;
                    }
                    else
                    {
                        num5 += 2;
                    }
                    this->set_Name(this->get_Name().Substring(0, this->get_Name().get_Length() - 1));
                    System::setter_add_wrap(static_cast<OuiFileNaming*>(this), &OuiFileNaming::get_Name, &OuiFileNaming::set_Name, System::Convert::ToString(((char16_t)num5)));
                    this->wiggler->Start();
                    Audio::Play(u"event:/ui/main/rename_entry_char");
                }
                else if (this->get_Name().get_Length() < this->get_MaxNameLength())
                {
                    System::setter_add_wrap(static_cast<OuiFileNaming*>(this), &OuiFileNaming::get_Name, &OuiFileNaming::set_Name, System::Convert::ToString(this->letters[this->line][this->index]));
                    this->wiggler->Start();
                    Audio::Play(u"event:/ui/main/rename_entry_char");
                }
                else
                {
                    Audio::Play(u"event:/ui/main/button_invalid");
                }
            }
            else if (Input::MenuCancel->get_Pressed())
            {
                if (this->get_Name().get_Length() > 0)
                {
                    this->Backspace();
                }
                else
                {
                    this->Cancel();
                }
            }
            else if (Input::Pause->get_Pressed())
            {
                this->Finish();
            }
        }
    }
    IL_7FC:
    this->pressedTimer -= Engine::get_DeltaTime();
    this->timer += Engine::get_DeltaTime();
    this->wiggler->Update();
}

void OuiFileNaming::ResetDefaultName()
{
    if (this->StartingName == Settings::Instance->DefaultFileName || this->StartingName == Dialog::Clean(u"FILE_DEFAULT", nullptr))
    {
        this->StartingName = this->get_Name();
    }
    Settings::Instance->DefaultFileName = this->get_Name();
    Audio::Play(u"event:/new_content/ui/rename_entry_accept_locked");
}

void OuiFileNaming::Space()
{
    if (this->get_Name().get_Length() < this->get_MaxNameLength() && this->get_Name().get_Length() > 0)
    {
        System::setter_add_wrap(static_cast<OuiFileNaming*>(this), &OuiFileNaming::get_Name, &OuiFileNaming::set_Name, u" ");
        this->wiggler->Start();
        Audio::Play(u"event:/ui/main/rename_entry_char");
        return;
    }
    Audio::Play(u"event:/ui/main/button_invalid");
}

void OuiFileNaming::Backspace()
{
    if (this->get_Name().get_Length() > 0)
    {
        this->set_Name(this->get_Name().Substring(0, this->get_Name().get_Length() - 1));
        Audio::Play(u"event:/ui/main/rename_entry_backspace");
        return;
    }
    Audio::Play(u"event:/ui/main/button_invalid");
}

void OuiFileNaming::Finish()
{
    if (this->get_Name().get_Length() >= 1)
    {
        if (MInput::get_GamePads()->get_Length() != 0 && MInput::get_GamePads()[0] != nullptr && (MInput::get_GamePads()[0]->Check(Microsoft::Xna::Framework::Input::Buttons::LeftTrigger) || MInput::get_GamePads()[0]->Check(Microsoft::Xna::Framework::Input::Buttons::LeftShoulder)) && (MInput::get_GamePads()[0]->Check(Microsoft::Xna::Framework::Input::Buttons::RightTrigger) || MInput::get_GamePads()[0]->Check(Microsoft::Xna::Framework::Input::Buttons::RightShoulder)))
        {
            this->ResetDefaultName();
        }
        this->Focused = false;
        Celeste::Oui::get_Overworld()->Goto<System::SharedPtr<OuiFileSelect> >();
        Audio::Play(u"event:/ui/main/rename_entry_accept");
        return;
    }
    Audio::Play(u"event:/ui/main/button_invalid");
}

void OuiFileNaming::SwapType()
{
    this->hiragana = !this->hiragana;
    if (this->hiragana)
    {
        this->ReloadLetters(Dialog::Clean(u"name_letters", nullptr));
        return;
    }
    this->ReloadLetters(Dialog::Clean(u"name_letters_katakana", nullptr));
}

void OuiFileNaming::Cancel()
{
    this->FileSlot->Name = this->StartingName;
    this->Focused = false;
    Celeste::Oui::get_Overworld()->Goto<System::SharedPtr<OuiFileSelect> >();
    Audio::Play(u"event:/ui/main/button_back");
}

void OuiFileNaming::Render()
{
    Draw::Rect(-10.f, -10.f, 1940.f, 1100.f, Microsoft::Xna::Framework::Color::get_Black() * 0.8f * this->ease);
    Microsoft::Xna::Framework::Vector2 vector = this->get_boxtopleft() + Microsoft::Xna::Framework::Vector2(this->boxPadding, this->boxPadding);
    int32_t num = 0;
    
    {
        for (System::String text : this->letters)
        {
            for (int32_t j = 0; j < text.get_Length(); j++)
            {
                bool flag = num == this->line && j == this->index && !this->selectingOptions;
                Microsoft::Xna::Framework::Vector2 scale = Microsoft::Xna::Framework::Vector2::get_One() * (flag ? 1.2f : 1.f);
                Microsoft::Xna::Framework::Vector2 vector2 = vector + Microsoft::Xna::Framework::Vector2(this->widestLetter, this->lineHeight) / 2.f;
                if (flag)
                {
                    vector2 += Microsoft::Xna::Framework::Vector2(0.f, this->wiggler->get_Value()) * 8.f;
                }
                this->DrawOptionText(System::Convert::ToString(text[j]), vector2, Microsoft::Xna::Framework::Vector2(0.5f, 0.5f), scale, flag, false);
                vector.X += this->widestLetter;
            }
            vector.X = this->get_boxtopleft().X + this->boxPadding;
            vector.Y += this->lineHeight + this->lineSpacing;
            num++;
        }
        
    }
    float num2 = this->wiggler->get_Value() * 8.f;
    vector.Y = this->get_boxtopleft().Y + this->boxHeight - this->lineHeight - this->boxPadding;
    Draw::Rect(vector.X, vector.Y - this->boxPadding * 0.5f, this->boxWidth - this->boxPadding * 2.f, 4.f, Microsoft::Xna::Framework::Color::get_White());
    this->DrawOptionText(this->cancel, vector + Microsoft::Xna::Framework::Vector2(0.f, this->lineHeight + ((this->selectingOptions && this->optionsIndex == 0) ? num2 : 0.f)), Microsoft::Xna::Framework::Vector2(0.f, 1.f), Microsoft::Xna::Framework::Vector2::get_One() * this->optionsScale, this->selectingOptions && this->optionsIndex == 0, false);
    vector.X = this->get_boxtopleft().X + this->boxWidth - this->backspaceWidth - this->widestLetter - this->spaceWidth - this->widestLetter - this->beginWidth - this->boxPadding;
    this->DrawOptionText(this->space, vector + Microsoft::Xna::Framework::Vector2(0.f, this->lineHeight + ((this->selectingOptions && this->optionsIndex == 1) ? num2 : 0.f)), Microsoft::Xna::Framework::Vector2(0.f, 1.f), Microsoft::Xna::Framework::Vector2::get_One() * this->optionsScale, this->selectingOptions && this->optionsIndex == 1, this->get_Name().get_Length() == 0 || !this->Focused);
    vector.X += this->spaceWidth + this->widestLetter;
    this->DrawOptionText(this->backspace, vector + Microsoft::Xna::Framework::Vector2(0.f, this->lineHeight + ((this->selectingOptions && this->optionsIndex == 2) ? num2 : 0.f)), Microsoft::Xna::Framework::Vector2(0.f, 1.f), Microsoft::Xna::Framework::Vector2::get_One() * this->optionsScale, this->selectingOptions && this->optionsIndex == 2, this->get_Name().get_Length() <= 0 || !this->Focused);
    vector.X += this->backspaceWidth + this->widestLetter;
    this->DrawOptionText(this->accept, vector + Microsoft::Xna::Framework::Vector2(0.f, this->lineHeight + ((this->selectingOptions && this->optionsIndex == 3) ? num2 : 0.f)), Microsoft::Xna::Framework::Vector2(0.f, 1.f), Microsoft::Xna::Framework::Vector2::get_One() * this->optionsScale * 1.25f, this->selectingOptions && this->optionsIndex == 3, this->get_Name().get_Length() < 1 || !this->Focused);
    if (this->get_Japanese())
    {
        float num3 = 1.f;
        System::String text2 = Dialog::Clean(this->hiragana ? System::String(u"NAME_LETTERS_SWAP_KATAKANA") : System::String(u"NAME_LETTERS_SWAP_HIRAGANA"), nullptr);
        System::SharedPtr<MTexture> mtexture = Input::GuiButton(Input::MenuJournal, Celeste::Input::PrefixMode::Latest, u"controls/keyboard/oemquestion");
        ActiveFont::Measure(text2);
        float num4 = (float)mtexture->get_Width() * num3;
        Microsoft::Xna::Framework::Vector2 vector3(70.f, 1144.f - 154.f * this->ease);
        mtexture->DrawJustified(vector3, Microsoft::Xna::Framework::Vector2(0.f, 0.5f), Microsoft::Xna::Framework::Color::get_White(), num3, 0.f);
        ActiveFont::DrawOutline(text2, vector3 + Microsoft::Xna::Framework::Vector2(16.f + num4, 0.f), Microsoft::Xna::Framework::Vector2(0.f, 0.5f), Microsoft::Xna::Framework::Vector2::get_One() * num3, Microsoft::Xna::Framework::Color::get_White(), 2.f, Microsoft::Xna::Framework::Color::get_Black());
    }
}

void OuiFileNaming::DrawOptionText(System::String text, Microsoft::Xna::Framework::Vector2 at, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Vector2 scale, bool selected, bool disabled /* = false*/)
{
    bool flag = selected && this->pressedTimer > 0.f;
    Microsoft::Xna::Framework::Color color = disabled ? this->disableColor : this->GetTextColor(selected);
    Microsoft::Xna::Framework::Color edgeColor = disabled ? Microsoft::Xna::Framework::Color::Lerp(this->disableColor, Microsoft::Xna::Framework::Color::get_Black(), 0.7f) : Microsoft::Xna::Framework::Color::get_Gray();
    if (flag)
    {
        ActiveFont::Draw(text, at + Microsoft::Xna::Framework::Vector2::get_UnitY(), justify, scale, color);
        return;
    }
    ActiveFont::DrawEdgeOutline(text, at, justify, scale, color, 4.f, edgeColor, 0.f, System::Default<Microsoft::Xna::Framework::Color>());
}

Microsoft::Xna::Framework::Color OuiFileNaming::GetTextColor(bool selected)
{
    if (!selected)
    {
        return this->unselectColor;
    }
    if (Settings::Instance->DisableFlashes)
    {
        return this->selectColorA;
    }
    if (!Calc::BetweenInterval(this->timer, 0.1f))
    {
        return this->selectColorB;
    }
    return this->selectColorA;
}

OuiFileNaming::__StaticConstructor__::__StaticConstructor__()
{
    dakuten_able = System::MakeArray<int32_t>({12363, 12365, 12367, 12369, 12371, 12373, 12375, 12377, 12379, 12381, 12383, 12385, 12388, 12390, 12392, 12399, 12402, 12405, 12408, 12411, 12459, 12461, 12463, 12465, 12467, 12469, 12471, 12473, 12475, 12477, 12479, 12481, 12484, 12486, 12488, 12495, 12498, 12501, 12504, 12507});
    handakuten_able = System::MakeArray<int32_t>({12400, 12403, 12406, 12409, 12412, 12496, 12499, 12502, 12505, 12508});
}

OuiFileNaming::~OuiFileNaming()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void OuiFileNaming::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Oui::GetSharedMembers(result);
    
    result.Add("Celeste::OuiFileNaming::FileSlot", this->FileSlot);
    result.Add("Celeste::OuiFileNaming::letters", this->letters);
    result.Add("Celeste::OuiFileNaming::wiggler", this->wiggler);
    result.Add("Celeste::OuiFileNaming::unselectColor", this->unselectColor);
    result.Add("Celeste::OuiFileNaming::selectColorA", this->selectColorA);
    result.Add("Celeste::OuiFileNaming::selectColorB", this->selectColorB);
    result.Add("Celeste::OuiFileNaming::disableColor", this->disableColor);
}
#endif

} // namespace Celeste
