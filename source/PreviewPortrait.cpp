#include "PreviewPortrait.h"

#include <xml/xml_node_list.h>
#include <xml/xml_node.h>
#include <xml/xml_element.h>
#include <system/scope_guard.h>
#include <system/details/dispose_guard.h>
#include <system/collections/keyvalue_pair.h>
#include <system/collections/ienumerator_ng.h>

#include "Monocle/SpriteDataSource.h"
#include "Monocle/SpriteData.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/MInput.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Calc.h"
#include "GFX.h"
#include "Celeste.h"
#include "ActiveFont.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3487770842u, ::Celeste::PreviewPortrait, ThisTypeBaseTypesInfo);

Microsoft::Xna::Framework::Vector2 PreviewPortrait::get_Mouse()
{
    return Microsoft::Xna::Framework::Vector2::Transform(Microsoft::Xna::Framework::Vector2((float)MInput::get_Mouse()->CurrentState.get_X(), (float)MInput::get_Mouse()->CurrentState.get_Y()), Microsoft::Xna::Framework::Matrix::Invert(Engine::ScreenMatrix));
}

PreviewPortrait::PreviewPortrait(float scroll /* = 64.f*/)
    : options(System::MakeObject<System::Collections::Generic::List<System::String>>())
    , animations(System::MakeObject<System::Collections::Generic::List<System::String>>())
    , topleft(Microsoft::Xna::Framework::Vector2(64.f, 64.f))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    
    {
        auto keyValuePair_enumerator = (GFX::PortraitsSpriteBank->SpriteData)->GetEnumerator();
        while (keyValuePair_enumerator->MoveNext())
        {
            auto&& keyValuePair = keyValuePair_enumerator->get_Current();
            
            if (keyValuePair.get_Key().StartsWith(u"portrait"))
            {
                this->options->Add(keyValuePair.get_Key());
            }
        }
    }
    this->topleft.Y = scroll;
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
void PreviewPortrait::Update()
{
    if (this->animation != nullptr)
    {
        this->animation->Update();
        if (MInput::get_Mouse()->get_PressedLeftButton())
        {
            int32_t i = 0;
            while (i < this->animations->get_Count())
            {
                if (this->MouseOverOption(i))
                {
                    if (i == 0)
                    {
                        this->animation.reset();
                        break;
                    }
                    this->animation->Play(this->animations->idx_get(i), false, false);
                    break;
                }
                else
                {
                    i++;
                }
            }
        }
    }
    else if (MInput::get_Mouse()->get_PressedLeftButton())
    {
        for (int32_t j = 0; j < this->options->get_Count(); j++)
        {
            if (this->MouseOverOption(j))
            {
                this->currentPortrait = this->options->idx_get(j).Split(System::MakeArray<char16_t>({u'_'}))->idx_get(1);
                this->animation = GFX::PortraitsSpriteBank->Create(this->options->idx_get(j));
                this->animations->Clear();
                this->animations->Add(u"<-BACK");
                System::SharedPtr<System::Xml::XmlElement> xml = GFX::PortraitsSpriteBank->SpriteData->idx_get(this->options->idx_get(j))->Sources->idx_get(0)->XML;
                
                {
                    auto obj_enumerator = (xml->GetElementsByTagName(u"Anim"))->GetEnumerator();
                    while (obj_enumerator->MoveNext())
                    {
                        auto&& obj = obj_enumerator->get_Current();
                        
                        System::SharedPtr<System::Xml::XmlElement> xml2 = System::ExplicitCast<System::Xml::XmlElement>(obj);
                        this->animations->Add(Calc::Attr(xml2, u"id"));
                    }
                }
                {
                    System::SharedPtr<System::Collections::IEnumerator> enumerator = xml->GetElementsByTagName(u"Loop")->GetEnumerator();
                    // Clearing resources under 'using' statement
                    System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator});
                    // ------------------------------------------
                    
                    try
                    {
                        while (enumerator->MoveNext())
                        {
                            System::SharedPtr<System::Object> obj2 = enumerator->get_Current();
                            System::SharedPtr<System::Xml::XmlElement> xml3 = System::ExplicitCast<System::Xml::XmlElement>(obj2);
                            this->animations->Add(Calc::Attr(xml3, u"id"));
                        }
                        break;
                    }
                    catch(...)
                    {
                        __dispose_guard_0.SetCurrentException(std::current_exception());
                    }
                }
            }
        }
    }
    this->topleft.Y = this->topleft.Y + (float)MInput::get_Mouse()->get_WheelDelta() * Engine::get_DeltaTime() * ActiveFont::get_LineHeight();
    if (MInput::get_Keyboard()->Pressed(Microsoft::Xna::Framework::Input::Keys::F1))
    {
        Celeste::Celeste::ReloadPortraits();
        Engine::set_Scene(System::MakeObject<PreviewPortrait>(this->topleft.Y));
    }
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

void PreviewPortrait::Render()
{
    Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend, Microsoft::Xna::Framework::Graphics::SamplerState::LinearClamp, nullptr, Microsoft::Xna::Framework::Graphics::RasterizerState::CullNone, nullptr, Engine::ScreenMatrix);
    Draw::Rect(0.f, 0.f, 960.f, 1080.f, Microsoft::Xna::Framework::Color::get_DarkSlateGray() * 0.25f);
    if (this->animation != nullptr)
    {
        this->animation->Scale = Microsoft::Xna::Framework::Vector2::get_One();
        this->animation->Position = Microsoft::Xna::Framework::Vector2(1440.f, 540.f);
        this->animation->Render();
        int32_t num = 0;
        
        {
            auto text_enumerator = (this->animations)->GetEnumerator();
            while (text_enumerator->MoveNext())
            {
                auto&& text = text_enumerator->get_Current();
                
                Microsoft::Xna::Framework::Color color = Microsoft::Xna::Framework::Color::get_Gray();
                if (this->MouseOverOption(num))
                {
                    color = Microsoft::Xna::Framework::Color::get_White();
                }
                else if (this->animation->get_CurrentAnimationID() == text)
                {
                    color = Microsoft::Xna::Framework::Color::get_Yellow();
                }
                ActiveFont::Draw(text, this->topleft + Microsoft::Xna::Framework::Vector2(0.f, (float)num * ActiveFont::get_LineHeight()), color);
                num++;
            }
        }
        if (!System::String::IsNullOrEmpty(this->animation->get_CurrentAnimationID()))
        {
            System::ArrayPtr<System::String> array = this->animation->get_CurrentAnimationID().Split(System::MakeArray<char16_t>({u'_'}));
            if (array->get_Length() > 1)
            {
                ActiveFont::Draw(this->currentPortrait + u" " + array[1], Microsoft::Xna::Framework::Vector2(1440.f, 1016.f), Microsoft::Xna::Framework::Vector2(0.5f, 1.f), Microsoft::Xna::Framework::Vector2::get_One(), Microsoft::Xna::Framework::Color::get_White());
            }
        }
    }
    else
    {
        int32_t num2 = 0;
        
        {
            auto text2_enumerator = (this->options)->GetEnumerator();
            while (text2_enumerator->MoveNext())
            {
                auto&& text2 = text2_enumerator->get_Current();
                
                ActiveFont::Draw(text2, this->topleft + Microsoft::Xna::Framework::Vector2(0.f, (float)num2 * ActiveFont::get_LineHeight()), this->MouseOverOption(num2) ? Microsoft::Xna::Framework::Color::get_White() : Microsoft::Xna::Framework::Color::get_Gray());
                num2++;
            }
        }
    }
    Draw::Rect(this->get_Mouse().X - 12.f, this->get_Mouse().Y - 4.f, 24.f, 8.f, Microsoft::Xna::Framework::Color::get_Red());
    Draw::Rect(this->get_Mouse().X - 4.f, this->get_Mouse().Y - 12.f, 8.f, 24.f, Microsoft::Xna::Framework::Color::get_Red());
    Draw::get_SpriteBatch()->End();
}

bool PreviewPortrait::MouseOverOption(int32_t i)
{
    return this->get_Mouse().X > this->topleft.X && this->get_Mouse().Y > this->topleft.Y + (float)i * ActiveFont::get_LineHeight() && MInput::get_Mouse()->get_X() < 960.f && this->get_Mouse().Y < this->topleft.Y + (float)(i + 1) * ActiveFont::get_LineHeight();
}

PreviewPortrait::~PreviewPortrait()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void PreviewPortrait::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Scene::GetSharedMembers(result);
    
    result.Add("Celeste::PreviewPortrait::animation", this->animation);
    result.Add("Celeste::PreviewPortrait::options", this->options);
    result.Add("Celeste::PreviewPortrait::animations", this->animations);
    result.Add("Celeste::PreviewPortrait::topleft", this->topleft);
}
#endif

} // namespace Celeste
