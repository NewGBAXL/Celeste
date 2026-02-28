#include "FancyText.h"

#include <xml/xml_element.h>
#include <system/type_info.h>
#include <system/text/regularexpressions/regex.h>
#include <system/string_comparison.h>
#include <system/scope_guard.h>
#include <system/reflection/field_info.h>
#include <system/random.h>
#include <system/primitive_types.h>
#include <system/object_ext.h>
#include <system/math.h>
#include <system/globalization/number_styles.h>
#include <system/globalization/culture_info.h>
#include <system/enum_helpers.h>
#include <system/enum.h>
#include <system/collections/stack.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator.h>
#include <system/collections/dictionary.h>

#include "SaveData.h"
#include "Monocle/SpriteDataSource.h"
#include "Monocle/SpriteData.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Scene.h"
#include "Monocle/PixelFontSize.h"
#include "Monocle/PixelFontCharacter.h"
#include "Monocle/PixelFont.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Calc.h"
#include "Language.h"
#include "GFX.h"
#include "Fonts.h"
#include "Dialog.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(4170050191u, ::Celeste::FancyText::Node, ThisTypeBaseTypesInfo);

RTTI_INFO_IMPL_HASH(4115498275u, ::Celeste::FancyText::Char, ThisTypeBaseTypesInfo);

void FancyText::Char::Draw(System::SharedPtr<Monocle::PixelFont> font, float baseSize, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 scale, float alpha)
{
    float scaleFactor = (this->Impact ? (2.f - this->Fade) : 1.f) * this->Scale;
    Microsoft::Xna::Framework::Vector2 value = Microsoft::Xna::Framework::Vector2::get_Zero();
    Microsoft::Xna::Framework::Vector2 vector = scale * scaleFactor;
    System::SharedPtr<PixelFontSize> pixelFontSize = font->Get(baseSize * System::Math::Max(vector.X, vector.Y));
    System::SharedPtr<PixelFontCharacter> pixelFontCharacter = pixelFontSize->Get(this->Character);
    vector *= baseSize / pixelFontSize->Size;
    position.X += this->Position * scale.X;
    value += (this->Shake ? (Microsoft::Xna::Framework::Vector2((float)(-1 + Calc::Random->Next(3)), (float)(-1 + Calc::Random->Next(3))) * 2.f) : Microsoft::Xna::Framework::Vector2::get_Zero());
    value += (this->Wave ? Microsoft::Xna::Framework::Vector2(0.f, (float)System::Math::Sin((double)((float)this->Index * 0.25f + Engine::get_Scene()->RawTimeActive * 8.f)) * 4.f) : Microsoft::Xna::Framework::Vector2::get_Zero());
    value.X += (float)pixelFontCharacter->XOffset;
    value.Y += (float)pixelFontCharacter->YOffset + (-8.f * (1.f - this->Fade) + this->YOffset * this->Fade);
    pixelFontCharacter->Texture->Draw(position + value * vector, Microsoft::Xna::Framework::Vector2::get_Zero(), this->Color * this->Fade * alpha, vector, this->Rotation);
}

FancyText::Char::Char() : Index(0), Character(0), Position(0), Line(0), Page(0), Delay(0), LineWidth(0), Scale(0)
    , Rotation(0), YOffset(0), Fade(0), Shake(false), Wave(false), Impact(false), IsPunctuation(false)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void FancyText::Char::GetSharedMembers(System::Object::shared_members_type& result) const
{
    FancyText::Node::GetSharedMembers(result);
    
    result.Add("Celeste::FancyText::Char::Color", this->Color);
}
#endif

RTTI_INFO_IMPL_HASH(2869768392u, ::Celeste::FancyText::Portrait, ThisTypeBaseTypesInfo);

System::String FancyText::Portrait::get_SpriteId()
{
    return System::String(u"portrait_") + this->Sprite;
}

System::String FancyText::Portrait::get_BeginAnimation()
{
    return System::String(u"begin_") + this->Animation;
}

System::String FancyText::Portrait::get_IdleAnimation()
{
    return System::String(u"idle_") + this->Animation;
}

System::String FancyText::Portrait::get_TalkAnimation()
{
    return System::String(u"talk_") + this->Animation;
}

FancyText::Portrait::Portrait() : Side(0), UpsideDown(false), Flipped(false), Pop(false), Glitchy(false)
    , SfxExpression(1)
{
}

RTTI_INFO_IMPL_HASH(2490067330u, ::Celeste::FancyText::Wait, ThisTypeBaseTypesInfo);

FancyText::Wait::Wait() : Duration(0)
{
}

RTTI_INFO_IMPL_HASH(1688190507u, ::Celeste::FancyText::Trigger, ThisTypeBaseTypesInfo);

FancyText::Trigger::Trigger() : Index(0), Silent(false)
{
}

RTTI_INFO_IMPL_HASH(253199879u, ::Celeste::FancyText::NewLine, ThisTypeBaseTypesInfo);

RTTI_INFO_IMPL_HASH(3308997442u, ::Celeste::FancyText::NewPage, ThisTypeBaseTypesInfo);

RTTI_INFO_IMPL_HASH(1910029666u, ::Celeste::FancyText::Anchor, ThisTypeBaseTypesInfo);

FancyText::Anchor::Anchor() : Position(((Celeste::FancyText::Anchors)0))
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void FancyText::Anchor::GetSharedMembers(System::Object::shared_members_type& result) const
{
    FancyText::Node::GetSharedMembers(result);
    
    result.Add("Celeste::FancyText::Anchor::Position", this->Position);
}
#endif

RTTI_INFO_IMPL_HASH(182335738u, ::Celeste::FancyText::Text, ThisTypeBaseTypesInfo);

int32_t FancyText::Text::get_Count()
{
    return this->Nodes->get_Count();
}

System::SharedPtr<FancyText::Node> FancyText::Text::idx_get(int32_t index)
{
    return this->Nodes->idx_get(index);
}

int32_t FancyText::Text::GetCharactersOnPage(int32_t start)
{
    int32_t num = 0;
    for (int32_t i = start; i < this->get_Count(); i++)
    {
        if (System::ObjectExt::Is<FancyText::Char>(this->Nodes->idx_get(i)))
        {
            num++;
        }
        else if (System::ObjectExt::Is<FancyText::NewPage>(this->Nodes->idx_get(i)))
        {
            break;
        }
    }
    return num;
}

int32_t FancyText::Text::GetNextPageStart(int32_t start)
{
    for (int32_t i = start; i < this->get_Count(); i++)
    {
        if (System::ObjectExt::Is<FancyText::NewPage>(this->Nodes->idx_get(i)))
        {
            return i + 1;
        }
    }
    return this->Nodes->get_Count();
}

float FancyText::Text::WidestLine()
{
    int32_t num = 0;
    for (int32_t i = 0; i < this->Nodes->get_Count(); i++)
    {
        if (System::ObjectExt::Is<FancyText::Char>(this->Nodes->idx_get(i)))
        {
            num = System::Math::Max(num, (int32_t)(System::AsCast<Celeste::FancyText::Char>(this->Nodes->idx_get(i)))->LineWidth);
        }
    }
    return (float)num;
}

void FancyText::Text::Draw(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Vector2 scale, float alpha, int32_t start /* = 0*/, int32_t end /* = 2147483647*/)
{
    int32_t num = System::Math::Min(this->Nodes->get_Count(), end);
    int32_t num2 = 0;
    float num3 = 0.f;
    float num4 = 0.f;
    System::SharedPtr<PixelFontSize> pixelFontSize = this->Font->Get(this->BaseSize);
    for (int32_t i = start; i < num; i++)
    {
        if (System::ObjectExt::Is<FancyText::NewLine>(this->Nodes->idx_get(i)))
        {
            if (num3 == 0.f)
            {
                num3 = 1.f;
            }
            num4 += num3;
            num3 = 0.f;
        }
        else if (System::ObjectExt::Is<FancyText::Char>(this->Nodes->idx_get(i)))
        {
            num2 = System::Math::Max(num2, (int32_t)(System::AsCast<Celeste::FancyText::Char>(this->Nodes->idx_get(i)))->LineWidth);
            num3 = System::Math::Max(num3, (System::AsCast<Celeste::FancyText::Char>(this->Nodes->idx_get(i)))->Scale);
        }
        else if (System::ObjectExt::Is<FancyText::NewPage>(this->Nodes->idx_get(i)))
        {
            break;
        }
    }
    num4 += num3;
    position -= justify * Microsoft::Xna::Framework::Vector2((float)num2, num4 * (float)pixelFontSize->LineHeight) * scale;
    num3 = 0.f;
    int32_t num5 = start;
    while (num5 < num && !(System::ObjectExt::Is<FancyText::NewPage>(this->Nodes->idx_get(num5))))
    {
        if (System::ObjectExt::Is<FancyText::NewLine>(this->Nodes->idx_get(num5)))
        {
            if (num3 == 0.f)
            {
                num3 = 1.f;
            }
            position.Y += (float)pixelFontSize->LineHeight * num3 * scale.Y;
            num3 = 0.f;
        }
        if (System::ObjectExt::Is<FancyText::Char>(this->Nodes->idx_get(num5)))
        {
            System::SharedPtr<FancyText::Char> char_ = System::AsCast<Celeste::FancyText::Char>(this->Nodes->idx_get(num5));
            char_->Draw(this->Font, this->BaseSize, position, scale, alpha);
            num3 = System::Math::Max(num3, char_->Scale);
        }
        num5++;
    }
}

void FancyText::Text::DrawJustifyPerLine(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Vector2 scale, float alpha, int32_t start /* = 0*/, int32_t end /* = 2147483647*/)
{
    int32_t num = System::Math::Min(this->Nodes->get_Count(), end);
    float num2 = 0.f;
    float num3 = 0.f;
    System::SharedPtr<PixelFontSize> pixelFontSize = this->Font->Get(this->BaseSize);
    for (int32_t i = start; i < num; i++)
    {
        if (System::ObjectExt::Is<FancyText::NewLine>(this->Nodes->idx_get(i)))
        {
            if (num2 == 0.f)
            {
                num2 = 1.f;
            }
            num3 += num2;
            num2 = 0.f;
        }
        else if (System::ObjectExt::Is<FancyText::Char>(this->Nodes->idx_get(i)))
        {
            num2 = System::Math::Max(num2, (System::AsCast<Celeste::FancyText::Char>(this->Nodes->idx_get(i)))->Scale);
        }
        else if (System::ObjectExt::Is<FancyText::NewPage>(this->Nodes->idx_get(i)))
        {
            break;
        }
    }
    num3 += num2;
    num2 = 0.f;
    int32_t num4 = start;
    while (num4 < num && !(System::ObjectExt::Is<FancyText::NewPage>(this->Nodes->idx_get(num4))))
    {
        if (System::ObjectExt::Is<FancyText::NewLine>(this->Nodes->idx_get(num4)))
        {
            if (num2 == 0.f)
            {
                num2 = 1.f;
            }
            position.Y += num2 * (float)pixelFontSize->LineHeight * scale.Y;
            num2 = 0.f;
        }
        if (System::ObjectExt::Is<FancyText::Char>(this->Nodes->idx_get(num4)))
        {
            System::SharedPtr<FancyText::Char> char_ = System::AsCast<Celeste::FancyText::Char>(this->Nodes->idx_get(num4));
            Microsoft::Xna::Framework::Vector2 value = -justify * Microsoft::Xna::Framework::Vector2(char_->LineWidth, num3 * (float)pixelFontSize->LineHeight) * scale;
            char_->Draw(this->Font, this->BaseSize, position + value, scale, alpha);
            num2 = System::Math::Max(num2, char_->Scale);
        }
        num4++;
    }
}

FancyText::Text::Text() : Lines(0), Pages(0), BaseSize(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void FancyText::Text::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::FancyText::Text::Nodes", this->Nodes);
    result.Add("Celeste::FancyText::Text::Font", this->Font);
}
#endif


RTTI_INFO_IMPL_HASH(3725517677u, ::Celeste::FancyText, ThisTypeBaseTypesInfo);

Microsoft::Xna::Framework::Color FancyText::DefaultColor = Microsoft::Xna::Framework::Color::get_LightGray();
const float FancyText::CharacterDelay = 0.01f;
const float FancyText::PeriodDelay = 0.3f;
const float FancyText::CommaDelay = 0.15f;
const float FancyText::ShakeDistance = 2.f;

System::SharedPtr<FancyText::Text> FancyText::Parse(System::String text, int32_t maxLineWidth, int32_t linesPerPage, float startFade /* = 1.f*/, System::Nullable<Microsoft::Xna::Framework::Color> defaultColor /* = nullptr*/, System::SharedPtr<Language> language /* = nullptr*/)
{
    return FancyText::MakeObject(text, maxLineWidth, linesPerPage, startFade, (defaultColor != nullptr) ? defaultColor.get_Value() : FancyText::DefaultColor, language)->Parse();
}

FancyText::FancyText(System::String text, int32_t maxLineWidth, int32_t linesPerPage, float startFade, Microsoft::Xna::Framework::Color defaultColor, System::SharedPtr<Language> language)
    : group(System::MakeObject<FancyText::Text>()), maxLineWidth(0), linesPerPage(0), startFade(0), currentLine(0)
    , currentPage(0), currentPosition(0), currentScale(1.f), currentDelay(0.01f), currentShake(false)
    , currentWave(false), currentImpact(false), currentMessedUp(false), currentCharIndex(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->text = text;
    this->maxLineWidth = maxLineWidth;
    this->linesPerPage = ((linesPerPage < 0) ? std::numeric_limits<int32_t>::max() : linesPerPage);
    this->startFade = startFade;
    this->currentColor = defaultColor;
    this->defaultColor = defaultColor;
    if (language == nullptr)
    {
        language = Dialog::Language;
    }
    this->language = language;
    this->group->Nodes = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<FancyText::Node>>>();
    this->group->Font = (this->font = Fonts::Get(language->FontFace));
    this->group->BaseSize = language->FontFaceSize;
    this->size = this->font->Get(this->group->BaseSize);
}

MEMBER_FUNCTION_MAKE_OBJECT_DEFINITION(FancyText, CODEPORTING_ARGS(System::String text, int32_t maxLineWidth, int32_t linesPerPage, float startFade, Microsoft::Xna::Framework::Color defaultColor, System::SharedPtr<Language> language), CODEPORTING_ARGS(text,maxLineWidth,linesPerPage,startFade,defaultColor,language));

System::SharedPtr<FancyText::Text> FancyText::Parse()
{
    System::ArrayPtr<System::String> array = System::Text::RegularExpressions::Regex::Split(this->text, this->language->SplitRegex);
    System::ArrayPtr<System::String> array2 = System::MakeArray<System::String>(array->get_Length());
    int32_t num = 0;
    for (int32_t i = 0; i < array->get_Length(); i++)
    {
        if (!System::String::IsNullOrEmpty(array[i]))
        {
            array2[num++] = array[i];
        }
    }
    System::SharedPtr<System::Collections::Generic::Stack<Microsoft::Xna::Framework::Color>> stack = System::MakeObject<System::Collections::Generic::Stack<Microsoft::Xna::Framework::Color>>();
    System::ArrayPtr<System::SharedPtr<FancyText::Portrait>> array3 = System::MakeArray<System::SharedPtr<Celeste::FancyText::Portrait>>(2);
    for (int32_t j = 0; j < num; j++)
    {
        if (array2[j] == u"{")
        {
            j++;
            System::String text = array2[j++];
            System::SharedPtr<System::Collections::Generic::List<System::String>> list = System::MakeObject<System::Collections::Generic::List<System::String>>();
            while (j < array2->get_Length() && array2[j] != u"}")
            {
                if (!System::String::IsNullOrWhiteSpace(array2[j]))
                {
                    list->Add(array2[j]);
                }
                j++;
            }
            float duration = 0.f;
            if (System::Single::TryParse(text, System::Globalization::NumberStyles::Float, System::Globalization::CultureInfo::get_InvariantCulture(), duration))
            {
                this->group->Nodes->Add([&]{ auto tmp_0 = System::MakeObject<FancyText::Wait>(); tmp_0->Duration = duration; return tmp_0; }());
            }
            else if (text[0] == u'#')
            {
                System::String text2 = u"";
                if (text.get_Length() > 1)
                {
                    text2 = text.Substring(1);
                }
                else if (list->get_Count() > 0)
                {
                    text2 = list->idx_get(0);
                }
                if (System::String::IsNullOrEmpty(text2))
                {
                    if (stack->get_Count() > 0)
                    {
                        this->currentColor = stack->Pop();
                    }
                    else
                    {
                        this->currentColor = this->defaultColor;
                    }
                }
                else
                {
                    stack->Push(this->currentColor);
                    if (text2 == u"red")
                    {
                        this->currentColor = Microsoft::Xna::Framework::Color::get_Red();
                    }
                    else if (text2 == u"green")
                    {
                        this->currentColor = Microsoft::Xna::Framework::Color::get_Green();
                    }
                    else if (text2 == u"blue")
                    {
                        this->currentColor = Microsoft::Xna::Framework::Color::get_Blue();
                    }
                    else
                    {
                        this->currentColor = Calc::HexToColor(text2);
                    }
                }
            }
            else if (text == u"break")
            {
                this->CalcLineWidth();
                this->currentPage++;
                this->group->Pages++;
                this->currentLine = 0;
                this->currentPosition = 0.f;
                this->group->Nodes->Add(System::MakeObject<FancyText::NewPage>());
            }
            else if (text == u"n")
            {
                this->AddNewLine();
            }
            else if (text == u">>")
            {
                float num2;
                if (list->get_Count() > 0 && System::Single::TryParse(list->idx_get(0), System::Globalization::NumberStyles::Float, System::Globalization::CultureInfo::get_InvariantCulture(), num2))
                {
                    this->currentDelay = 0.01f / num2;
                }
                else
                {
                    this->currentDelay = 0.01f;
                }
            }
            else if (System::ObjectExt::Equals(text, u"/>>"))
            {
                this->currentDelay = 0.01f;
            }
            else if (System::ObjectExt::Equals(text, u"anchor"))
            {
                FancyText::Anchors position;
                if (System::Enum<FancyText::Anchors>::TryParse(list->idx_get(0),true,position))
                {
                    this->group->Nodes->Add([&]{ auto tmp_1 = System::MakeObject<FancyText::Anchor>(); tmp_1->Position = position; return tmp_1; }());
                }
            }
            else if (System::ObjectExt::Equals(text, u"portrait") || System::ObjectExt::Equals(text, u"left") || System::ObjectExt::Equals(text, u"right"))
            {
                if (System::ObjectExt::Equals(text, u"portrait") && list->get_Count() > 0 && System::ObjectExt::Equals(list->idx_get(0), u"none"))
                {
                    System::SharedPtr<FancyText::Portrait> portrait = System::MakeObject<FancyText::Portrait>();
                    this->group->Nodes->Add(portrait);
                }
                else
                {
                    System::SharedPtr<FancyText::Portrait> portrait;
                    if (System::ObjectExt::Equals(text, u"left"))
                    {
                        portrait = array3[0];
                    }
                    else if (System::ObjectExt::Equals(text, u"right"))
                    {
                        portrait = array3[1];
                    }
                    else
                    {
                        portrait = System::MakeObject<FancyText::Portrait>();
                        
                        {
                            auto text3_enumerator = (list)->GetEnumerator();
                            while (text3_enumerator->MoveNext())
                            {
                                auto&& text3 = text3_enumerator->get_Current();
                                
                                if (System::ObjectExt::Equals(text3, u"upsidedown"))
                                {
                                    portrait->UpsideDown = true;
                                }
                                else if (System::ObjectExt::Equals(text3, u"flip"))
                                {
                                    portrait->Flipped = true;
                                }
                                else if (System::ObjectExt::Equals(text3, u"left"))
                                {
                                    portrait->Side = -1;
                                }
                                else if (System::ObjectExt::Equals(text3, u"right"))
                                {
                                    portrait->Side = 1;
                                }
                                else if (System::ObjectExt::Equals(text3, u"pop"))
                                {
                                    portrait->Pop = true;
                                }
                                else if (portrait->Sprite == nullptr)
                                {
                                    portrait->Sprite = text3;
                                }
                                else
                                {
                                    portrait->Animation = text3;
                                }
                            }
                        }
                    }
                    if (GFX::PortraitsSpriteBank->Has(portrait->get_SpriteId()))
                    {
                        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<SpriteDataSource>>> sources = GFX::PortraitsSpriteBank->SpriteData->idx_get(portrait->get_SpriteId())->Sources;
                        for (int32_t k = sources->get_Count() - 1; k >= 0; k--)
                        {
                            System::SharedPtr<System::Xml::XmlElement> xml = sources->idx_get(k)->XML;
                            if (xml != nullptr)
                            {
                                if (portrait->SfxEvent == nullptr)
                                {
                                    portrait->SfxEvent = System::String(u"event:/char/dialogue/") + Calc::Attr(xml, u"sfx", u"");
                                }
                                if (Calc::HasAttr(xml, u"glitchy"))
                                {
                                    portrait->Glitchy = Calc::AttrBool(xml, u"glitchy", false);
                                }
                                if (Calc::HasChild(xml, u"sfxs") && portrait->SfxExpression == 1)
                                {
                                    auto obj_enumerator = (xml->idx_get(u"sfxs"))->GetEnumerator();
                                    while (obj_enumerator->MoveNext())
                                    {
                                        auto&& obj = obj_enumerator->get_Current();
                                        
                                        System::SharedPtr<System::Xml::XmlElement> xmlElement = System::AsCast<System::Xml::XmlElement>(obj);
                                        if (xmlElement != nullptr && xmlElement->get_Name().Equals(portrait->Animation, System::StringComparison::InvariantCultureIgnoreCase))
                                        {
                                            portrait->SfxExpression = Calc::AttrInt(xmlElement, u"index");
                                            break;
                                        }
                                    }
                                }
                            }
                        }
                    }
                    this->group->Nodes->Add(portrait);
                    array3[(portrait->Side > 0) ? 1 : 0] = portrait;
                }
            }
            else if (System::ObjectExt::Equals(text, u"trigger") || System::ObjectExt::Equals(text, u"silent_trigger"))
            {
                System::String text4 = u"";
                for (int32_t l = 1; l < list->get_Count(); l++)
                {
                    text4 = text4 + list->idx_get(l) + u" ";
                }
                int32_t num3;
                if (System::Int32::TryParse(list->idx_get(0), num3) && num3 >= 0)
                {
                    this->group->Nodes->Add([&]{ auto tmp_2 = System::MakeObject<FancyText::Trigger>(); tmp_2->Index = num3; tmp_2->Silent = text.StartsWith(u"silent"); tmp_2->Label = text4; return tmp_2; }());
                }
            }
            else if (System::ObjectExt::Equals(text, u"*"))
            {
                this->currentShake = true;
            }
            else if (System::ObjectExt::Equals(text, u"/*"))
            {
                this->currentShake = false;
            }
            else if (System::ObjectExt::Equals(text, u"~"))
            {
                this->currentWave = true;
            }
            else if (System::ObjectExt::Equals(text, u"/~"))
            {
                this->currentWave = false;
            }
            else if (System::ObjectExt::Equals(text, u"!"))
            {
                this->currentImpact = true;
            }
            else if (System::ObjectExt::Equals(text, u"/!"))
            {
                this->currentImpact = false;
            }
            else if (System::ObjectExt::Equals(text, u"%"))
            {
                this->currentMessedUp = true;
            }
            else if (System::ObjectExt::Equals(text, u"/%"))
            {
                this->currentMessedUp = false;
            }
            else if (System::ObjectExt::Equals(text, u"big"))
            {
                this->currentScale = 1.5f;
            }
            else if (System::ObjectExt::Equals(text, u"/big"))
            {
                this->currentScale = 1.f;
            }
            else if (System::ObjectExt::Equals(text, u"s"))
            {
                int32_t num4 = 1;
                if (list->get_Count() > 0)
                {
                    System::Int32::TryParse(list->idx_get(0), num4);
                }
                this->currentPosition += (float)(5 * num4);
            }
            else if (System::ObjectExt::Equals(text, u"savedata"))
            {
                if (SaveData::Instance == nullptr)
                {
                    if (list->idx_get(0).Equals(u"name", System::StringComparison::OrdinalIgnoreCase))
                    {
                        this->AddWord(u"Madeline");
                    }
                    else
                    {
                        this->AddWord(System::String(u"[SD:") + list->idx_get(0) + u"]");
                    }
                }
                else if (list->idx_get(0).Equals(u"name", System::StringComparison::OrdinalIgnoreCase))
                {
                    if (!this->language->CanDisplay(SaveData::Instance->Name))
                    {
                        this->AddWord(Dialog::Clean(u"FILE_DEFAULT", this->language));
                    }
                    else
                    {
                        this->AddWord(SaveData::Instance->Name);
                    }
                }
                else
                {
                    System::SharedPtr<System::Reflection::FieldInfo> field = System::ObjectExt::GetType<SaveData>().GetField(list->idx_get(0));
                    this->AddWord(System::ObjectExt::ToString(field->GetValue(SaveData::Instance)));
                }
            }
        }
        else
        {
            this->AddWord(array2[j]);
        }
    }
    this->CalcLineWidth();
    return this->group;
}

void FancyText::CalcLineWidth()
{
    System::SharedPtr<FancyText::Char> char_;
    int32_t num = this->group->Nodes->get_Count() - 1;
    while (num >= 0 && char_ == nullptr)
    {
        if (System::ObjectExt::Is<FancyText::Char>(this->group->Nodes->idx_get(num)))
        {
            char_ = (System::AsCast<Celeste::FancyText::Char>(this->group->Nodes->idx_get(num)));
        }
        else if (System::ObjectExt::Is<FancyText::NewLine>(this->group->Nodes->idx_get(num)) || System::ObjectExt::Is<FancyText::NewPage>(this->group->Nodes->idx_get(num)))
        {
            return;
        }
        num--;
    }
    if (char_ != nullptr)
    {
        float lineWidth = char_->Position + (float)this->size->Get(char_->Character)->XAdvance * char_->Scale;
        char_->LineWidth = lineWidth;
        while (num >= 0 && !(System::ObjectExt::Is<FancyText::NewLine>(this->group->Nodes->idx_get(num))) && !(System::ObjectExt::Is<FancyText::NewPage>(this->group->Nodes->idx_get(num))))
        {
            if (System::ObjectExt::Is<FancyText::Char>(this->group->Nodes->idx_get(num)))
            {
                (System::AsCast<Celeste::FancyText::Char>(this->group->Nodes->idx_get(num)))->LineWidth = lineWidth;
            }
            num--;
        }
    }
}

void FancyText::AddNewLine()
{
    this->CalcLineWidth();
    this->currentLine++;
    this->currentPosition = 0.f;
    this->group->Lines++;
    if (this->currentLine > this->linesPerPage)
    {
        this->group->Pages++;
        this->currentPage++;
        this->currentLine = 0;
        this->group->Nodes->Add(System::MakeObject<FancyText::NewPage>());
        return;
    }
    this->group->Nodes->Add(System::MakeObject<FancyText::NewLine>());
}

void FancyText::AddWord(System::String word)
{
    float num = this->size->Measure(word).X * this->currentScale;
    if (this->currentPosition + num > (float)this->maxLineWidth)
    {
        this->AddNewLine();
    }
    for (int32_t i = 0; i < word.get_Length(); i++)
    {
        if ((this->currentPosition != 0.f || word[i] != u' ') && word[i] != u'\\')
        {
            System::SharedPtr<PixelFontCharacter> pixelFontCharacter = this->size->Get((int32_t)word[i]);
            if (pixelFontCharacter != nullptr)
            {
                float num2 = 0.f;
                if (i == word.get_Length() - 1 && (i == 0 || word[i - 1] != u'\\'))
                {
                    if (this->Contains(this->language->CommaCharacters, word[i]))
                    {
                        num2 = 0.15f;
                    }
                    else if (this->Contains(this->language->PeriodCharacters, word[i]))
                    {
                        num2 = 0.3f;
                    }
                }
                System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<FancyText::Node>>> nodes = this->group->Nodes;
                System::SharedPtr<FancyText::Char> char_ = System::MakeObject<FancyText::Char>();
                int32_t num3 = this->currentCharIndex;
                this->currentCharIndex = num3 + 1;
                char_->Index = num3;
                char_->Character = (int32_t)word[i];
                char_->Position = this->currentPosition;
                char_->Line = this->currentLine;
                char_->Page = this->currentPage;
                char_->Delay = (this->currentImpact ? 0.0034999999f : (this->currentDelay + num2));
                char_->Color = this->currentColor;
                char_->Scale = this->currentScale;
                char_->Rotation = (this->currentMessedUp ? ((float)Calc::Choose(Calc::Random, -1, 1) * Calc::Choose(Calc::Random, 0.17453292f, 0.34906584f)) : 0.f);
                char_->YOffset = (this->currentMessedUp ? ((float)Calc::Choose(Calc::Random, -3, -6, 3, 6)) : 0.f);
                char_->Fade = this->startFade;
                char_->Shake = this->currentShake;
                char_->Impact = this->currentImpact;
                char_->Wave = this->currentWave;
                char_->IsPunctuation = (this->Contains(this->language->CommaCharacters, word[i]) || this->Contains(this->language->PeriodCharacters, word[i]));
                nodes->Add(char_);
                this->currentPosition += (float)pixelFontCharacter->XAdvance * this->currentScale;
                int32_t num4;
                if (i < word.get_Length() - 1 && pixelFontCharacter->Kerning->TryGetValue((int32_t)word[i], num4))
                {
                    this->currentPosition += (float)num4 * this->currentScale;
                }
            }
        }
    }
}

bool FancyText::Contains(System::String str, char16_t character)
{
    for (int32_t i = 0; i < str.get_Length(); i++)
    {
        if (str[i] == character)
        {
            return true;
        }
    }
    return false;
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void FancyText::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::FancyText::language", this->language);
    result.Add("Celeste::FancyText::group", this->group);
    result.Add("Celeste::FancyText::font", this->font);
    result.Add("Celeste::FancyText::size", this->size);
    result.Add("Celeste::FancyText::defaultColor", this->defaultColor);
    result.Add("Celeste::FancyText::currentColor", this->currentColor);
}
#endif

} // namespace Celeste
