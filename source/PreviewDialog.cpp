#include "PreviewDialog.h"

#include <system/string_extra.h>
#include <system/string_comparison.h>
#include <system/scope_guard.h>
#include <system/func.h>
#include <system/details/dispose_guard.h>
#include <system/convert.h>
#include <system/collections/keyvalue_pair.h>
#include <system/collections/ienumerator_ng.h>

#include "Textbox.h"
#include "Settings.h"
#include "Monocle/VirtualJoystick.h"
#include "Monocle/VirtualButton.h"
#include "Monocle/PixelFontSize.h"
#include "Monocle/PixelFont.h"
#include "Monocle/MInput.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Calc.h"
#include "Language.h"
#include "Input.h"
#include "Fonts.h"
#include "FancyText.h"
#include "Dialog.h"
#include "Celeste.h"
#include "ActiveFont.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3348228682u, ::Celeste::PreviewDialog::Renderer, ThisTypeBaseTypesInfo);

PreviewDialog::Renderer::Renderer(System::SharedPtr<PreviewDialog> previewer)
{
    this->previewer = previewer;
}

void PreviewDialog::Renderer::RenderContent(System::SharedPtr<Monocle::Scene> scene)
{
    HiresRenderer::BeginRender(nullptr, nullptr);
    this->previewer->RenderContent();
    HiresRenderer::EndRender();
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void PreviewDialog::Renderer::GetSharedMembers(System::Object::shared_members_type& result) const
{
    HiresRenderer::GetSharedMembers(result);
    
    result.Add("Celeste::PreviewDialog::Renderer::previewer", this->previewer);
}
#endif


RTTI_INFO_IMPL_HASH(440664999u, ::Celeste::PreviewDialog, ThisTypeBaseTypesInfo);

const float PreviewDialog::scale = 0.6f;

Microsoft::Xna::Framework::Vector2 PreviewDialog::get_Mouse()
{
    return Microsoft::Xna::Framework::Vector2::Transform(Microsoft::Xna::Framework::Vector2((float)MInput::get_Mouse()->CurrentState.get_X(), (float)MInput::get_Mouse()->CurrentState.get_Y()), Microsoft::Xna::Framework::Matrix::Invert(Engine::ScreenMatrix));
}

PreviewDialog::PreviewDialog(System::SharedPtr<Language> language /* = nullptr*/, float listScroll /* = 64.f*/, float textboxScroll /* = 0.f*/, System::String dialog /* = nullptr*/)
    : list(System::MakeObject<System::Collections::Generic::List<System::String>>())
    , listScroll(Microsoft::Xna::Framework::Vector2(64.f, 64.f))
    , elements(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<System::Object>>>())
    , textboxScroll(Microsoft::Xna::Framework::Vector2(0.f, 0.f)), delay(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->listScroll.Y = listScroll;
    this->textboxScroll.Y = textboxScroll;
    if (language != nullptr)
    {
        this->SetLanguage(language);
    }
    if (dialog != nullptr)
    {
        this->SetCurrent(dialog);
    }
    Monocle::Scene::Add(System::MakeObject<PreviewDialog::Renderer>(System::MakeSharedPtr(this)));
}

void PreviewDialog::End()
{
    Monocle::Scene::End();
    this->UnsetLanguage();
}

void PreviewDialog::Update()
{
    if (!Engine::get_Instance()->get_IsActive())
    {
        this->delay = 0.1f;
        return;
    }
    if (this->delay > 0.f)
    {
        this->delay -= Engine::get_DeltaTime();
        return;
    }
    if (this->current != nullptr)
    {
        float num = 1.f;
        
        {
            auto obj_enumerator = (this->elements)->GetEnumerator();
            while (obj_enumerator->MoveNext())
            {
                auto&& obj = obj_enumerator->get_Current();
                
                System::SharedPtr<Textbox> textbox = System::AsCast<Celeste::Textbox>(obj);
                if (textbox != nullptr)
                {
                    textbox->RenderOffset = this->textboxScroll + Microsoft::Xna::Framework::Vector2::get_UnitY() * num;
                    num += 300.f;
                    if (textbox->get_Scene() != nullptr)
                    {
                        textbox->Update();
                    }
                }
                else
                {
                    num += (float)(this->language->get_FontSize()->LineHeight + 50);
                }
            }
        }
        this->textboxScroll.Y = this->textboxScroll.Y + (float)MInput::get_Mouse()->get_WheelDelta() * Engine::get_DeltaTime() * ActiveFont::get_LineHeight();
        this->textboxScroll.Y = this->textboxScroll.Y - Input::Aim->get_Value().Y * Engine::get_DeltaTime() * ActiveFont::get_LineHeight() * 20.f;
        this->textboxScroll.Y = Calc::Clamp(this->textboxScroll.Y, 716.f - num, 64.f);
        if (MInput::get_Keyboard()->Pressed(Microsoft::Xna::Framework::Input::Keys::Escape) || Input::MenuConfirm->get_Pressed())
        {
            this->ClearTextboxes();
        }
        else if (MInput::get_Keyboard()->Pressed(Microsoft::Xna::Framework::Input::Keys::Space))
        {
            System::String item = this->current;
            this->ClearTextboxes();
            int32_t num2 = this->list->IndexOf(item) + 1;
            if (num2 < this->list->get_Count())
            {
                this->SetCurrent(this->list->idx_get(num2));
            }
        }
    }
    else
    {
        this->listScroll.Y = this->listScroll.Y + (float)MInput::get_Mouse()->get_WheelDelta() * Engine::get_DeltaTime() * ActiveFont::get_LineHeight();
        this->listScroll.Y = this->listScroll.Y - Input::Aim->get_Value().Y * Engine::get_DeltaTime() * ActiveFont::get_LineHeight() * 20.f;
        this->listScroll.Y = Calc::Clamp(this->listScroll.Y, 1016.f - (float)this->list->get_Count() * ActiveFont::get_LineHeight() * 0.6f, 64.f);
        if (this->language != nullptr)
        {
            if (MInput::get_Mouse()->get_PressedLeftButton())
            {
                for (int32_t i = 0; i < this->list->get_Count(); i++)
                {
                    if (this->MouseOverOption(i))
                    {
                        this->SetCurrent(this->list->idx_get(i));
                        break;
                    }
                }
            }
            if (MInput::get_Keyboard()->Pressed(Microsoft::Xna::Framework::Input::Keys::Escape) || Input::MenuConfirm->get_Pressed())
            {
                this->listScroll = Microsoft::Xna::Framework::Vector2(64.f, 64.f);
                this->UnsetLanguage();
            }
        }
        else if (MInput::get_Mouse()->get_PressedLeftButton())
        {
            int32_t num3 = 0;
            
            {
                auto keyValuePair_enumerator = (Dialog::Languages)->GetEnumerator();
                while (keyValuePair_enumerator->MoveNext())
                {
                    auto&& keyValuePair = keyValuePair_enumerator->get_Current();
                    
                    if (this->MouseOverOption(num3))
                    {
                        this->SetLanguage(keyValuePair.get_Value());
                        this->listScroll = Microsoft::Xna::Framework::Vector2(64.f, 64.f);
                        break;
                    }
                    num3++;
                }
            }
        }
    }
    if (MInput::get_Keyboard()->Pressed(Microsoft::Xna::Framework::Input::Keys::F2))
    {
        Celeste::Celeste::ReloadPortraits();
        Engine::set_Scene(System::MakeObject<PreviewDialog>(this->language, this->listScroll.Y, this->textboxScroll.Y, this->current));
    }
    if (MInput::get_Keyboard()->Pressed(Microsoft::Xna::Framework::Input::Keys::F1) && this->language != nullptr)
    {
        Celeste::Celeste::ReloadDialog();
        Engine::set_Scene(System::MakeObject<PreviewDialog>(Dialog::Languages->idx_get(this->language->Id), this->listScroll.Y, this->textboxScroll.Y, this->current));
    }
}

void PreviewDialog::ClearTextboxes()
{
    
    {
        auto obj_enumerator = (this->elements)->GetEnumerator();
        while (obj_enumerator->MoveNext())
        {
            auto&& obj = obj_enumerator->get_Current();
            
            if (System::ObjectExt::Is<Textbox>(obj))
            {
                Monocle::Scene::Remove(System::AsCast<Celeste::Textbox>(obj));
            }
        }
    }
    this->current.reset();
    this->textboxScroll = Microsoft::Xna::Framework::Vector2::get_Zero();
}

void PreviewDialog::SetCurrent(System::String id)
{
    this->current = id;
    this->elements->Clear();
    System::SharedPtr<Textbox> textbox;
    int32_t num = 0;
    for (; ; )
    {
        System::SharedPtr<Textbox> textbox2 = System::MakeObject<Textbox>(id, this->language, System::MakeArray<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>(0));
        if (!textbox2->SkipToPage(num))
        {
            break;
        }
        if (textbox != nullptr)
        {
            int32_t num2 = textbox->get_Start() + 1;
            while (num2 <= textbox2->get_Start() && num2 < textbox->get_Nodes()->get_Count())
            {
                System::SharedPtr<FancyText::Trigger> trigger = System::AsCast<Celeste::FancyText::Trigger>(textbox->get_Nodes()->idx_get(num2));
                if (trigger != nullptr)
                {
                    this->elements->Add(System::ExplicitCast<System::Object>(System::StringExtra::Concat(System::MakeArray<System::SharedPtr<System::Object>>({System::ExplicitCast<System::Object>(trigger->Silent ? System::String(u"Silent ") : System::String(u"")), System::ExplicitCast<System::Object>(u"Trigger ["), System::ExplicitCast<System::Object>(trigger->Index), System::ExplicitCast<System::Object>(u"] "), System::ExplicitCast<System::Object>(trigger->Label)}))));
                }
                num2++;
            }
        }
        Monocle::Scene::Add(textbox2);
        this->elements->Add(textbox2);
        textbox2->RenderOffset = this->textboxScroll + Microsoft::Xna::Framework::Vector2::get_UnitY() * (float)(1 + num * 300);
        textbox = textbox2;
        num++;
    }
}

void PreviewDialog::SetLanguage(System::SharedPtr<Language> lan)
{
    Fonts::Load(lan->FontFace);
    this->language = lan;
    this->list->Clear();
    bool flag = false;
    
    {
        auto keyValuePair_enumerator = (this->language->Dialog)->GetEnumerator();
        while (keyValuePair_enumerator->MoveNext())
        {
            auto&& keyValuePair = keyValuePair_enumerator->get_Current();
            
            if (!flag && keyValuePair.get_Key().StartsWith(u"CH0", System::StringComparison::OrdinalIgnoreCase))
            {
                flag = true;
            }
            if (flag && !keyValuePair.get_Key().StartsWith(u"poem_", System::StringComparison::OrdinalIgnoreCase) && !keyValuePair.get_Key().StartsWith(u"journal_", System::StringComparison::OrdinalIgnoreCase))
            {
                this->list->Add(keyValuePair.get_Key());
            }
        }
    }
}

void PreviewDialog::UnsetLanguage()
{
    if (this->language != nullptr && this->language->Id != Settings::Instance->Language && this->language->FontFace != Dialog::Languages->idx_get(u"english")->FontFace)
    {
        Fonts::Unload(this->language->FontFace);
    }
    this->language.reset();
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
void PreviewDialog::RenderContent()
{
    Draw::Rect(0.f, 0.f, 960.f, 1080.f, Microsoft::Xna::Framework::Color::get_DarkSlateGray() * 0.25f);
    if (this->current != nullptr)
    {
        int32_t num = 1;
        int32_t num2 = 0;
        
        {
            auto obj_enumerator = (this->elements)->GetEnumerator();
            while (obj_enumerator->MoveNext())
            {
                auto&& obj = obj_enumerator->get_Current();
                
                System::SharedPtr<Textbox> textbox = System::AsCast<Celeste::Textbox>(obj);
                if (textbox != nullptr)
                {
                    if (textbox->get_Opened() && this->language->get_Font()->Sizes->get_Count() > 0)
                    {
                        textbox->Render();
                        this->language->get_Font()->DrawOutline(this->language->FontFaceSize, System::String(u"#") + System::Convert::ToString(num), textbox->RenderOffset + Microsoft::Xna::Framework::Vector2(32.f, 64.f), Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Vector2::get_One() * 0.5f, Microsoft::Xna::Framework::Color::get_White(), 2.f, Microsoft::Xna::Framework::Color::get_Black());
                        num++;
                        num2 += 300;
                    }
                }
                else
                {
                    this->language->get_Font()->DrawOutline(this->language->FontFaceSize, System::ObjectExt::ToString(obj), this->textboxScroll + Microsoft::Xna::Framework::Vector2(128.f, (float)(num2 + 50 + this->language->get_FontSize()->LineHeight)), Microsoft::Xna::Framework::Vector2(0.f, 0.5f), Microsoft::Xna::Framework::Vector2::get_One() * 0.5f, Microsoft::Xna::Framework::Color::get_White(), 2.f, Microsoft::Xna::Framework::Color::get_Black());
                    num2 += this->language->get_FontSize()->LineHeight + 50;
                }
            }
        }
        ActiveFont::DrawOutline(this->current, Microsoft::Xna::Framework::Vector2(1888.f, 32.f), Microsoft::Xna::Framework::Vector2(1.f, 0.f), Microsoft::Xna::Framework::Vector2::get_One() * 0.5f, Microsoft::Xna::Framework::Color::get_Red(), 2.f, Microsoft::Xna::Framework::Color::get_Black());
    }
    else
    {
        if (this->language != nullptr)
        {
            int32_t num3 = 0;
            {
                System::SharedPtr<System::Collections::Generic::List<System::String>::Enumerator> enumerator2 = System::ExplicitCast<System::Collections::Generic::List<System::String>::Enumerator>(this->list->GetEnumerator());
                // Clearing resources under 'using' statement
                System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator2});
                // ------------------------------------------
                
                try
                {
                    while (enumerator2->MoveNext())
                    {
                        System::String text = enumerator2->get_Current();
                        if (this->language->get_Font()->Sizes->get_Count() > 0)
                        {
                            this->language->get_Font()->Draw(this->language->FontFaceSize, text, this->listScroll + Microsoft::Xna::Framework::Vector2(0.f, (float)num3 * ActiveFont::get_LineHeight() * 0.6f), Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Vector2::get_One() * 0.6f, this->MouseOverOption(num3) ? Microsoft::Xna::Framework::Color::get_White() : Microsoft::Xna::Framework::Color::get_Gray());
                        }
                        num3++;
                    }
                    goto IL_368;
                }
                catch(...)
                {
                    __dispose_guard_0.SetCurrentException(std::current_exception());
                }
            }
        }
        int32_t num4 = 0;
        
        {
            auto keyValuePair_enumerator = (Dialog::Languages)->GetEnumerator();
            while (keyValuePair_enumerator->MoveNext())
            {
                auto&& keyValuePair = keyValuePair_enumerator->get_Current();
                
                ActiveFont::Draw(keyValuePair.get_Value()->Id, this->listScroll + Microsoft::Xna::Framework::Vector2(0.f, (float)num4 * ActiveFont::get_LineHeight() * 0.6f), Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Vector2::get_One() * 0.6f, this->MouseOverOption(num4) ? Microsoft::Xna::Framework::Color::get_White() : Microsoft::Xna::Framework::Color::get_Gray());
                num4++;
            }
        }
    }
    IL_368:
    Draw::Rect(this->get_Mouse().X - 12.f, this->get_Mouse().Y - 4.f, 24.f, 8.f, Microsoft::Xna::Framework::Color::get_Red());
    Draw::Rect(this->get_Mouse().X - 4.f, this->get_Mouse().Y - 12.f, 8.f, 24.f, Microsoft::Xna::Framework::Color::get_Red());
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

bool PreviewDialog::MouseOverOption(int32_t i)
{
    return this->get_Mouse().X > this->listScroll.X && this->get_Mouse().Y > this->listScroll.Y + (float)i * ActiveFont::get_LineHeight() * 0.6f && MInput::get_Mouse()->get_X() < 960.f && this->get_Mouse().Y < this->listScroll.Y + (float)(i + 1) * ActiveFont::get_LineHeight() * 0.6f;
}

PreviewDialog::~PreviewDialog()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void PreviewDialog::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Scene::GetSharedMembers(result);
    
    result.Add("Celeste::PreviewDialog::language", this->language);
    result.Add("Celeste::PreviewDialog::list", this->list);
    result.Add("Celeste::PreviewDialog::listScroll", this->listScroll);
    result.Add("Celeste::PreviewDialog::elements", this->elements);
    result.Add("Celeste::PreviewDialog::textboxScroll", this->textboxScroll);
}
#endif

} // namespace Celeste
