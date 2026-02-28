#include "TextMenu.h"

#include <system/setters_wrap.h>
#include <system/scope_guard.h>
#include <system/details/dispose_guard.h>
#include <system/convert.h>
#include <system/collections/ienumerator_ng.h>
#include <system/char.h>

#include "Tags.h"
#include "Settings.h"
#include "Monocle/VirtualButton.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Monocle/Binding.h"
#include "Language.h"
#include "Input.h"
#include "Dialog.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(625859304u, ::Celeste::TextMenu::Item, ThisTypeBaseTypesInfo);

bool TextMenu::Item::get_Hoverable()
{
    return this->Selectable && this->Visible && !this->Disabled;
}

float TextMenu::Item::get_Width()
{
    return this->LeftWidth() + this->RightWidth();
}

System::SharedPtr<TextMenu::Item> TextMenu::Item::Enter(System::Action<> onEnter)
{
    this->OnEnter = onEnter;
    return System::MakeSharedPtr(this);
}

System::SharedPtr<TextMenu::Item> TextMenu::Item::Leave(System::Action<> onLeave)
{
    this->OnLeave = onLeave;
    return System::MakeSharedPtr(this);
}

System::SharedPtr<TextMenu::Item> TextMenu::Item::Pressed(System::Action<> onPressed)
{
    this->OnPressed = onPressed;
    return System::MakeSharedPtr(this);
}

System::SharedPtr<TextMenu::Item> TextMenu::Item::AltPressed(System::Action<> onPressed)
{
    this->OnAltPressed = onPressed;
    return System::MakeSharedPtr(this);
}

void TextMenu::Item::ConfirmPressed()
{
}

void TextMenu::Item::LeftPressed()
{
}

void TextMenu::Item::RightPressed()
{
}

void TextMenu::Item::Added()
{
}

void TextMenu::Item::Update()
{
}

float TextMenu::Item::LeftWidth()
{
    return 0.f;
}

float TextMenu::Item::RightWidth()
{
    return 0.f;
}

float TextMenu::Item::Height()
{
    return 0.f;
}

void TextMenu::Item::Render(Microsoft::Xna::Framework::Vector2 position, bool highlighted)
{
}

TextMenu::Item::Item() : Selectable(false), Visible(true), Disabled(false), IncludeWidthInMeasurement(true)
    , AboveAll(false)
{
}

TextMenu::Item::~Item()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void TextMenu::Item::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::TextMenu::Item::Container", this->Container);
    result.Add("Celeste::TextMenu::Item::SelectWiggler", this->SelectWiggler);
    result.Add("Celeste::TextMenu::Item::ValueWiggler", this->ValueWiggler);
    result.Add("Celeste::TextMenu::Item::OnEnter", this->OnEnter);
    result.Add("Celeste::TextMenu::Item::OnLeave", this->OnLeave);
    result.Add("Celeste::TextMenu::Item::OnPressed", this->OnPressed);
    result.Add("Celeste::TextMenu::Item::OnAltPressed", this->OnAltPressed);
    result.Add("Celeste::TextMenu::Item::OnUpdate", this->OnUpdate);
}
#endif

RTTI_INFO_IMPL_HASH(1259618146u, ::Celeste::TextMenu::Header, ThisTypeBaseTypesInfo);

const float TextMenu::Header::Scale = 2.f;

TextMenu::Header::Header(System::String title)
{
    this->Title = title;
    this->Selectable = false;
    this->IncludeWidthInMeasurement = false;
}

float TextMenu::Header::LeftWidth()
{
    return ActiveFont::Measure(this->Title).X * 2.f;
}

float TextMenu::Header::Height()
{
    return ActiveFont::get_LineHeight() * 2.f;
}

void TextMenu::Header::Render(Microsoft::Xna::Framework::Vector2 position, bool highlighted)
{
    float alpha = this->Container->Alpha;
    Microsoft::Xna::Framework::Color strokeColor = Microsoft::Xna::Framework::Color::get_Black() * (alpha * alpha * alpha);
    ActiveFont::DrawEdgeOutline(this->Title, position + Microsoft::Xna::Framework::Vector2(this->Container->get_Width() * 0.5f, 0.f), Microsoft::Xna::Framework::Vector2(0.5f, 0.5f), Microsoft::Xna::Framework::Vector2::get_One() * 2.f, Microsoft::Xna::Framework::Color::get_Gray() * alpha, 4.f, Microsoft::Xna::Framework::Color::get_DarkSlateBlue() * alpha, 2.f, strokeColor);
}

RTTI_INFO_IMPL_HASH(136103608u, ::Celeste::TextMenu::SubHeader, ThisTypeBaseTypesInfo);

const float TextMenu::SubHeader::Scale = 0.6f;

TextMenu::SubHeader::SubHeader(System::String title, bool topPadding /* = true*/) : TopPadding(true)
{
    this->Title = title;
    this->Selectable = false;
    this->TopPadding = topPadding;
}

float TextMenu::SubHeader::LeftWidth()
{
    return ActiveFont::Measure(this->Title).X * 0.6f;
}

float TextMenu::SubHeader::Height()
{
    return ((this->Title.get_Length() > 0) ? (ActiveFont::get_LineHeight() * 0.6f) : 0.f) + (float)(this->TopPadding ? 48 : 0);
}

void TextMenu::SubHeader::Render(Microsoft::Xna::Framework::Vector2 position, bool highlighted)
{
    if (this->Title.get_Length() > 0)
    {
        float alpha = this->Container->Alpha;
        Microsoft::Xna::Framework::Color strokeColor = Microsoft::Xna::Framework::Color::get_Black() * (alpha * alpha * alpha);
        int32_t num = this->TopPadding ? 32 : 0;
        Microsoft::Xna::Framework::Vector2 position2 = position + ((this->Container->InnerContent == Celeste::TextMenu::InnerContentMode::TwoColumn) ? Microsoft::Xna::Framework::Vector2(0.f, (float)num) : Microsoft::Xna::Framework::Vector2(this->Container->get_Width() * 0.5f, (float)num));
        Microsoft::Xna::Framework::Vector2 justify((this->Container->InnerContent == Celeste::TextMenu::InnerContentMode::TwoColumn) ? 0.f : 0.5f, 0.5f);
        ActiveFont::DrawOutline(this->Title, position2, justify, Microsoft::Xna::Framework::Vector2::get_One() * 0.6f, Microsoft::Xna::Framework::Color::get_Gray() * alpha, 2.f, strokeColor);
    }
}

RTTI_INFO_IMPL_HASH(2393476118u, ::Celeste::TextMenu::Slider, ThisTypeBaseTypesInfo);

TextMenu::Slider::Slider(System::String label, System::Func<int32_t, System::String> values, int32_t min, int32_t max, int32_t value /* = -1*/)
    : TextMenu::Option<int32_t>(label)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    for (int32_t i = min; i <= max; i++)
    {
        Celeste::TextMenu::Option<int32_t>::Add(values(i), i, value == i);
    }
}

void ::Celeste::TextMenu::Slider::SetTemplateWeakPtr(uint32_t argument)
{
}

RTTI_INFO_IMPL_HASH(2123750971u, ::Celeste::TextMenu::OnOff, ThisTypeBaseTypesInfo);

TextMenu::OnOff::OnOff(System::String label, bool on) : TextMenu::Option<bool>(label)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Celeste::TextMenu::Option<bool>::Add(Dialog::Clean(u"options_off", nullptr), false, !on);
    Celeste::TextMenu::Option<bool>::Add(Dialog::Clean(u"options_on", nullptr), true, on);
}

void ::Celeste::TextMenu::OnOff::SetTemplateWeakPtr(uint32_t argument)
{
}

RTTI_INFO_IMPL_HASH(3793891099u, ::Celeste::TextMenu::Setting, ThisTypeBaseTypesInfo);

TextMenu::Setting::Setting(System::String label, System::String value /* = u""*/)
    : ConfirmSfx(u"event:/ui/main/button_select")
    , Values(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<System::Object>>>())
    , BindingController(false), bindingHash(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Label = label;
    this->Values->Add(System::ExplicitCast<System::Object>(value));
    this->Selectable = true;
}

TextMenu::Setting::Setting(System::String label, System::SharedPtr<Monocle::Binding> binding, bool controllerMode)
    : Setting(label, u"")
{
    this->Binding = binding;
    this->BindingController = controllerMode;
    this->bindingHash = 0;
}

void TextMenu::Setting::Set(System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Input::Keys>> keys)
{
    this->Values->Clear();
    int32_t i = 0;
    int32_t num = System::Math::Min(Input::MaxBindings, keys->get_Count());
    while (i < num)
    {
        if (keys->idx_get(i) != Microsoft::Xna::Framework::Input::Keys::None)
        {
            System::SharedPtr<MTexture> mtexture = Input::GuiKey(keys->idx_get(i), nullptr);
            if (mtexture != nullptr)
            {
                this->Values->Add(mtexture);
            }
            else
            {
                System::String text = System::ObjectExt::ToString(keys->idx_get(i));
                System::String text2 = u"";
                for (int32_t j = 0; j < text.get_Length(); j++)
                {
                    if (j > 0 && System::Char::IsUpper(text[j]))
                    {
                        text2 += u" ";
                    }
                    text2 += System::Convert::ToString(text[j]);
                }
                this->Values->Add(System::ExplicitCast<System::Object>(text2));
            }
        }
        i++;
    }
}

void TextMenu::Setting::Set(System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Input::Buttons>> buttons)
{
    this->Values->Clear();
    int32_t i = 0;
    int32_t num = System::Math::Min(Input::MaxBindings, buttons->get_Count());
    while (i < num)
    {
        System::SharedPtr<MTexture> mtexture = Input::GuiSingleButton(buttons->idx_get(i), Celeste::Input::PrefixMode::Latest, nullptr);
        if (mtexture != nullptr)
        {
            this->Values->Add(mtexture);
        }
        else
        {
            System::String text = System::ObjectExt::ToString(buttons->idx_get(i));
            System::String text2 = u"";
            for (int32_t j = 0; j < text.get_Length(); j++)
            {
                if (j > 0 && System::Char::IsUpper(text[j]))
                {
                    text2 += u" ";
                }
                text2 += System::Convert::ToString(text[j]);
            }
            this->Values->Add(System::ExplicitCast<System::Object>(text2));
        }
        i++;
    }
}

void TextMenu::Setting::Added()
{
    this->Container->InnerContent = Celeste::TextMenu::InnerContentMode::TwoColumn;
}

void TextMenu::Setting::ConfirmPressed()
{
    Audio::Play(this->ConfirmSfx);
    Celeste::TextMenu::Item::ConfirmPressed();
}

float TextMenu::Setting::LeftWidth()
{
    return ActiveFont::Measure(this->Label).X;
}

float TextMenu::Setting::RightWidth()
{
    float num = 0.f;
    
    {
        auto obj_enumerator = (this->Values)->GetEnumerator();
        while (obj_enumerator->MoveNext())
        {
            auto&& obj = obj_enumerator->get_Current();
            
            if (System::ObjectExt::Is<MTexture>(obj))
            {
                num += (float)(System::AsCast<Monocle::MTexture>(obj))->get_Width();
            }
            else if (System::ObjectExt::Is<System::String>(obj))
            {
                num += ActiveFont::Measure(System::AsCast<System::String>(obj)).X * 0.7f + 16.f;
            }
        }
    }
    return num;
}

float TextMenu::Setting::Height()
{
    return ActiveFont::get_LineHeight() * 1.2f;
}

// Using statement is translated using System::Details::DisposeGuard class which may store exception and then throw from destructor.
// We block the warnings related as these are false alarms (the exception, if caught, will be re-thrown from the destructor).
#if defined(__MSVC__)
#pragma warning( push )
#pragma warning(disable : 4715)
#pragma warning(disable : 4700)
#pragma warning(disable : 4701)
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wreturn-type"
#endif
void TextMenu::Setting::Update()
{
    if (this->Binding != nullptr)
    {
        int32_t num = 17;
        if (this->BindingController)
        {
            {
                System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Input::Buttons>::Enumerator> enumerator = System::ExplicitCast<System::Collections::Generic::List<Microsoft::Xna::Framework::Input::Buttons>::Enumerator>(this->Binding->Controller->GetEnumerator());
                // Clearing resources under 'using' statement
                System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator});
                // ------------------------------------------
                
                try
                {
                    while (enumerator->MoveNext())
                    {
                        Microsoft::Xna::Framework::Input::Buttons buttons = enumerator->get_Current();
                        num = num * 31 + System::ObjectExt::GetHashCode(buttons);
                    }
                    goto IL_A5;
                }
                catch(...)
                {
                    __dispose_guard_0.SetCurrentException(std::current_exception());
                }
            }
        }
        
        {
            auto keys_enumerator = (this->Binding->Keyboard)->GetEnumerator();
            while (keys_enumerator->MoveNext())
            {
                auto&& keys = keys_enumerator->get_Current();
                
                num = num * 31 + System::ObjectExt::GetHashCode(keys);
            }
        }
        IL_A5:
        if (num != this->bindingHash)
        {
            this->bindingHash = num;
            if (this->BindingController)
            {
                this->Set(this->Binding->Controller);
                return;
            }
            this->Set(this->Binding->Keyboard);
        }
    }
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

void TextMenu::Setting::Render(Microsoft::Xna::Framework::Vector2 position, bool highlighted)
{
    float alpha = this->Container->Alpha;
    Microsoft::Xna::Framework::Color strokeColor = Microsoft::Xna::Framework::Color::get_Black() * (alpha * alpha * alpha);
    Microsoft::Xna::Framework::Color color = this->Disabled ? Microsoft::Xna::Framework::Color::get_DarkSlateGray() : ((highlighted ? this->Container->HighlightColor : Microsoft::Xna::Framework::Color::get_White()) * alpha);
    ActiveFont::DrawOutline(this->Label, position, Microsoft::Xna::Framework::Vector2(0.f, 0.5f), Microsoft::Xna::Framework::Vector2::get_One(), color, 2.f, strokeColor);
    float num = this->RightWidth();
    
    {
        auto obj_enumerator = (this->Values)->GetEnumerator();
        while (obj_enumerator->MoveNext())
        {
            auto&& obj = obj_enumerator->get_Current();
            
            if (System::ObjectExt::Is<MTexture>(obj))
            {
                System::SharedPtr<MTexture> mtexture = System::AsCast<Monocle::MTexture>(obj);
                mtexture->DrawJustified(position + Microsoft::Xna::Framework::Vector2(this->Container->get_Width() - num, 0.f), Microsoft::Xna::Framework::Vector2(0.f, 0.5f), Microsoft::Xna::Framework::Color::get_White() * alpha);
                num -= (float)mtexture->get_Width();
            }
            else if (System::ObjectExt::Is<System::String>(obj))
            {
                System::String text = System::AsCast<System::String>(obj);
                float num2 = ActiveFont::Measure(System::AsCast<System::String>(obj)).X * 0.7f + 16.f;
                ActiveFont::DrawOutline(text, position + Microsoft::Xna::Framework::Vector2(this->Container->get_Width() - num + num2 * 0.5f, 0.f), Microsoft::Xna::Framework::Vector2(0.5f, 0.5f), Microsoft::Xna::Framework::Vector2::get_One() * 0.7f, Microsoft::Xna::Framework::Color::get_LightGray() * alpha, 2.f, strokeColor);
                num -= num2;
            }
        }
    }
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void TextMenu::Setting::GetSharedMembers(System::Object::shared_members_type& result) const
{
    TextMenu::Item::GetSharedMembers(result);
    
    result.Add("Celeste::TextMenu::Setting::Values", this->Values);
    result.Add("Celeste::TextMenu::Setting::Binding", this->Binding);
}
#endif

RTTI_INFO_IMPL_HASH(2159829159u, ::Celeste::TextMenu::Button, ThisTypeBaseTypesInfo);

TextMenu::Button::Button(System::String label) : ConfirmSfx(u"event:/ui/main/button_select"), AlwaysCenter(false)
{
    this->Label = label;
    this->Selectable = true;
}

void TextMenu::Button::ConfirmPressed()
{
    if (!System::String::IsNullOrEmpty(this->ConfirmSfx))
    {
        Audio::Play(this->ConfirmSfx);
    }
    Celeste::TextMenu::Item::ConfirmPressed();
}

float TextMenu::Button::LeftWidth()
{
    return ActiveFont::Measure(this->Label).X;
}

float TextMenu::Button::Height()
{
    return ActiveFont::get_LineHeight();
}

void TextMenu::Button::Render(Microsoft::Xna::Framework::Vector2 position, bool highlighted)
{
    float alpha = this->Container->Alpha;
    Microsoft::Xna::Framework::Color color = this->Disabled ? Microsoft::Xna::Framework::Color::get_DarkSlateGray() : ((highlighted ? this->Container->HighlightColor : Microsoft::Xna::Framework::Color::get_White()) * alpha);
    Microsoft::Xna::Framework::Color strokeColor = Microsoft::Xna::Framework::Color::get_Black() * (alpha * alpha * alpha);
    bool flag = this->Container->InnerContent == Celeste::TextMenu::InnerContentMode::TwoColumn && !this->AlwaysCenter;
    Microsoft::Xna::Framework::Vector2 position2 = position + (flag ? Microsoft::Xna::Framework::Vector2::get_Zero() : Microsoft::Xna::Framework::Vector2(this->Container->get_Width() * 0.5f, 0.f));
    Microsoft::Xna::Framework::Vector2 justify = (flag && !this->AlwaysCenter) ? Microsoft::Xna::Framework::Vector2(0.f, 0.5f) : Microsoft::Xna::Framework::Vector2(0.5f, 0.5f);
    ActiveFont::DrawOutline(this->Label, position2, justify, Microsoft::Xna::Framework::Vector2::get_One(), color, 2.f, strokeColor);
}

RTTI_INFO_IMPL_HASH(4221847967u, ::Celeste::TextMenu::LanguageButton, ThisTypeBaseTypesInfo);

TextMenu::LanguageButton::LanguageButton(System::String label, System::SharedPtr<Celeste::Language> language)
    : ConfirmSfx(u"event:/ui/main/button_select"), AlwaysCenter(false)
{
    this->Label = label;
    this->Language = language;
    this->Selectable = true;
}

void TextMenu::LanguageButton::ConfirmPressed()
{
    Audio::Play(this->ConfirmSfx);
    Celeste::TextMenu::Item::ConfirmPressed();
}

float TextMenu::LanguageButton::LeftWidth()
{
    return ActiveFont::Measure(this->Label).X;
}

float TextMenu::LanguageButton::RightWidth()
{
    return (float)this->Language->Icon->get_Width();
}

float TextMenu::LanguageButton::Height()
{
    return ActiveFont::get_LineHeight();
}

void TextMenu::LanguageButton::Render(Microsoft::Xna::Framework::Vector2 position, bool highlighted)
{
    float alpha = this->Container->Alpha;
    Microsoft::Xna::Framework::Color color = this->Disabled ? Microsoft::Xna::Framework::Color::get_DarkSlateGray() : ((highlighted ? this->Container->HighlightColor : Microsoft::Xna::Framework::Color::get_White()) * alpha);
    Microsoft::Xna::Framework::Color strokeColor = Microsoft::Xna::Framework::Color::get_Black() * (alpha * alpha * alpha);
    ActiveFont::DrawOutline(this->Label, position, Microsoft::Xna::Framework::Vector2(0.f, 0.5f), Microsoft::Xna::Framework::Vector2::get_One(), color, 2.f, strokeColor);
    this->Language->Icon->DrawJustified(position + Microsoft::Xna::Framework::Vector2(this->Container->get_Width() - this->RightWidth(), 0.f), Microsoft::Xna::Framework::Vector2(0.f, 0.5f), Microsoft::Xna::Framework::Color::get_White(), 1.f);
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void TextMenu::LanguageButton::GetSharedMembers(System::Object::shared_members_type& result) const
{
    TextMenu::Item::GetSharedMembers(result);
    
    result.Add("Celeste::TextMenu::LanguageButton::Language", this->Language);
}
#endif


RTTI_INFO_IMPL_HASH(2298054069u, ::Celeste::TextMenu, ThisTypeBaseTypesInfo);

Microsoft::Xna::Framework::Color TextMenu::HighlightColorA;
Microsoft::Xna::Framework::Color TextMenu::HighlightColorB;

TextMenu::__StaticConstructor__ TextMenu::s_constructor__;

System::SharedPtr<TextMenu::Item> TextMenu::get_Current()
{
    if (this->items->get_Count() <= 0 || this->Selection < 0)
    {
        return nullptr;
    }
    return this->items->idx_get(this->Selection);
}

void TextMenu::set_Current(System::SharedPtr<TextMenu::Item> value)
{
    this->Selection = this->items->IndexOf(value);
}

float TextMenu::get_Width()
{
    return pr_Width;
}

void TextMenu::set_Width(float value)
{
    pr_Width = value;
}

float TextMenu::get_Height()
{
    return pr_Height;
}

void TextMenu::set_Height(float value)
{
    pr_Height = value;
}

float TextMenu::get_LeftColumnWidth()
{
    return pr_LeftColumnWidth;
}

void TextMenu::set_LeftColumnWidth(float value)
{
    pr_LeftColumnWidth = value;
}

float TextMenu::get_RightColumnWidth()
{
    return pr_RightColumnWidth;
}

void TextMenu::set_RightColumnWidth(float value)
{
    pr_RightColumnWidth = value;
}

float TextMenu::get_ScrollableMinSize()
{
    return (float)(Engine::get_Height() - 300);
}

int32_t TextMenu::get_FirstPossibleSelection()
{
    for (int32_t i = 0; i < this->items->get_Count(); i++)
    {
        if (this->items->idx_get(i) != nullptr && this->items->idx_get(i)->get_Hoverable())
        {
            return i;
        }
    }
    return 0;
}

int32_t TextMenu::get_LastPossibleSelection()
{
    for (int32_t i = this->items->get_Count() - 1; i >= 0; i--)
    {
        if (this->items->idx_get(i) != nullptr && this->items->idx_get(i)->get_Hoverable())
        {
            return i;
        }
    }
    return 0;
}

float TextMenu::get_ScrollTargetY()
{
    float min = (float)(Engine::get_Height() - 150) - this->get_Height() * this->Justify.Y;
    float max = 150.f + this->get_Height() * this->Justify.Y;
    return Calc::Clamp((float)(Engine::get_Height() / 2) + this->get_Height() * this->Justify.Y - this->GetYOffsetOf(this->get_Current()), min, max);
}

TextMenu::TextMenu() : pr_Width(0), pr_Height(0), pr_LeftColumnWidth(0), pr_RightColumnWidth(0), Focused(true)
    , InnerContent(((Celeste::TextMenu::InnerContentMode)0)), Selection(-1), ItemSpacing(4.f), MinWidth(0), Alpha(1.f)
    , HighlightColor(Microsoft::Xna::Framework::Color::get_White()), AutoScroll(true)
    , items(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<TextMenu::Item>>>())
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Tag((BitTag::to_Int32(Tags::PauseUpdate) | BitTag::to_Int32(Tags::HUD)));
    this->Position = Microsoft::Xna::Framework::Vector2((float)Engine::get_Width(), (float)Engine::get_Height()) / 2.f;
    this->Justify = Microsoft::Xna::Framework::Vector2(0.5f, 0.5f);
}

void TextMenu::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    if (this->AutoScroll)
    {
        if (this->get_Height() > this->get_ScrollableMinSize())
        {
            this->Position.Y = this->get_ScrollTargetY();
            return;
        }
        this->Position.Y = 540.f;
    }
}

System::SharedPtr<TextMenu> TextMenu::Add(System::SharedPtr<TextMenu::Item> item)
{
    this->items->Add(item);
    item->Container = System::MakeSharedPtr(this);
    Monocle::Entity::Add(item->ValueWiggler = Wiggler::Create(0.25f, 3.f, static_cast<System::Action<float>>(nullptr), false, false));
    Monocle::Entity::Add(item->SelectWiggler = Wiggler::Create(0.25f, 3.f, static_cast<System::Action<float>>(nullptr), false, false));
    item->ValueWiggler->UseRawDeltaTime = (item->SelectWiggler->UseRawDeltaTime = true);
    if (this->Selection == -1)
    {
        this->FirstSelection();
    }
    this->RecalculateSize();
    item->Added();
    return System::MakeSharedPtr(this);
}

void TextMenu::Clear()
{
    this->items = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<TextMenu::Item>>>();
}

int32_t TextMenu::IndexOf(System::SharedPtr<TextMenu::Item> item)
{
    return this->items->IndexOf(item);
}

void TextMenu::FirstSelection()
{
    this->Selection = -1;
    this->MoveSelection(1, false);
}

// Using statement is translated using System::Details::DisposeGuard class which may store exception and then throw from destructor.
// We block the warnings related as these are false alarms (the exception, if caught, will be re-thrown from the destructor).
#if defined(__MSVC__)
#pragma warning( push )
#pragma warning(disable : 4715)
#pragma warning(disable : 4700)
#pragma warning(disable : 4701)
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wreturn-type"
#endif
void TextMenu::MoveSelection(int32_t direction, bool wiggle /* = false*/)
{
    int32_t selection = this->Selection;
    direction = System::Math::Sign(direction);
    int32_t num = 0;
    {
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<TextMenu::Item>>::Enumerator> enumerator = System::ExplicitCast<System::Collections::Generic::List<System::SharedPtr<TextMenu::Item>>::Enumerator>(this->items->GetEnumerator());
        // Clearing resources under 'using' statement
        System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator});
        // ------------------------------------------
        
        try
        {
            while (enumerator->MoveNext())
            {
                if (enumerator->get_Current()->get_Hoverable())
                {
                    num++;
                }
            }
        }
        catch(...)
        {
            __dispose_guard_0.SetCurrentException(std::current_exception());
        }
    }
    bool flag = num > 2;
    for (; ; )
    {
        this->Selection += direction;
        if (flag)
        {
            if (this->Selection < 0)
            {
                this->Selection = this->items->get_Count() - 1;
            }
            else if (this->Selection >= this->items->get_Count())
            {
                this->Selection = 0;
            }
        }
        else if (this->Selection < 0 || this->Selection > this->items->get_Count() - 1)
        {
            break;
        }
        if (this->get_Current()->get_Hoverable())
        {
            goto IL_E9;
        }
    }
    this->Selection = Calc::Clamp(this->Selection, 0, this->items->get_Count() - 1);
    IL_E9:
    if (!this->get_Current()->get_Hoverable())
    {
        this->Selection = selection;
    }
    if (this->Selection != selection && this->get_Current() != nullptr)
    {
        if (selection >= 0 && this->items->idx_get(selection) != nullptr && this->items->idx_get(selection)->OnLeave != nullptr)
        {
            this->items->idx_get(selection)->OnLeave();
        }
        if (this->get_Current()->OnEnter != nullptr)
        {
            this->get_Current()->OnEnter();
        }
        if (wiggle)
        {
            Audio::Play((direction > 0) ? System::String(u"event:/ui/main/rollover_down") : System::String(u"event:/ui/main/rollover_up"));
            this->get_Current()->SelectWiggler->Start();
        }
    }
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

void TextMenu::RecalculateSize()
{
    this->set_LeftColumnWidth((System::setter_wrap(static_cast<TextMenu*>(this), &TextMenu::set_RightColumnWidth, (System::setter_wrap(static_cast<TextMenu*>(this), &TextMenu::set_Height, 0.f)))));
    
    {
        auto item_enumerator = (this->items)->GetEnumerator();
        while (item_enumerator->MoveNext())
        {
            auto&& item = item_enumerator->get_Current();
            
            if (item->IncludeWidthInMeasurement)
            {
                this->set_LeftColumnWidth(System::Math::Max(this->get_LeftColumnWidth(), item->LeftWidth()));
            }
        }
    }
    
    {
        auto item2_enumerator = (this->items)->GetEnumerator();
        while (item2_enumerator->MoveNext())
        {
            auto&& item2 = item2_enumerator->get_Current();
            
            if (item2->IncludeWidthInMeasurement)
            {
                this->set_RightColumnWidth(System::Math::Max(this->get_RightColumnWidth(), item2->RightWidth()));
            }
        }
    }
    
    {
        auto item3_enumerator = (this->items)->GetEnumerator();
        while (item3_enumerator->MoveNext())
        {
            auto&& item3 = item3_enumerator->get_Current();
            
            if (item3->Visible)
            {
                System::setter_add_wrap(static_cast<TextMenu*>(this), &TextMenu::get_Height, &TextMenu::set_Height, item3->Height() + this->ItemSpacing);
            }
        }
    }
    System::setter_sub_wrap(static_cast<TextMenu*>(this), &TextMenu::get_Height, &TextMenu::set_Height, this->ItemSpacing);
    this->set_Width(System::Math::Max(this->MinWidth, this->get_LeftColumnWidth() + this->get_RightColumnWidth()));
}

float TextMenu::GetYOffsetOf(System::SharedPtr<TextMenu::Item> item)
{
    if (item == nullptr)
    {
        return 0.f;
    }
    float num = 0.f;
    
    {
        auto item2_enumerator = (this->items)->GetEnumerator();
        while (item2_enumerator->MoveNext())
        {
            auto&& item2 = item2_enumerator->get_Current();
            
            if (item->Visible)
            {
                num += item2->Height() + this->ItemSpacing;
            }
            if (item2 == item)
            {
                break;
            }
        }
    }
    return num - item->Height() * 0.5f - this->ItemSpacing;
}

void TextMenu::Close()
{
    if (this->get_Current() != nullptr && this->get_Current()->OnLeave != nullptr)
    {
        this->get_Current()->OnLeave();
    }
    if (this->OnClose != nullptr)
    {
        this->OnClose();
    }
    Monocle::Entity::RemoveSelf();
}

void TextMenu::CloseAndRun(System::SharedPtr<System::Collections::IEnumerator> routine, System::Action<> onClose)
{
    this->Focused = false;
    this->Visible = false;
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->CloseAndRunRoutine(routine, onClose), true));
}

System::SharedPtr<System::Collections::IEnumerator> TextMenu::CloseAndRunRoutine(System::SharedPtr<System::Collections::IEnumerator> routine, System::Action<> onClose)
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return routine;
    
    if (onClose != nullptr)
    {
        onClose();
    }
    this->Close();
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void TextMenu::Update()
{
    Monocle::Entity::Update();
    if (this->OnUpdate != nullptr)
    {
        this->OnUpdate();
    }
    if (this->Focused)
    {
        if (Input::MenuDown->get_Pressed())
        {
            if (!Input::MenuDown->get_Repeating() || this->Selection != this->get_LastPossibleSelection())
            {
                this->MoveSelection(1, true);
            }
        }
        else if (Input::MenuUp->get_Pressed() && (!Input::MenuUp->get_Repeating() || this->Selection != this->get_FirstPossibleSelection()))
        {
            this->MoveSelection(-1, true);
        }
        if (this->get_Current() != nullptr)
        {
            if (Input::MenuLeft->get_Pressed())
            {
                this->get_Current()->LeftPressed();
            }
            if (Input::MenuRight->get_Pressed())
            {
                this->get_Current()->RightPressed();
            }
            if (Input::MenuConfirm->get_Pressed())
            {
                this->get_Current()->ConfirmPressed();
                if (this->get_Current()->OnPressed != nullptr)
                {
                    this->get_Current()->OnPressed();
                }
            }
            if (Input::MenuJournal->get_Pressed() && this->get_Current()->OnAltPressed != nullptr)
            {
                this->get_Current()->OnAltPressed();
            }
        }
        if (!Input::MenuConfirm->get_Pressed())
        {
            if (Input::MenuCancel->get_Pressed() && this->OnCancel != nullptr)
            {
                this->OnCancel();
            }
            else if (Input::ESC->get_Pressed() && this->OnESC != nullptr)
            {
                Input::ESC->ConsumeBuffer();
                this->OnESC();
            }
            else if (Input::Pause->get_Pressed() && this->OnPause != nullptr)
            {
                Input::Pause->ConsumeBuffer();
                this->OnPause();
            }
        }
    }
    
    {
        auto item_enumerator = (this->items)->GetEnumerator();
        while (item_enumerator->MoveNext())
        {
            auto&& item = item_enumerator->get_Current();
            
            if (item->OnUpdate != nullptr)
            {
                item->OnUpdate();
            }
            item->Update();
        }
    }
    if (Settings::Instance->DisableFlashes)
    {
        this->HighlightColor = TextMenu::HighlightColorA;
    }
    else if (Engine::get_Scene()->OnRawInterval(0.1f))
    {
        if (this->HighlightColor == TextMenu::HighlightColorA)
        {
            this->HighlightColor = TextMenu::HighlightColorB;
        }
        else
        {
            this->HighlightColor = TextMenu::HighlightColorA;
        }
    }
    if (this->AutoScroll)
    {
        if (this->get_Height() > this->get_ScrollableMinSize())
        {
            this->Position.Y = this->Position.Y + (this->get_ScrollTargetY() - this->Position.Y) * (1.f - (float)System::Math::Pow(0.009999999776482582, (double)Engine::get_RawDeltaTime()));
            return;
        }
        this->Position.Y = 540.f;
    }
}

void TextMenu::Render()
{
    this->RecalculateSize();
    Microsoft::Xna::Framework::Vector2 vector = this->Position - this->Justify * Microsoft::Xna::Framework::Vector2(this->get_Width(), this->get_Height());
    Microsoft::Xna::Framework::Vector2 value = vector;
    bool flag = false;
    
    {
        auto item_enumerator = (this->items)->GetEnumerator();
        while (item_enumerator->MoveNext())
        {
            auto&& item = item_enumerator->get_Current();
            
            if (item->Visible)
            {
                float num = item->Height();
                if (!item->AboveAll)
                {
                    item->Render(value + Microsoft::Xna::Framework::Vector2(0.f, num * 0.5f + item->SelectWiggler->get_Value() * 8.f), this->Focused && this->get_Current() == item);
                }
                else
                {
                    flag = true;
                }
                value.Y += num + this->ItemSpacing;
            }
        }
    }
    if (flag)
    {
        value = vector;
        
        {
            auto item2_enumerator = (this->items)->GetEnumerator();
            while (item2_enumerator->MoveNext())
            {
                auto&& item2 = item2_enumerator->get_Current();
                
                if (item2->Visible)
                {
                    float num2 = item2->Height();
                    if (item2->AboveAll)
                    {
                        item2->Render(value + Microsoft::Xna::Framework::Vector2(0.f, num2 * 0.5f + item2->SelectWiggler->get_Value() * 8.f), this->Focused && this->get_Current() == item2);
                    }
                    value.Y += num2 + this->ItemSpacing;
                }
            }
        }
    }
}

TextMenu::__StaticConstructor__::__StaticConstructor__()
{
    HighlightColorA = Calc::HexToColor(u"84FF54");
    HighlightColorB = Calc::HexToColor(u"FCFF59");
}

TextMenu::~TextMenu()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void TextMenu::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::TextMenu::InnerContent", this->InnerContent);
    result.Add("Celeste::TextMenu::Justify", this->Justify);
    result.Add("Celeste::TextMenu::HighlightColor", this->HighlightColor);
    result.Add("Celeste::TextMenu::OnESC", this->OnESC);
    result.Add("Celeste::TextMenu::OnCancel", this->OnCancel);
    result.Add("Celeste::TextMenu::OnUpdate", this->OnUpdate);
    result.Add("Celeste::TextMenu::OnPause", this->OnPause);
    result.Add("Celeste::TextMenu::OnClose", this->OnClose);
    result.Add("Celeste::TextMenu::items", this->items);
}
#endif

} // namespace Celeste
