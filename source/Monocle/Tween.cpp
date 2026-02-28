#include "Monocle/Tween.h"

#include <system/setters_wrap.h>
#include <system/details/lambda_capture_holder.h>
#include <system/delegate.h>
#include <functional>

#include "Monocle/Entity.h"
#include "Monocle/Engine.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(3744545618u, ::Monocle::Tween, ThisTypeBaseTypesInfo);

System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Tween>>> Tween::cached = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Tween>>>();

Tween::TweenMode Tween::get_Mode()
{
    return pr_Mode;
}

void Tween::set_Mode(Tween::TweenMode value)
{
    pr_Mode = value;
}

float Tween::get_Duration()
{
    return pr_Duration;
}

void Tween::set_Duration(float value)
{
    pr_Duration = value;
}

float Tween::get_TimeLeft()
{
    return pr_TimeLeft;
}

void Tween::set_TimeLeft(float value)
{
    pr_TimeLeft = value;
}

float Tween::get_Percent()
{
    return pr_Percent;
}

void Tween::set_Percent(float value)
{
    pr_Percent = value;
}

float Tween::get_Eased()
{
    return pr_Eased;
}

void Tween::set_Eased(float value)
{
    pr_Eased = value;
}

bool Tween::get_Reverse()
{
    return pr_Reverse;
}

void Tween::set_Reverse(bool value)
{
    pr_Reverse = value;
}

float Tween::get_Inverted()
{
    return 1.f - this->get_Eased();
}

System::SharedPtr<Tween> Tween::Create(Tween::TweenMode mode, Monocle::Ease::Easer easer /* = nullptr*/, float duration /* = 1.f*/, bool start /* = false*/)
{
    System::SharedPtr<Tween> tween;
    
    {
        auto tween2_enumerator = (Tween::cached)->GetEnumerator();
        while (tween2_enumerator->MoveNext())
        {
            auto&& tween2 = tween2_enumerator->get_Current();
            
            if (Engine::get_FrameCounter() > tween2->cachedFrame + UINT64_C(3))
            {
                tween = tween2;
                Tween::cached->Remove(tween2);
                break;
            }
        }
    }
    if (tween == nullptr)
    {
        tween = Tween::MakeObject();
    }
    tween->OnUpdate = (tween->OnComplete = (tween->OnStart = nullptr));
    tween->Init(mode, easer, duration, start);
    return tween;
}

System::SharedPtr<Tween> Tween::Set(System::SharedPtr<Monocle::Entity> entity, Tween::TweenMode tweenMode, float duration, Monocle::Ease::Easer easer, System::Action<System::SharedPtr<Tween>> onUpdate, System::Action<System::SharedPtr<Tween>> onComplete /* = nullptr*/)
{
    System::SharedPtr<Tween> tween = Tween::Create(tweenMode, easer, duration, true);
    System::SharedPtr<Tween> tween2 = tween;
    tween2->OnUpdate = System::ExplicitCast<System::Action<System::SharedPtr<Tween>>>(System::Delegate::Combine(tween2->OnUpdate, onUpdate));
    System::SharedPtr<Tween> tween3 = tween;
    tween3->OnComplete = System::ExplicitCast<System::Action<System::SharedPtr<Tween>>>(System::Delegate::Combine(tween3->OnComplete, onComplete));
    entity->Add(tween);
    return tween;
}

System::SharedPtr<Tween> Tween::Position(System::SharedPtr<Monocle::Entity> entity, Microsoft::Xna::Framework::Vector2 targetPosition, float duration, Monocle::Ease::Easer easer, Tween::TweenMode tweenMode /* = Monocle::Tween::TweenMode::Oneshot*/)
{
    System::Details::LambdaCaptureHolder<System::SharedPtr<Monocle::Entity>> _lch_entity = entity;
    System::SharedPtr<Monocle::Entity>& _entity = _lch_entity.GetCapture();
    System::Details::LambdaCaptureHolder<Microsoft::Xna::Framework::Vector2> _lch_targetPosition = targetPosition;
    Microsoft::Xna::Framework::Vector2& _targetPosition = _lch_targetPosition.GetCapture();
    System::Details::LambdaCaptureHolder<Microsoft::Xna::Framework::Vector2> _lch_startPosition = entity->Position;
    Microsoft::Xna::Framework::Vector2 &startPosition = _lch_startPosition.GetCapture();
    System::SharedPtr<Tween> tween = Tween::Create(tweenMode, easer, duration, true);
    tween->OnUpdate = System::Action<System::SharedPtr<Tween>>(static_cast<std::function<void(System::SharedPtr<Tween> t)>>([_lch_entity, &_entity, _lch_startPosition, &startPosition, _lch_targetPosition, &_targetPosition](System::SharedPtr<Tween> t) -> void
    {
        _entity->Position = Microsoft::Xna::Framework::Vector2::Lerp(startPosition, _targetPosition, t->get_Eased());
    })).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("_entity", _entity).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("startPosition", startPosition).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("_targetPosition", _targetPosition);
    entity->Add(tween);
    return tween;
}

Tween::Tween() : Component(false, false), pr_Mode(((Monocle::Tween::TweenMode)0)), pr_Duration(0), pr_TimeLeft(0)
    , pr_Percent(0), pr_Eased(0), pr_Reverse(false), UseRawDeltaTime(false), startedReversed(false), cachedFrame(0)
{
}

MEMBER_FUNCTION_MAKE_OBJECT_DEFINITION(Tween, CODEPORTING_ARGS(), CODEPORTING_ARGS());

void Tween::Init(Tween::TweenMode mode, Monocle::Ease::Easer easer, float duration, bool start)
{
    if (duration <= 0.f)
    {
        duration = 1E-06f;
    }
    this->UseRawDeltaTime = false;
    this->set_Mode(mode);
    this->Easer = easer;
    this->set_Duration(duration);
    this->set_TimeLeft(0.f);
    this->set_Percent(0.f);
    this->Active = false;
    if (start)
    {
        this->Start();
    }
}

void Tween::Removed(System::SharedPtr<Monocle::Entity> entity)
{
    Monocle::Component::Removed(entity);
    Tween::cached->Add(System::MakeSharedPtr(this));
    this->cachedFrame = Engine::get_FrameCounter();
}

void Tween::Update()
{
    System::setter_sub_wrap(static_cast<Tween*>(this), &Tween::get_TimeLeft, &Tween::set_TimeLeft, (this->UseRawDeltaTime ? Engine::get_RawDeltaTime() : Engine::get_DeltaTime()));
    this->set_Percent(System::Math::Max(0.f, this->get_TimeLeft()) / this->get_Duration());
    if (!this->get_Reverse())
    {
        this->set_Percent(1.f - this->get_Percent());
    }
    if (this->Easer != nullptr)
    {
        this->set_Eased(this->Easer(this->get_Percent()));
    }
    else
    {
        this->set_Eased(this->get_Percent());
    }
    if (this->OnUpdate != nullptr)
    {
        this->OnUpdate(System::MakeSharedPtr(this));
    }
    if (this->get_TimeLeft() <= 0.f)
    {
        this->set_TimeLeft(0.f);
        if (this->OnComplete != nullptr)
        {
            this->OnComplete(System::MakeSharedPtr(this));
        }
        switch (this->get_Mode())
        {
            case Monocle::Tween::TweenMode::Persist:
                this->Active = false;
                return;
            
            case Monocle::Tween::TweenMode::Oneshot:
                this->Active = false;
                Monocle::Component::RemoveSelf();
                return;
            
            case Monocle::Tween::TweenMode::Looping:
                this->Start(this->get_Reverse());
                return;
            
            case Monocle::Tween::TweenMode::YoyoOneshot:
                if (this->get_Reverse() == this->startedReversed)
                {
                    this->Start(!this->get_Reverse());
                    this->startedReversed = !this->get_Reverse();
                    return;
                }
                this->Active = false;
                Monocle::Component::RemoveSelf();
                return;
            
            case Monocle::Tween::TweenMode::YoyoLooping:
                this->Start(!this->get_Reverse());
                break;
            
            default: 
                return;
            
        }
    }
}

void Tween::Start()
{
    this->Start(false);
}

void Tween::Start(bool reverse)
{
    this->set_Reverse(reverse);
    this->startedReversed = reverse;
    this->set_TimeLeft(this->get_Duration());
    this->set_Eased((System::setter_wrap(static_cast<Tween*>(this), &Tween::set_Percent, (float)(this->get_Reverse() ? 1 : 0))));
    this->Active = true;
    if (this->OnStart != nullptr)
    {
        this->OnStart(System::MakeSharedPtr(this));
    }
}

void Tween::Start(float duration, bool reverse /* = false*/)
{
    this->set_Duration(duration);
    this->Start(reverse);
}

void Tween::Stop()
{
    this->Active = false;
}

void Tween::Reset()
{
    this->set_TimeLeft(this->get_Duration());
    this->set_Eased((System::setter_wrap(static_cast<Tween*>(this), &Tween::set_Percent, (float)(this->get_Reverse() ? 1 : 0))));
}

System::SharedPtr<System::Collections::IEnumerator> Tween::Wait()
{
    while (this->Active)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

Tween::~Tween()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Tween::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Component::GetSharedMembers(result);
    
    result.Add("Monocle::Tween::Easer", this->Easer);
    result.Add("Monocle::Tween::OnUpdate", this->OnUpdate);
    result.Add("Monocle::Tween::OnComplete", this->OnComplete);
    result.Add("Monocle::Tween::OnStart", this->OnStart);
    result.Add("Monocle::Tween::pr_Mode", this->pr_Mode);
}
#endif

} // namespace Monocle
