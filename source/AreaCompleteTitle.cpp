#include "AreaCompleteTitle.h"

#include <system/scope_guard.h>
#include <system/convert.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator.h>
#include <system/action.h>
#include <functional>

#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Calc.h"
#include "Monocle/Alarm.h"
#include "ActiveFont.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2590127u, ::Celeste::AreaCompleteTitle::Letter, ThisTypeBaseTypesInfo);

AreaCompleteTitle::Letter::Letter(int32_t index, System::String value, Microsoft::Xna::Framework::Vector2 position)
    : Color(Microsoft::Xna::Framework::Color::get_White()), Shadow(Microsoft::Xna::Framework::Color::get_Black())
    , delay(0), ease(0)
{
    this->Value = value;
    this->Position = position;
    this->delay = 0.2f + (float)index * 0.02f;
    this->curve = SimpleCurve(position + Microsoft::Xna::Framework::Vector2::get_UnitY() * 60.f, position, position - Microsoft::Xna::Framework::Vector2::get_UnitY() * 100.f);
    this->scale = Microsoft::Xna::Framework::Vector2(0.75f, 1.5f);
}

void AreaCompleteTitle::Letter::Update()
{
    this->scale.X = Calc::Approach(this->scale.X, 1.f, 3.f * Engine::get_DeltaTime());
    this->scale.Y = Calc::Approach(this->scale.Y, 1.f, 3.f * Engine::get_DeltaTime());
    if (this->delay > 0.f)
    {
        this->delay -= Engine::get_DeltaTime();
        return;
    }
    if (this->ease < 1.f)
    {
        this->ease += 4.f * Engine::get_DeltaTime();
        if (this->ease >= 1.f)
        {
            this->ease = 1.f;
            this->scale = Microsoft::Xna::Framework::Vector2(1.5f, 0.75f);
        }
    }
}

void AreaCompleteTitle::Letter::Render(Microsoft::Xna::Framework::Vector2 offset, float scale, float alphaMultiplier)
{
    if (this->ease > 0.f)
    {
        Microsoft::Xna::Framework::Vector2 vector = offset + this->curve.GetPoint(this->ease);
        float num = Calc::LerpClamp(0.f, 1.f, this->ease * 3.f) * alphaMultiplier;
        Microsoft::Xna::Framework::Vector2 vector2 = this->scale * scale;
        if (num < 1.f)
        {
            ActiveFont::Draw(this->Value, vector, Microsoft::Xna::Framework::Vector2(0.5f, 1.f), vector2, this->Color * num);
            return;
        }
        ActiveFont::Draw(this->Value, vector + Microsoft::Xna::Framework::Vector2::get_UnitY() * 3.5f * scale, Microsoft::Xna::Framework::Vector2(0.5f, 1.f), vector2, this->Shadow);
        ActiveFont::DrawOutline(this->Value, vector, Microsoft::Xna::Framework::Vector2(0.5f, 1.f), vector2, this->Color, 2.f, this->Shadow);
    }
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void AreaCompleteTitle::Letter::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::AreaCompleteTitle::Letter::Position", this->Position);
    result.Add("Celeste::AreaCompleteTitle::Letter::Color", this->Color);
    result.Add("Celeste::AreaCompleteTitle::Letter::Shadow", this->Shadow);
    result.Add("Celeste::AreaCompleteTitle::Letter::scale", this->scale);
    result.Add("Celeste::AreaCompleteTitle::Letter::curve", this->curve);
}
#endif


RTTI_INFO_IMPL_HASH(521926857u, ::Celeste::AreaCompleteTitle, ThisTypeBaseTypesInfo);

void AreaCompleteTitle::_anonymous_method_1(System::SharedPtr<AreaCompleteTitle> self, System::SharedPtr<Monocle::Tween> t)
{
    this->rectangleEase = t->get_Eased();
}

void AreaCompleteTitle::_anonymous_method_0(System::SharedPtr<AreaCompleteTitle> self)
{
    System::SharedPtr<Tween> tween = Tween::Create(Monocle::Tween::TweenMode::Oneshot, Ease::SineOut, 0.5f, true);
    tween->OnUpdate = std::bind(&AreaCompleteTitle::_anonymous_method_1, this, System::MakeSharedPtr(this), std::placeholders::_1);
    Monocle::Entity::Add(tween);
}

AreaCompleteTitle::AreaCompleteTitle(Microsoft::Xna::Framework::Vector2 origin, System::String text, float scale, bool rainbow /* = false*/)
    : Alpha(1.f)
    , letters(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<AreaCompleteTitle::Letter>>>())
    , rectangleEase(0), scale(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->origin = origin;
    this->scale = scale;
    Microsoft::Xna::Framework::Vector2 vector = ActiveFont::Measure(text) * scale;
    Microsoft::Xna::Framework::Vector2 value = origin + Microsoft::Xna::Framework::Vector2::get_UnitY() * vector.Y * 0.5f + Microsoft::Xna::Framework::Vector2::get_UnitX() * vector.X * -0.5f;
    for (int32_t i = 0; i < text.get_Length(); i++)
    {
        Microsoft::Xna::Framework::Vector2 vector2 = ActiveFont::Measure(System::Convert::ToString(text[i])) * scale;
        if (text[i] != u' ')
        {
            System::SharedPtr<AreaCompleteTitle::Letter> letter = System::MakeObject<AreaCompleteTitle::Letter>(i, System::Convert::ToString(text[i]), value + Microsoft::Xna::Framework::Vector2::get_UnitX() * vector2.X * 0.5f);
            if (rainbow)
            {
                float hue = (float)i / (float)text.get_Length();
                letter->Color = Calc::HsvToColor(hue, 0.8f, 0.9f);
                letter->Shadow = Microsoft::Xna::Framework::Color::Lerp(letter->Color, Microsoft::Xna::Framework::Color::get_Black(), 0.7f);
            }
            this->letters->Add(letter);
        }
        value += Microsoft::Xna::Framework::Vector2::get_UnitX() * vector2.X;
    }
    Alarm::Set(System::MakeSharedPtr(this), 2.6f, static_cast<System::Action<>>(std::bind(&AreaCompleteTitle::_anonymous_method_0, this, System::MakeSharedPtr(this))), Monocle::Alarm::AlarmMode::Oneshot);
}

void AreaCompleteTitle::Update()
{
    Monocle::Entity::Update();
    
    {
        auto letter_enumerator = (this->letters)->GetEnumerator();
        while (letter_enumerator->MoveNext())
        {
            auto&& letter = letter_enumerator->get_Current();
            
            letter->Update();
        }
    }
}

void AreaCompleteTitle::DrawLineUI()
{
    Draw::Rect(Monocle::Entity::get_X(), Monocle::Entity::get_Y() + this->origin.Y - 40.f, 1920.f * this->rectangleEase, 80.f, Microsoft::Xna::Framework::Color::get_Black() * 0.65f);
}

void AreaCompleteTitle::Render()
{
    Monocle::Entity::Render();
    
    {
        auto letter_enumerator = (this->letters)->GetEnumerator();
        while (letter_enumerator->MoveNext())
        {
            auto&& letter = letter_enumerator->get_Current();
            
            letter->Render(this->Position, this->scale, this->Alpha);
        }
    }
}

AreaCompleteTitle::~AreaCompleteTitle()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void AreaCompleteTitle::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::AreaCompleteTitle::origin", this->origin);
    result.Add("Celeste::AreaCompleteTitle::letters", this->letters);
}
#endif

} // namespace Celeste
