#include "VertexLight.h"

#include <system/scope_guard.h>
#include <system/object.h>
#include <system/details/lambda_capture_holder.h>
#include <functional>

#include "Monocle/Tween.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Calc.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(81689769u, ::Celeste::VertexLight, ThisTypeBaseTypesInfo);

Microsoft::Xna::Framework::Vector2 VertexLight::get_Center()
{
    return Monocle::Component::get_Entity()->Position + this->position;
}

float VertexLight::get_X()
{
    return this->position.X;
}

void VertexLight::set_X(float value)
{
    this->set_Position(Microsoft::Xna::Framework::Vector2(value, this->position.Y));
}

float VertexLight::get_Y()
{
    return this->position.Y;
}

void VertexLight::set_Y(float value)
{
    this->set_Position(Microsoft::Xna::Framework::Vector2(this->position.X, value));
}

Microsoft::Xna::Framework::Vector2 VertexLight::get_Position()
{
    return this->position;
}

void VertexLight::set_Position(Microsoft::Xna::Framework::Vector2 value)
{
    if (this->position != value)
    {
        this->Dirty = true;
        this->position = value;
    }
}

float VertexLight::get_StartRadius()
{
    return this->startRadius;
}

void VertexLight::set_StartRadius(float value)
{
    if (this->startRadius != value)
    {
        this->Dirty = true;
        this->startRadius = value;
    }
}

float VertexLight::get_EndRadius()
{
    return this->endRadius;
}

void VertexLight::set_EndRadius(float value)
{
    if (this->endRadius != value)
    {
        this->Dirty = true;
        this->endRadius = value;
    }
}

VertexLight::VertexLight() : Component(true, true), Index(-1), Dirty(true), InSolid(false)
    , InSolidAlphaMultiplier(1.f), Started(false), Spotlight(false), SpotlightDirection(0), SpotlightPush(0)
    , Color(Microsoft::Xna::Framework::Color::get_White()), Alpha(1.f), startRadius(16.f), endRadius(32.f)
{
}

VertexLight::VertexLight(Microsoft::Xna::Framework::Color color, float alpha, int32_t startFade, int32_t endFade)
    : VertexLight(Microsoft::Xna::Framework::Vector2::get_Zero(), color, alpha, startFade, endFade)
{
}

VertexLight::VertexLight(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, float alpha, int32_t startFade, int32_t endFade)
    : Component(true, true), Index(-1), Dirty(true), InSolid(false), InSolidAlphaMultiplier(1.f), Started(false)
    , Spotlight(false), SpotlightDirection(0), SpotlightPush(0), Color(Microsoft::Xna::Framework::Color::get_White())
    , Alpha(1.f), startRadius(16.f), endRadius(32.f)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->set_Position(position);
    this->Color = color;
    this->Alpha = alpha;
    this->set_StartRadius((float)startFade);
    this->set_EndRadius((float)endFade);
}

void VertexLight::Added(System::SharedPtr<Monocle::Entity> entity)
{
    Monocle::Component::Added(entity);
    this->LastNonSolidPosition = this->get_Center();
    this->LastEntityPosition = Monocle::Component::get_Entity()->Position;
    this->LastPosition = this->get_Position();
}

void VertexLight::Update()
{
    this->InSolidAlphaMultiplier = Calc::Approach(this->InSolidAlphaMultiplier, (float)(this->InSolid ? 0 : 1), Engine::get_DeltaTime() * 4.f);
    Monocle::Component::Update();
}

void VertexLight::HandleGraphicsReset()
{
    this->Dirty = true;
    Monocle::Component::HandleGraphicsReset();
}

System::SharedPtr<Monocle::Tween> VertexLight::CreatePulseTween()
{
    System::Details::LambdaCaptureHolder<float> _lch_startA = this->get_StartRadius();
    float &startA = _lch_startA.GetCapture();
    System::Details::LambdaCaptureHolder<float> _lch_startB = startA + 6.f;
    float &startB = _lch_startB.GetCapture();
    System::Details::LambdaCaptureHolder<float> _lch_endA = this->get_EndRadius();
    float &endA = _lch_endA.GetCapture();
    System::Details::LambdaCaptureHolder<float> _lch_endB = endA + 12.f;
    float &endB = _lch_endB.GetCapture();
    System::SharedPtr<Tween> tween = Tween::Create(Monocle::Tween::TweenMode::Persist, static_cast<Ease::Easer>(nullptr), 0.5f, false);
    auto self = System::SharedPtr<VertexLight>(this);
    // TO DO: The lambda expression captures this by the strong reference, and is assigned to the class field or property
    tween->OnUpdate = System::Action<System::SharedPtr<Tween>>(static_cast<std::function<void(System::SharedPtr<Tween> t)>>([_lch_startB, &startB, _lch_startA, &startA, _lch_endB, &endB, _lch_endA, &endA, self](System::SharedPtr<Tween> t) -> void
    {
        self->set_StartRadius((float)((int32_t)Microsoft::Xna::Framework::MathHelper::Lerp(startB, startA, t->get_Eased())));
        self->set_EndRadius((float)((int32_t)Microsoft::Xna::Framework::MathHelper::Lerp(endB, endA, t->get_Eased())));
    })).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("startB", startB).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("startA", startA).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("endB", endB).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("endA", endA).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("self", self);
    return tween;
}

System::SharedPtr<Monocle::Tween> VertexLight::CreateFadeInTween(float time)
{
    System::Details::LambdaCaptureHolder<float> _lch_from = 0.f;
    float &from = _lch_from.GetCapture();
    System::Details::LambdaCaptureHolder<float> _lch_to = this->Alpha;
    float &to = _lch_to.GetCapture();
    this->Alpha = 0.f;
    System::SharedPtr<Tween> tween = Tween::Create(Monocle::Tween::TweenMode::Persist, Ease::CubeOut, time, false);
    auto self = System::SharedPtr<VertexLight>(this);
    // TO DO: The lambda expression captures this by the strong reference, and is assigned to the class field or property
    tween->OnUpdate = System::Action<System::SharedPtr<Tween>>(static_cast<std::function<void(System::SharedPtr<Tween> t)>>([_lch_from, &from, _lch_to, &to, self](System::SharedPtr<Tween> t) -> void
    {
        self->Alpha = Microsoft::Xna::Framework::MathHelper::Lerp(from, to, t->get_Eased());
    })).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("from", from).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("to", to).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("self", self);
    return tween;
}

System::SharedPtr<Monocle::Tween> VertexLight::CreateBurstTween(float time)
{
    time += 0.8f;
    System::Details::LambdaCaptureHolder<float> _lch_delay = (time - 0.8f) / time;
    float &delay = _lch_delay.GetCapture();
    System::Details::LambdaCaptureHolder<float> _lch_startA = this->get_StartRadius();
    float &startA = _lch_startA.GetCapture();
    System::Details::LambdaCaptureHolder<float> _lch_startB = startA + 6.f;
    float &startB = _lch_startB.GetCapture();
    System::Details::LambdaCaptureHolder<float> _lch_endA = this->get_EndRadius();
    float &endA = _lch_endA.GetCapture();
    System::Details::LambdaCaptureHolder<float> _lch_endB = endA + 12.f;
    float &endB = _lch_endB.GetCapture();
    System::SharedPtr<Tween> tween = Tween::Create(Monocle::Tween::TweenMode::Persist, static_cast<Ease::Easer>(nullptr), time, false);
    auto self = System::SharedPtr<VertexLight>(this);
    // TO DO: The lambda expression captures this by the strong reference, and is assigned to the class field or property
    tween->OnUpdate = System::Action<System::SharedPtr<Tween>>(static_cast<std::function<void(System::SharedPtr<Tween> t)>>([_lch_delay, &delay, _lch_startB, &startB, _lch_startA, &startA, _lch_endB, &endB, _lch_endA, &endA, self](System::SharedPtr<Tween> t) -> void
    {
        float num;
        if (t->get_Percent() >= delay)
        {
            num = (t->get_Percent() - delay) / (1.f - delay);
            num = Microsoft::Xna::Framework::MathHelper::Clamp(num, 0.f, 1.f);
            num = Ease::CubeIn(num);
        }
        else
        {
            num = 0.f;
        }
        self->set_StartRadius((float)((int32_t)Microsoft::Xna::Framework::MathHelper::Lerp(startB, startA, num)));
        self->set_EndRadius((float)((int32_t)Microsoft::Xna::Framework::MathHelper::Lerp(endB, endA, num)));
    })).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("delay", delay).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("startB", startB).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("startA", startA).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("endB", endB).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("endA", endA).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("self", self);
    return tween;
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void VertexLight::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Component::GetSharedMembers(result);
    
    result.Add("Celeste::VertexLight::LastNonSolidPosition", this->LastNonSolidPosition);
    result.Add("Celeste::VertexLight::LastEntityPosition", this->LastEntityPosition);
    result.Add("Celeste::VertexLight::LastPosition", this->LastPosition);
    result.Add("Celeste::VertexLight::Color", this->Color);
    result.Add("Celeste::VertexLight::position", this->position);
}
#endif

} // namespace Celeste
