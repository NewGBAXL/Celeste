#include "Monocle/TimerText.h"

#include <system/scope_guard.h>
#include <system/convert.h>

#include "Monocle/Draw.h"
#include "Monocle/Component.h"
#include "Monocle/Calc.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(2521734009u, ::Monocle::TimerText, ThisTypeBaseTypesInfo);

const float TimerText::DELTA_TIME = 0.016666668f;

System::String TimerText::get_Text()
{
    return pr_Text;
}

void TimerText::set_Text(System::String value)
{
    pr_Text = value;
}

System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> TimerText::get_Font()
{
    return this->font;
}

void TimerText::set_Font(System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> value)
{
    this->font = value;
    this->CalculateOrigin();
}

int32_t TimerText::get_Frames()
{
    return this->frames;
}

void TimerText::set_Frames(int32_t value)
{
    if (this->frames != value)
    {
        this->frames = value;
        this->UpdateText();
        this->CalculateOrigin();
    }
}

Microsoft::Xna::Framework::Vector2 TimerText::get_Justify()
{
    return this->justify;
}

void TimerText::set_Justify(Microsoft::Xna::Framework::Vector2 value)
{
    this->justify = value;
    this->CalculateOrigin();
}

float TimerText::get_Width()
{
    return this->font->MeasureString(this->get_Text()).X;
}

float TimerText::get_Height()
{
    return this->font->MeasureString(this->get_Text()).Y;
}

TimerText::TimerText(System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> font, TimerText::TimerModes mode, TimerText::CountModes countMode, int32_t frames, Microsoft::Xna::Framework::Vector2 justify, System::Action<> onComplete /* = nullptr*/)
    : GraphicsComponent(true), CountMode(((Monocle::TimerText::CountModes)0)), frames(0)
    , timerMode(((Monocle::TimerText::TimerModes)0))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->font = font;
    this->timerMode = mode;
    this->CountMode = countMode;
    this->frames = frames;
    this->justify = justify;
    this->OnComplete = onComplete;
    this->UpdateText();
    this->CalculateOrigin();
}

void TimerText::UpdateText()
{
    if (this->timerMode == Monocle::TimerText::TimerModes::SecondsMilliseconds)
    {
        this->set_Text(System::Convert::ToString(((float)(this->frames / 60) + (float)(this->frames % 60) * 0.016666668f), u"0.00"));
    }
}

void TimerText::CalculateOrigin()
{
    this->Origin = Calc::Floor((this->font->MeasureString(this->get_Text()) * this->justify));
}

void TimerText::Update()
{
    Monocle::Component::Update();
    if (this->CountMode == Monocle::TimerText::CountModes::Down)
    {
        if (this->frames > 0)
        {
            this->frames--;
            if (this->frames == 0 && this->OnComplete != nullptr)
            {
                this->OnComplete();
            }
            this->UpdateText();
            this->CalculateOrigin();
            return;
        }
    }
    else
    {
        this->frames++;
        this->UpdateText();
        this->CalculateOrigin();
    }
}

void TimerText::Render()
{
    Draw::get_SpriteBatch()->DrawString(this->font, this->get_Text(), Monocle::GraphicsComponent::get_RenderPosition(), this->Color, this->Rotation, this->Origin, this->Scale, this->Effects, 0.f);
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void TimerText::GetSharedMembers(System::Object::shared_members_type& result) const
{
    GraphicsComponent::GetSharedMembers(result);
    
    result.Add("Monocle::TimerText::OnComplete", this->OnComplete);
    result.Add("Monocle::TimerText::CountMode", this->CountMode);
    result.Add("Monocle::TimerText::font", this->font);
    result.Add("Monocle::TimerText::timerMode", this->timerMode);
    result.Add("Monocle::TimerText::justify", this->justify);
}
#endif

} // namespace Monocle
