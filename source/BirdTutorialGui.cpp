#include "BirdTutorialGui.h"

#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/math.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator.h>
#include <cstdint>

#include "Tags.h"
#include "SaveData.h"
#include "Monocle/VirtualButton.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Camera.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Level.h"
#include "Input.h"
#include "Assists.h"
#include "ActiveFont.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1386616635u, ::Celeste::BirdTutorialGui, ThisTypeBaseTypesInfo);

BirdTutorialGui::BirdTutorialGui(System::SharedPtr<Monocle::Entity> entity, Microsoft::Xna::Framework::Vector2 position, System::SharedPtr<System::Object> info, const System::ArrayPtr<System::SharedPtr<System::Object>>& controls)
    : Open(false), Scale(0), controlsWidth(0), infoWidth(0), infoHeight(0), buttonPadding(8.f)
    , lineColor(Microsoft::Xna::Framework::Color(1.f, 1.f, 1.f))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->bgColor = Calc::HexToColor(u"061526");
    this->textColor = Calc::HexToColor(u"6179e2");
    
    Monocle::Entity::AddTag(BitTag::to_Int32(Tags::HUD));
    this->Entity = entity;
    this->Position = position;
    this->info = info;
    this->controls = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<System::Object>>>(controls);
    if (System::ObjectExt::Is<System::String>(info))
    {
        this->infoWidth = ActiveFont::Measure(System::ExplicitCast<System::String>(info)).X;
        this->infoHeight = ActiveFont::get_LineHeight();
    }
    else if (System::ObjectExt::Is<MTexture>(info))
    {
        this->infoWidth = (float)(System::ExplicitCast<Monocle::MTexture>(info))->get_Width();
        this->infoHeight = (float)(System::ExplicitCast<Monocle::MTexture>(info))->get_Height();
    }
    this->UpdateControlsSize();
}

void BirdTutorialGui::UpdateControlsSize()
{
    this->controlsWidth = 0.f;
    
    {
        auto obj_enumerator = (this->controls)->GetEnumerator();
        while (obj_enumerator->MoveNext())
        {
            auto&& obj = obj_enumerator->get_Current();
            
            if (System::ObjectExt::Is<BirdTutorialGui::ButtonPrompt>(obj))
            {
                this->controlsWidth += (float)Input::GuiButton(BirdTutorialGui::ButtonPromptToVirtualButton(System::ExplicitCast<Celeste::BirdTutorialGui::ButtonPrompt>(obj)), Celeste::Input::PrefixMode::Latest, u"controls/keyboard/oemquestion")->get_Width() + this->buttonPadding * 2.f;
            }
            else if (System::ObjectExt::Is<Microsoft::Xna::Framework::Vector2>(obj))
            {
                this->controlsWidth += (float)Input::GuiDirection(System::ExplicitCast<Microsoft::Xna::Framework::Vector2>(obj))->get_Width() + this->buttonPadding * 2.f;
            }
            else if (System::ObjectExt::Is<System::String>(obj))
            {
                this->controlsWidth += ActiveFont::Measure(System::ObjectExt::ToString(obj)).X;
            }
            else if (System::ObjectExt::Is<MTexture>(obj))
            {
                this->controlsWidth += (float)(System::ExplicitCast<Monocle::MTexture>(obj))->get_Width();
            }
        }
    }
}

void BirdTutorialGui::Update()
{
    this->UpdateControlsSize();
    this->Scale = Calc::Approach(this->Scale, (float)(this->Open ? 1 : 0), Engine::get_RawDeltaTime() * 8.f);
    Monocle::Entity::Update();
}

void BirdTutorialGui::Render()
{
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
    if (level->get_FrozenOrPaused() || level->RetryPlayerCorpse != nullptr || this->Scale <= 0.f)
    {
        return;
    }
    System::SharedPtr<Camera> camera = Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Camera;
    Microsoft::Xna::Framework::Vector2 vector = this->Entity->Position + this->Position - Calc::Floor(camera->get_Position());
    if (SaveData::Instance != nullptr && SaveData::Instance->Assists.MirrorMode)
    {
        vector.X = 320.f - vector.X;
    }
    vector.X *= 6.f;
    vector.Y *= 6.f;
    float lineHeight = ActiveFont::get_LineHeight();
    float num = (System::Math::Max(this->controlsWidth, this->infoWidth) + 64.f) * this->Scale;
    float num2 = this->infoHeight + lineHeight + 32.f;
    float num3 = vector.X - num / 2.f;
    float num4 = vector.Y - num2 - 32.f;
    Draw::Rect(num3 - 6.f, num4 - 6.f, num + 12.f, num2 + 12.f, this->lineColor);
    Draw::Rect(num3, num4, num, num2, this->bgColor);
    for (int32_t i = 0; i <= 36; i++)
    {
        float num5 = (float)(73 - i * 2) * this->Scale;
        Draw::Rect(vector.X - num5 / 2.f, num4 + num2 + (float)i, num5, 1.f, this->lineColor);
        if (num5 > 12.f)
        {
            Draw::Rect(vector.X - num5 / 2.f + 6.f, num4 + num2 + (float)i, num5 - 12.f, 1.f, this->bgColor);
        }
    }
    if (num > 3.f)
    {
        Microsoft::Xna::Framework::Vector2 vector2(vector.X, num4 + 16.f);
        if (System::ObjectExt::Is<System::String>(this->info))
        {
            ActiveFont::Draw(System::ExplicitCast<System::String>(this->info), vector2, Microsoft::Xna::Framework::Vector2(0.5f, 0.f), Microsoft::Xna::Framework::Vector2(this->Scale, 1.f), this->textColor);
        }
        else if (System::ObjectExt::Is<MTexture>(this->info))
        {
            (System::ExplicitCast<Monocle::MTexture>(this->info))->DrawJustified(vector2, Microsoft::Xna::Framework::Vector2(0.5f, 0.f), Microsoft::Xna::Framework::Color::get_White(), Microsoft::Xna::Framework::Vector2(this->Scale, 1.f));
        }
        vector2.Y += this->infoHeight + lineHeight * 0.5f;
        Microsoft::Xna::Framework::Vector2 vector3(-this->controlsWidth / 2.f, 0.f);
        
        {
            auto obj_enumerator = (this->controls)->GetEnumerator();
            while (obj_enumerator->MoveNext())
            {
                auto&& obj = obj_enumerator->get_Current();
                
                if (System::ObjectExt::Is<BirdTutorialGui::ButtonPrompt>(obj))
                {
                    System::SharedPtr<MTexture> mtexture = Input::GuiButton(BirdTutorialGui::ButtonPromptToVirtualButton(System::ExplicitCast<Celeste::BirdTutorialGui::ButtonPrompt>(obj)), Celeste::Input::PrefixMode::Latest, u"controls/keyboard/oemquestion");
                    vector3.X += this->buttonPadding;
                    mtexture->Draw(vector2, Microsoft::Xna::Framework::Vector2(-vector3.X, (float)(mtexture->get_Height() / 2)), Microsoft::Xna::Framework::Color::get_White(), Microsoft::Xna::Framework::Vector2(this->Scale, 1.f));
                    vector3.X += (float)mtexture->get_Width() + this->buttonPadding;
                }
                else if (System::ObjectExt::Is<Microsoft::Xna::Framework::Vector2>(obj))
                {
                    Microsoft::Xna::Framework::Vector2 vector4 = System::ExplicitCast<Microsoft::Xna::Framework::Vector2>(obj);
                    if (SaveData::Instance != nullptr && SaveData::Instance->Assists.MirrorMode)
                    {
                        vector4.X = -vector4.X;
                    }
                    System::SharedPtr<MTexture> mtexture2 = Input::GuiDirection(vector4);
                    vector3.X += this->buttonPadding;
                    mtexture2->Draw(vector2, Microsoft::Xna::Framework::Vector2(-vector3.X, (float)(mtexture2->get_Height() / 2)), Microsoft::Xna::Framework::Color::get_White(), Microsoft::Xna::Framework::Vector2(this->Scale, 1.f));
                    vector3.X += (float)mtexture2->get_Width() + this->buttonPadding;
                }
                else if (System::ObjectExt::Is<System::String>(obj))
                {
                    System::String text = System::ObjectExt::ToString(obj);
                    float x = ActiveFont::Measure(text).X;
                    ActiveFont::Draw(text, vector2 + Microsoft::Xna::Framework::Vector2(1.f, 2.f), Microsoft::Xna::Framework::Vector2(-vector3.X / x, 0.5f), Microsoft::Xna::Framework::Vector2(this->Scale, 1.f), this->textColor);
                    ActiveFont::Draw(text, vector2 + Microsoft::Xna::Framework::Vector2(1.f, -2.f), Microsoft::Xna::Framework::Vector2(-vector3.X / x, 0.5f), Microsoft::Xna::Framework::Vector2(this->Scale, 1.f), Microsoft::Xna::Framework::Color::get_White());
                    vector3.X += x + 1.f;
                }
                else if (System::ObjectExt::Is<MTexture>(obj))
                {
                    System::SharedPtr<MTexture> mtexture3 = System::ExplicitCast<Monocle::MTexture>(obj);
                    mtexture3->Draw(vector2, Microsoft::Xna::Framework::Vector2(-vector3.X, (float)(mtexture3->get_Height() / 2)), Microsoft::Xna::Framework::Color::get_White(), Microsoft::Xna::Framework::Vector2(this->Scale, 1.f));
                    vector3.X += (float)mtexture3->get_Width();
                }
            }
        }
    }
}

System::SharedPtr<Monocle::VirtualButton> BirdTutorialGui::ButtonPromptToVirtualButton(BirdTutorialGui::ButtonPrompt prompt)
{
    switch (prompt)
    {
        case Celeste::BirdTutorialGui::ButtonPrompt::Dash:
            return Input::Dash;
        
        case Celeste::BirdTutorialGui::ButtonPrompt::Jump:
            return Input::Jump;
        
        case Celeste::BirdTutorialGui::ButtonPrompt::Grab:
            return Input::Grab;
        
        case Celeste::BirdTutorialGui::ButtonPrompt::Talk:
            return Input::Talk;
        
        default: 
            return Input::Jump;
        
    }
}

BirdTutorialGui::~BirdTutorialGui()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void BirdTutorialGui::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::BirdTutorialGui::Entity", this->Entity);
    result.Add("Celeste::BirdTutorialGui::info", this->info);
    result.Add("Celeste::BirdTutorialGui::controls", this->controls);
    result.Add("Celeste::BirdTutorialGui::bgColor", this->bgColor);
    result.Add("Celeste::BirdTutorialGui::lineColor", this->lineColor);
    result.Add("Celeste::BirdTutorialGui::textColor", this->textColor);
}
#endif

} // namespace Celeste
