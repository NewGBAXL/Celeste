#include "InputMappingInfo.h"

#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/collections/list.h>
#include <system/array.h>

#include "Monocle/VirtualButton.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Calc.h"
#include "Monocle/Binding.h"
#include "Language.h"
#include "Input.h"
#include "Dialog.h"
#include "ActiveFont.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3067960379u, ::Celeste::InputMappingInfo, ThisTypeBaseTypesInfo);

InputMappingInfo::InputMappingInfo(bool controllerMode)
    : info(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<System::Object>>>())
    , controllerMode(false), borderEase(0), fixedPosition(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    System::ArrayPtr<System::String> array = Dialog::Clean(u"BTN_CONFIG_INFO", nullptr).Split(System::MakeArray<char16_t>({u'|'}));
    if (array->get_Length() == 3)
    {
        this->info->Add(System::ExplicitCast<System::Object>(array[0]));
        this->info->Add(Input::MenuConfirm);
        this->info->Add(System::ExplicitCast<System::Object>(array[1]));
        this->info->Add(Input::MenuJournal);
        this->info->Add(System::ExplicitCast<System::Object>(array[2]));
    }
    this->controllerMode = controllerMode;
    this->AboveAll = true;
}

float InputMappingInfo::LeftWidth()
{
    return 100.f;
}

float InputMappingInfo::Height()
{
    return ActiveFont::get_LineHeight() * 2.f;
}

void InputMappingInfo::Update()
{
    this->borderEase = Calc::Approach(this->borderEase, this->fixedPosition ? 1.f : 0.f, Engine::get_DeltaTime() * 4.f);
    Celeste::TextMenu::Item::Update();
}

void InputMappingInfo::Render(Microsoft::Xna::Framework::Vector2 position, bool highlighted)
{
    this->fixedPosition = false;
    if (position.Y < 100.f)
    {
        this->fixedPosition = true;
        position.Y = 100.f;
    }
    Microsoft::Xna::Framework::Color color = Microsoft::Xna::Framework::Color::get_Gray() * Ease::CubeOut(this->Container->Alpha);
    Microsoft::Xna::Framework::Color strokeColor = Microsoft::Xna::Framework::Color::get_Black() * Ease::CubeOut(this->Container->Alpha);
    Microsoft::Xna::Framework::Color color2 = Microsoft::Xna::Framework::Color::get_White() * Ease::CubeOut(this->Container->Alpha);
    float num = 0.f;
    for (int32_t i = 0; i < this->info->get_Count(); i++)
    {
        if (System::ObjectExt::Is<System::String>(this->info->idx_get(i)))
        {
            System::String text = System::AsCast<System::String>(this->info->idx_get(i));
            num += ActiveFont::Measure(text).X * 0.6f;
        }
        else if (System::ObjectExt::Is<VirtualButton>(this->info->idx_get(i)))
        {
            System::SharedPtr<VirtualButton> virtualButton = System::AsCast<Monocle::VirtualButton>(this->info->idx_get(i));
            if (this->controllerMode)
            {
                System::SharedPtr<MTexture> mtexture = Input::GuiButton(virtualButton, Celeste::Input::PrefixMode::Attached, u"controls/keyboard/oemquestion");
                num += (float)mtexture->get_Width() * 0.6f;
            }
            else if (virtualButton->Binding->Keyboard->get_Count() > 0)
            {
                System::SharedPtr<MTexture> mtexture2 = Input::GuiKey(virtualButton->Binding->Keyboard->idx_get(0), u"controls/keyboard/oemquestion");
                num += (float)mtexture2->get_Width() * 0.6f;
            }
            else
            {
                System::SharedPtr<MTexture> mtexture3 = Input::GuiKey(Microsoft::Xna::Framework::Input::Keys::None, u"controls/keyboard/oemquestion");
                num += (float)mtexture3->get_Width() * 0.6f;
            }
        }
    }
    Microsoft::Xna::Framework::Vector2 vector = position + Microsoft::Xna::Framework::Vector2(this->Container->get_Width() - num, 0.f) / 2.f;
    if (this->borderEase > 0.f)
    {
        Draw::HollowRect(vector.X - 22.f, vector.Y - 42.f, num + 44.f, 84.f, Microsoft::Xna::Framework::Color::get_White() * Ease::CubeOut(this->Container->Alpha) * this->borderEase);
        Draw::HollowRect(vector.X - 21.f, vector.Y - 41.f, num + 42.f, 82.f, Microsoft::Xna::Framework::Color::get_White() * Ease::CubeOut(this->Container->Alpha) * this->borderEase);
        Draw::Rect(vector.X - 20.f, vector.Y - 40.f, num + 40.f, 80.f, Microsoft::Xna::Framework::Color::get_Black() * Ease::CubeOut(this->Container->Alpha));
    }
    for (int32_t j = 0; j < this->info->get_Count(); j++)
    {
        if (System::ObjectExt::Is<System::String>(this->info->idx_get(j)))
        {
            System::String text2 = System::AsCast<System::String>(this->info->idx_get(j));
            ActiveFont::DrawOutline(text2, vector, Microsoft::Xna::Framework::Vector2(0.f, 0.5f), Microsoft::Xna::Framework::Vector2::get_One() * 0.6f, color, 2.f, strokeColor);
            vector.X += ActiveFont::Measure(text2).X * 0.6f;
        }
        else if (System::ObjectExt::Is<VirtualButton>(this->info->idx_get(j)))
        {
            System::SharedPtr<VirtualButton> virtualButton2 = System::AsCast<Monocle::VirtualButton>(this->info->idx_get(j));
            if (this->controllerMode)
            {
                System::SharedPtr<MTexture> mtexture4 = Input::GuiButton(virtualButton2, Celeste::Input::PrefixMode::Attached, u"controls/keyboard/oemquestion");
                mtexture4->DrawJustified(vector, Microsoft::Xna::Framework::Vector2(0.f, 0.5f), color2, 0.6f);
                vector.X += (float)mtexture4->get_Width() * 0.6f;
            }
            else if (virtualButton2->Binding->Keyboard->get_Count() > 0)
            {
                System::SharedPtr<MTexture> mtexture5 = Input::GuiKey(virtualButton2->Binding->Keyboard->idx_get(0), u"controls/keyboard/oemquestion");
                mtexture5->DrawJustified(vector, Microsoft::Xna::Framework::Vector2(0.f, 0.5f), color2, 0.6f);
                vector.X += (float)mtexture5->get_Width() * 0.6f;
            }
            else
            {
                System::SharedPtr<MTexture> mtexture6 = Input::GuiKey(Microsoft::Xna::Framework::Input::Keys::None, u"controls/keyboard/oemquestion");
                mtexture6->DrawJustified(vector, Microsoft::Xna::Framework::Vector2(0.f, 0.5f), color2, 0.6f);
                vector.X += (float)mtexture6->get_Width() * 0.6f;
            }
        }
    }
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void InputMappingInfo::GetSharedMembers(System::Object::shared_members_type& result) const
{
    TextMenu::Item::GetSharedMembers(result);
    
    result.Add("Celeste::InputMappingInfo::info", this->info);
}
#endif

} // namespace Celeste
