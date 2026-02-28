#include "QuickResetHint.h"

#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/enum_helpers.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator.h>
#include <cstdint>

#include "Tags.h"
#include "Settings.h"
#include "Monocle/VirtualButton.h"
#include "Monocle/MTexture.h"
#include "Monocle/BitTag.h"
#include "Language.h"
#include "Input.h"
#include "Dialog.h"
#include "ActiveFont.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2683433426u, ::Celeste::QuickResetHint, ThisTypeBaseTypesInfo);

QuickResetHint::QuickResetHint()
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::HUD));
    Microsoft::Xna::Framework::Input::Buttons buttons = Microsoft::Xna::Framework::Input::Buttons::LeftShoulder;
    Microsoft::Xna::Framework::Input::Buttons buttons2 = Microsoft::Xna::Framework::Input::Buttons::RightShoulder;
    this->textStart = Dialog::Clean(u"UI_QUICK_RESTART_TITLE", nullptr) + u" ";
    this->textHold = Dialog::Clean(u"UI_QUICK_RESTART_HOLD", nullptr);
    this->textPress = Dialog::Clean(u"UI_QUICK_RESTART_PRESS", nullptr);
    if (Settings::Instance->Language == u"japanese")
    {
        this->controllerList = [&]{ System::SharedPtr<System::Object> init_0[] = {this->textStart, buttons, buttons2, this->textHold, u"、", Input::FirstButton(Input::Pause), this->textPress}; auto list_0 = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<System::Object>>>(); list_0->AddInitializer(7, init_0); return list_0; }();
        this->keyboardList = [&]{ System::SharedPtr<System::Object> init_1[] = {this->textStart, Input::FirstKey(Input::QuickRestart), this->textPress}; auto list_1 = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<System::Object>>>(); list_1->AddInitializer(3, init_1); return list_1; }();
        return;
    }
    this->controllerList = [&]{ System::SharedPtr<System::Object> init_2[] = {this->textStart, this->textHold, buttons, buttons2, u",  ", this->textPress, Input::FirstButton(Input::Pause)}; auto list_2 = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<System::Object>>>(); list_2->AddInitializer(7, init_2); return list_2; }();
    this->keyboardList = [&]{ System::SharedPtr<System::Object> init_3[] = {this->textStart, this->textPress, Input::FirstKey(Input::QuickRestart)}; auto list_3 = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<System::Object>>>(); list_3->AddInitializer(3, init_3); return list_3; }();
}

void QuickResetHint::Render()
{
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<System::Object>>> list = Input::GuiInputController(Celeste::Input::PrefixMode::Latest) ? this->controllerList : this->keyboardList;
    float num = 0.f;
    
    {
        auto obj_enumerator = (list)->GetEnumerator();
        while (obj_enumerator->MoveNext())
        {
            auto&& obj = obj_enumerator->get_Current();
            
            if (System::ObjectExt::Is<System::String>(obj))
            {
                num += ActiveFont::Measure(System::AsCast<System::String>(obj)).X;
            }
            else if (System::ObjectExt::Is<Microsoft::Xna::Framework::Input::Buttons>(obj))
            {
                num += (float)Input::GuiSingleButton(System::ExplicitCast<Microsoft::Xna::Framework::Input::Buttons>(obj), Celeste::Input::PrefixMode::Latest, u"controls/keyboard/oemquestion")->get_Width() + 16.f;
            }
            else if (System::ObjectExt::Is<Microsoft::Xna::Framework::Input::Keys>(obj))
            {
                num += (float)Input::GuiKey(System::ExplicitCast<Microsoft::Xna::Framework::Input::Keys>(obj), u"controls/keyboard/oemquestion")->get_Width() + 16.f;
            }
        }
    }
    num *= 0.75f;
    Microsoft::Xna::Framework::Vector2 vector((1920.f - num) / 2.f, 980.f);
    
    {
        auto obj2_enumerator = (list)->GetEnumerator();
        while (obj2_enumerator->MoveNext())
        {
            auto&& obj2 = obj2_enumerator->get_Current();
            
            if (System::ObjectExt::Is<System::String>(obj2))
            {
                ActiveFont::DrawOutline(System::AsCast<System::String>(obj2), vector, Microsoft::Xna::Framework::Vector2(0.f, 0.5f), Microsoft::Xna::Framework::Vector2::get_One() * 0.75f, Microsoft::Xna::Framework::Color::get_LightGray(), 2.f, Microsoft::Xna::Framework::Color::get_Black());
                vector.X += ActiveFont::Measure(System::AsCast<System::String>(obj2)).X * 0.75f;
            }
            else if (System::ObjectExt::Is<Microsoft::Xna::Framework::Input::Buttons>(obj2))
            {
                System::SharedPtr<MTexture> mtexture = Input::GuiSingleButton(System::ExplicitCast<Microsoft::Xna::Framework::Input::Buttons>(obj2), Celeste::Input::PrefixMode::Latest, u"controls/keyboard/oemquestion");
                mtexture->DrawJustified(vector + Microsoft::Xna::Framework::Vector2(((float)mtexture->get_Width() + 16.f) * 0.75f * 0.5f, 0.f), Microsoft::Xna::Framework::Vector2(0.5f, 0.5f), Microsoft::Xna::Framework::Color::get_White(), 0.75f);
                vector.X += ((float)mtexture->get_Width() + 16.f) * 0.75f;
            }
            else if (System::ObjectExt::Is<Microsoft::Xna::Framework::Input::Keys>(obj2))
            {
                System::SharedPtr<MTexture> mtexture2 = Input::GuiKey(System::ExplicitCast<Microsoft::Xna::Framework::Input::Keys>(obj2), u"controls/keyboard/oemquestion");
                mtexture2->DrawJustified(vector + Microsoft::Xna::Framework::Vector2(((float)mtexture2->get_Width() + 16.f) * 0.75f * 0.5f, 0.f), Microsoft::Xna::Framework::Vector2(0.5f, 0.5f), Microsoft::Xna::Framework::Color::get_White(), 0.75f);
                vector.X += ((float)mtexture2->get_Width() + 16.f) * 0.75f;
            }
        }
    }
}

QuickResetHint::~QuickResetHint()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void QuickResetHint::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::QuickResetHint::controllerList", this->controllerList);
    result.Add("Celeste::QuickResetHint::keyboardList", this->keyboardList);
}
#endif

} // namespace Celeste
