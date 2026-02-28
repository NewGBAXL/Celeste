#pragma once

#include <system/tuple.h>
#include <system/func.h>
#include <system/details/pointer_collection_helpers.h>

#include "Monocle/Wiggler.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "FMOD/Studio/EventInstance.h"
#include "Audio.h"
#include "ActiveFont.h"

namespace Celeste
{
class Language;
} // namespace Celeste
namespace Microsoft
{
namespace Xna
{
namespace Framework
{
namespace Input
{
enum class Buttons;
enum class Keys;
} // namespace Input
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Binding;
class Entity;
class Scene;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000237 RID: 567
class TextMenu : public Monocle::Entity
{
    typedef TextMenu ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    enum class InnerContentMode
    {
        OneColumn,
        TwoColumn
    };
    
    
public:

    class Item : public System::Object
    {
        typedef Item ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        bool get_Hoverable();
        float get_Width();
        
        bool Selectable;
        bool Visible;
        bool Disabled;
        bool IncludeWidthInMeasurement;
        bool AboveAll;
        System::SharedPtr<TextMenu> Container;
        System::SharedPtr<Monocle::Wiggler> SelectWiggler;
        System::SharedPtr<Monocle::Wiggler> ValueWiggler;
        System::Action<> OnEnter;
        System::Action<> OnLeave;
        System::Action<> OnPressed;
        System::Action<> OnAltPressed;
        System::Action<> OnUpdate;
        
        System::SharedPtr<TextMenu::Item> Enter(System::Action<> onEnter);
        System::SharedPtr<TextMenu::Item> Leave(System::Action<> onLeave);
        System::SharedPtr<TextMenu::Item> Pressed(System::Action<> onPressed);
        System::SharedPtr<TextMenu::Item> AltPressed(System::Action<> onPressed);
        virtual void ConfirmPressed();
        virtual void LeftPressed();
        virtual void RightPressed();
        virtual void Added();
        virtual void Update();
        virtual float LeftWidth();
        virtual float RightWidth();
        virtual float Height();
        virtual void Render(Microsoft::Xna::Framework::Vector2 position, bool highlighted);
        
        Item();
        
    protected:
    
        virtual ~Item();
        
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    class Header : public TextMenu::Item
    {
        typedef Header ThisType;
        typedef TextMenu::Item BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        static const float Scale;
        System::String Title;
        
        Header(System::String title);
        
        float LeftWidth() override;
        float Height() override;
        void Render(Microsoft::Xna::Framework::Vector2 position, bool highlighted) override;
        
    };
    
    class SubHeader : public TextMenu::Item
    {
        typedef SubHeader ThisType;
        typedef TextMenu::Item BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        static const float Scale;
        System::String Title;
        bool TopPadding;
        
        SubHeader(System::String title, bool topPadding = true);
        
        float LeftWidth() override;
        float Height() override;
        void Render(Microsoft::Xna::Framework::Vector2 position, bool highlighted) override;
        
    };
    
    template<typename T>
    class Option : public TextMenu::Item
    {
        typedef Option<T> ThisType;
        typedef TextMenu::Item BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_TEMPLATE_CLASS(ThisType, ThisTypeBaseTypesInfo);
        
        friend class TextMenu;
        
    public:
    
        System::String Label;
        int32_t Index;
        System::Action<T> OnValueChange;
        int32_t PreviousIndex;
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<System::Tuple<System::String, T>>>> Values;
        
        Option(System::String label) : Index(0), PreviousIndex(0)
            , Values(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<System::Tuple<System::String, T>>>>())
            , sine(0), lastDir(0)
        {
            this->Label = label;
            this->Selectable = true;
        }
        
        System::SharedPtr<TextMenu::Option<T>> Add(System::String label, T value, bool selected = false)
        {
            this->Values->Add(System::MakeObject<System::Tuple<System::String, T>>(label, value));
            if (selected)
            {
                this->PreviousIndex = (this->Index = this->Values->get_Count() - 1);
            }
            return System::MakeSharedPtr(this);
        }
        
        System::SharedPtr<TextMenu::Option<T>> Change(System::Action<T> action)
        {
            this->OnValueChange = action;
            return System::MakeSharedPtr(this);
        }
        
        void Added() override
        {
            this->Container->InnerContent = Celeste::TextMenu::InnerContentMode::TwoColumn;
        }
        
        void LeftPressed() override
        {
            if (this->Index > 0)
            {
                Audio::Play(u"event:/ui/main/button_toggle_off");
                this->PreviousIndex = this->Index;
                this->Index--;
                this->lastDir = -1;
                this->ValueWiggler->Start();
                if (this->OnValueChange != nullptr)
                {
                    this->OnValueChange(this->Values->idx_get(this->Index)->get_Item<1>());
                }
            }
        }
        
        void RightPressed() override
        {
            if (this->Index < this->Values->get_Count() - 1)
            {
                Audio::Play(u"event:/ui/main/button_toggle_on");
                this->PreviousIndex = this->Index;
                this->Index++;
                this->lastDir = 1;
                this->ValueWiggler->Start();
                if (this->OnValueChange != nullptr)
                {
                    this->OnValueChange(this->Values->idx_get(this->Index)->get_Item<1>());
                }
            }
        }
        
        void ConfirmPressed() override
        {
            if (this->Values->get_Count() == 2)
            {
                if (this->Index == 0)
                {
                    Audio::Play(u"event:/ui/main/button_toggle_on");
                }
                else
                {
                    Audio::Play(u"event:/ui/main/button_toggle_off");
                }
                this->PreviousIndex = this->Index;
                this->Index = 1 - this->Index;
                this->lastDir = ((this->Index == 1) ? 1 : -1);
                this->ValueWiggler->Start();
                if (this->OnValueChange != nullptr)
                {
                    this->OnValueChange(this->Values->idx_get(this->Index)->get_Item<1>());
                }
            }
        }
        
        void Update() override
        {
            this->sine += Monocle::Engine::get_RawDeltaTime();
        }
        
        float LeftWidth() override
        {
            return ActiveFont::Measure(this->Label).X + 32.f;
        }
        
        float RightWidth() override
        {
            float num = 0.f;
            
            {
                auto tuple_enumerator = (this->Values)->GetEnumerator();
                while (tuple_enumerator->MoveNext())
                {
                    auto&& tuple = tuple_enumerator->get_Current();
                    
                    num = System::Math::Max(num, ActiveFont::Measure(tuple->get_Item<0>()).X);
                }
            }
            return num + 120.f;
        }
        
        float Height() override
        {
            return ActiveFont::get_LineHeight();
        }
        
        void Render(Microsoft::Xna::Framework::Vector2 position, bool highlighted) override
        {
            float alpha = this->Container->Alpha;
            Microsoft::Xna::Framework::Color strokeColor = Microsoft::Xna::Framework::Color::get_Black() * (alpha * alpha * alpha);
            Microsoft::Xna::Framework::Color color = this->Disabled ? Microsoft::Xna::Framework::Color::get_DarkSlateGray() : ((highlighted ? this->Container->HighlightColor : Microsoft::Xna::Framework::Color::get_White()) * alpha);
            ActiveFont::DrawOutline(this->Label, position, Microsoft::Xna::Framework::Vector2(0.f, 0.5f), Microsoft::Xna::Framework::Vector2::get_One(), color, 2.f, strokeColor);
            if (this->Values->get_Count() > 0)
            {
                float num = this->RightWidth();
                ActiveFont::DrawOutline(this->Values->idx_get(this->Index)->get_Item<0>(), position + Microsoft::Xna::Framework::Vector2(this->Container->get_Width() - num * 0.5f + (float)this->lastDir * this->ValueWiggler->get_Value() * 8.f, 0.f), Microsoft::Xna::Framework::Vector2(0.5f, 0.5f), Microsoft::Xna::Framework::Vector2::get_One() * 0.8f, color, 2.f, strokeColor);
                Microsoft::Xna::Framework::Vector2 vector = Microsoft::Xna::Framework::Vector2::get_UnitX() * (highlighted ? ((float)System::Math::Sin((double)(this->sine * 4.f)) * 4.f) : 0.f);
                bool flag = this->Index > 0;
                Microsoft::Xna::Framework::Color color2 = flag ? color : (Microsoft::Xna::Framework::Color::get_DarkSlateGray() * alpha);
                Microsoft::Xna::Framework::Vector2 position2 = position + Microsoft::Xna::Framework::Vector2(this->Container->get_Width() - num + 40.f + ((this->lastDir < 0) ? (-this->ValueWiggler->get_Value() * 8.f) : 0.f), 0.f) - (flag ? vector : Microsoft::Xna::Framework::Vector2::get_Zero());
                ActiveFont::DrawOutline(u"<", position2, Microsoft::Xna::Framework::Vector2(0.5f, 0.5f), Microsoft::Xna::Framework::Vector2::get_One(), color2, 2.f, strokeColor);
                bool flag2 = this->Index < this->Values->get_Count() - 1;
                Microsoft::Xna::Framework::Color color3 = flag2 ? color : (Microsoft::Xna::Framework::Color::get_DarkSlateGray() * alpha);
                Microsoft::Xna::Framework::Vector2 position3 = position + Microsoft::Xna::Framework::Vector2(this->Container->get_Width() - 40.f + ((this->lastDir > 0) ? (this->ValueWiggler->get_Value() * 8.f) : 0.f), 0.f) + (flag2 ? vector : Microsoft::Xna::Framework::Vector2::get_Zero());
                ActiveFont::DrawOutline(u">", position3, Microsoft::Xna::Framework::Vector2(0.5f, 0.5f), Microsoft::Xna::Framework::Vector2::get_One(), color3, 2.f, strokeColor);
            }
        }
        
        void SetTemplateWeakPtr(uint32_t argument) override
        {
            switch (argument)
            {
                case 0:
                    System::Details::CollectionHelpers::SetWeakPointer(0, OnValueChange);
                    break;
                    
            }
        }
        
    protected:
    
        virtual ~Option()
        {
        }
        
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override
        {
            TextMenu::Item::GetSharedMembers(result);
            
            result.Add("Celeste::TextMenu::Option::OnValueChange", this->OnValueChange);
            result.Add("Celeste::TextMenu::Option::Values", this->Values);
        }
        #endif
        
        
        
    private:
    
        float sine;
        int32_t lastDir;
        
    };
    
    class Slider : public TextMenu::Option<int32_t>
    {
        typedef Slider ThisType;
        typedef TextMenu::Option<int32_t> BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        Slider(System::String label, System::Func<int32_t, System::String> values, int32_t min, int32_t max, int32_t value = -1);
        
        void SetTemplateWeakPtr(uint32_t argument) override;
        
    };
    
    class OnOff : public TextMenu::Option<bool>
    {
        typedef OnOff ThisType;
        typedef TextMenu::Option<bool> BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        OnOff(System::String label, bool on);
        
        void SetTemplateWeakPtr(uint32_t argument) override;
        
    };
    
    class Setting : public TextMenu::Item
    {
        typedef Setting ThisType;
        typedef TextMenu::Item BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        System::String ConfirmSfx;
        System::String Label;
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<System::Object>>> Values;
        System::SharedPtr<Monocle::Binding> Binding;
        bool BindingController;
        
        Setting(System::String label, System::String value = u"");
        Setting(System::String label, System::SharedPtr<Monocle::Binding> binding, bool controllerMode);
        
        void Set(System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Input::Keys>> keys);
        void Set(System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Input::Buttons>> buttons);
        void Added() override;
        void ConfirmPressed() override;
        float LeftWidth() override;
        float RightWidth() override;
        float Height() override;
        void Update() override;
        void Render(Microsoft::Xna::Framework::Vector2 position, bool highlighted) override;
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    private:
    
        int32_t bindingHash;
        
    };
    
    class Button : public TextMenu::Item
    {
        typedef Button ThisType;
        typedef TextMenu::Item BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        System::String ConfirmSfx;
        System::String Label;
        bool AlwaysCenter;
        
        Button(System::String label);
        
        void ConfirmPressed() override;
        float LeftWidth() override;
        float Height() override;
        void Render(Microsoft::Xna::Framework::Vector2 position, bool highlighted) override;
        
    };
    
    class LanguageButton : public TextMenu::Item
    {
        typedef LanguageButton ThisType;
        typedef TextMenu::Item BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        System::String ConfirmSfx;
        System::String Label;
        System::SharedPtr<Celeste::Language> Language;
        bool AlwaysCenter;
        
        LanguageButton(System::String label, System::SharedPtr<Celeste::Language> language);
        
        void ConfirmPressed() override;
        float LeftWidth() override;
        float RightWidth() override;
        float Height() override;
        void Render(Microsoft::Xna::Framework::Vector2 position, bool highlighted) override;
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    System::SharedPtr<TextMenu::Item> get_Current();
    void set_Current(System::SharedPtr<TextMenu::Item> value);
    float get_Width();
    float get_Height();
    float get_LeftColumnWidth();
    float get_RightColumnWidth();
    float get_ScrollableMinSize();
    int32_t get_FirstPossibleSelection();
    int32_t get_LastPossibleSelection();
    float get_ScrollTargetY();
    
    bool Focused;
    TextMenu::InnerContentMode InnerContent;
    int32_t Selection;
    Microsoft::Xna::Framework::Vector2 Justify;
    float ItemSpacing;
    float MinWidth;
    float Alpha;
    Microsoft::Xna::Framework::Color HighlightColor;
    static Microsoft::Xna::Framework::Color HighlightColorA;
    static Microsoft::Xna::Framework::Color HighlightColorB;
    System::Action<> OnESC;
    System::Action<> OnCancel;
    System::Action<> OnUpdate;
    System::Action<> OnPause;
    System::Action<> OnClose;
    bool AutoScroll;
    
    TextMenu();
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    System::SharedPtr<TextMenu> Add(System::SharedPtr<TextMenu::Item> item);
    void Clear();
    int32_t IndexOf(System::SharedPtr<TextMenu::Item> item);
    void FirstSelection();
    void MoveSelection(int32_t direction, bool wiggle = false);
    void RecalculateSize();
    float GetYOffsetOf(System::SharedPtr<TextMenu::Item> item);
    void Close();
    void CloseAndRun(System::SharedPtr<System::Collections::IEnumerator> routine, System::Action<> onClose);
    void Update() override;
    void Render() override;
    
protected:

    virtual ~TextMenu();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    float pr_Width;
    
    void set_Width(float value);
    
    float pr_Height;
    
    void set_Height(float value);
    
    float pr_LeftColumnWidth;
    
    void set_LeftColumnWidth(float value);
    
    float pr_RightColumnWidth;
    
    void set_RightColumnWidth(float value);
    
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<TextMenu::Item>>> items;
    
    System::SharedPtr<System::Collections::IEnumerator> CloseAndRunRoutine(System::SharedPtr<System::Collections::IEnumerator> routine, System::Action<> onClose);
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
};

} // namespace Celeste


