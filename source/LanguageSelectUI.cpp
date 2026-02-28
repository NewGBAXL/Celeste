#include "LanguageSelectUI.h"

#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/details/lambda_capture_holder.h>
#include <system/details/dispose_guard.h>
#include <system/collections/list.h>
#include <system/collections/dictionary.h>
#include <system/action.h>
#include <functional>
#include <cstdint>

#include "Tags.h"
#include "Settings.h"
#include "Monocle/PixelFont.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Monocle/Atlas.h"
#include "Language.h"
#include "GFX.h"
#include "Fonts.h"
#include "Dialog.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3873573406u, ::Celeste::LanguageSelectUI::LanguageOption, ThisTypeBaseTypesInfo);

bool LanguageSelectUI::LanguageOption::get_Selected()
{
    return this->Container->get_Current() == this;
}

LanguageSelectUI::LanguageOption::LanguageOption(System::SharedPtr<Celeste::Language> language) : selectedEase(0)
{
    this->Selectable = true;
    this->Language = language;
}

void LanguageSelectUI::LanguageOption::Added()
{
    this->Container->InnerContent = Celeste::TextMenu::InnerContentMode::OneColumn;
    if (Dialog::Language == this->Language)
    {
        this->Container->set_Current(System::MakeSharedPtr(this));
    }
}

float LanguageSelectUI::LanguageOption::LeftWidth()
{
    return (float)this->Language->Icon->get_Width();
}

float LanguageSelectUI::LanguageOption::Height()
{
    return (float)this->Language->Icon->get_Height();
}

void LanguageSelectUI::LanguageOption::Update()
{
    this->selectedEase = Calc::Approach(this->selectedEase, this->get_Selected() ? 1.f : 0.f, Engine::get_DeltaTime() * 5.f);
}

void LanguageSelectUI::LanguageOption::Render(Microsoft::Xna::Framework::Vector2 position, bool highlighted)
{
    Microsoft::Xna::Framework::Color color = this->Disabled ? Microsoft::Xna::Framework::Color::get_DarkSlateGray() : ((highlighted ? this->Container->HighlightColor : Microsoft::Xna::Framework::Color::get_White()) * this->Container->Alpha);
    position += (1.f - Ease::CubeOut(this->Container->Alpha)) * Microsoft::Xna::Framework::Vector2::get_UnitY() * 32.f;
    if (this->get_Selected())
    {
        GFX::Gui->idx_get(u"dotarrow_outline")->DrawCentered(position, color);
    }
    position += Microsoft::Xna::Framework::Vector2::get_UnitX() * Ease::CubeInOut(this->selectedEase) * 32.f;
    this->Language->Icon->DrawJustified(position, Microsoft::Xna::Framework::Vector2(0.f, 0.5f), Microsoft::Xna::Framework::Color::get_White() * this->Container->Alpha, 1.f);
}

LanguageSelectUI::LanguageOption::~LanguageOption()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void LanguageSelectUI::LanguageOption::GetSharedMembers(System::Object::shared_members_type& result) const
{
    TextMenu::Item::GetSharedMembers(result);
    
    result.Add("Celeste::LanguageSelectUI::LanguageOption::Language", this->Language);
}
#endif


RTTI_INFO_IMPL_HASH(2397326225u, ::Celeste::LanguageSelectUI, ThisTypeBaseTypesInfo);

void LanguageSelectUI::_anonymous_method_0(System::SharedPtr<LanguageSelectUI> self)
{
    this->open = false;
    this->Focused = false;
}

LanguageSelectUI::LanguageSelectUI() : open(true)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Celeste::TextMenu::set_Tag((BitTag::to_Int32(Tags::HUD) | BitTag::to_Int32(Tags::PauseUpdate)));
    this->Alpha = 0.f;
    {
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Language>>::Enumerator> enumerator = System::ExplicitCast<System::Collections::Generic::List<System::SharedPtr<Language>>::Enumerator>(Dialog::OrderedLanguages->GetEnumerator());
        // Clearing resources under 'using' statement
        System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator});
        // ------------------------------------------
        
        try
        {
            while (enumerator->MoveNext())
            {
                System::Details::LambdaCaptureHolder<System::SharedPtr<Language>> _lch_language = enumerator->get_Current();
                System::SharedPtr<Language> &language = _lch_language.GetCapture();
                auto self = System::SharedPtr<LanguageSelectUI>(this);
                Celeste::TextMenu::Add(System::MakeObject<LanguageSelectUI::LanguageOption>(language)->Pressed(static_cast<System::Action<>>(static_cast<std::function<void()>>([_lch_language, &language, self]() -> void
                {
                    self->open = false;
                    self->SetNextLanguage(language);
                })).template AddHeldVariable<System::Action<>>("language", language).template AddHeldVariable<System::Action<>>("self", self)));
            }
        }
        catch(...)
        {
            __dispose_guard_0.SetCurrentException(std::current_exception());
        }
    }
    this->OnESC = (this->OnPause = (this->OnCancel = std::bind(&LanguageSelectUI::_anonymous_method_0, this, System::MakeSharedPtr(this))));
}

void LanguageSelectUI::SetNextLanguage(System::SharedPtr<Language> next)
{
    if (Settings::Instance->Language != next->Id)
    {
        System::SharedPtr<Language> language = Dialog::Languages->idx_get(Settings::Instance->Language);
        System::SharedPtr<Language> language2 = Dialog::Languages->idx_get(u"english");
        if (language->FontFace != language2->FontFace)
        {
            Fonts::Unload(language->FontFace);
        }
        Fonts::Load(next->FontFace);
        Settings::Instance->Language = next->Id;
        Settings::Instance->ApplyLanguage();
    }
}

void LanguageSelectUI::Update()
{
    if (this->Alpha > 0.f)
    {
        Celeste::TextMenu::Update();
    }
    if (!this->open && this->Alpha <= 0.f)
    {
        Celeste::TextMenu::Close();
    }
    this->Alpha = Calc::Approach(this->Alpha, (float)(this->open ? 1 : 0), Engine::get_DeltaTime() * 8.f);
}

void LanguageSelectUI::Render()
{
    if (this->Alpha > 0.f)
    {
        Draw::Rect(-10.f, -10.f, 1940.f, 1100.f, Microsoft::Xna::Framework::Color::get_Black() * Ease::CubeOut(this->Alpha));
        Celeste::TextMenu::Render();
    }
}

LanguageSelectUI::~LanguageSelectUI()
{
}

} // namespace Celeste
