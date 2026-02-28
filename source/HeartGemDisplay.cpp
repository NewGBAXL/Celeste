#include "HeartGemDisplay.h"

#include <system/scope_guard.h>
#include <system/details/lambda_capture_holder.h>
#include <system/collections/ienumerator_ng.h>
#include <system/action.h>
#include <functional>

#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "Monocle/Wiggler.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/SimpleCurve.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "Input.h"
#include "GFX.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(4157620368u, ::Celeste::HeartGemDisplay, ThisTypeBaseTypesInfo);

Microsoft::Xna::Framework::Color HeartGemDisplay::get_SpriteColor()
{
    return this->Sprites[0]->Color;
}

void HeartGemDisplay::set_SpriteColor(Microsoft::Xna::Framework::Color value)
{
    for (int32_t i = 0; i < this->Sprites->get_Length(); i++)
    {
        this->Sprites[i]->Color = value;
    }
}

void HeartGemDisplay::_anonymous_method_0(System::SharedPtr<HeartGemDisplay> self, System::SharedPtr<Monocle::Tween> t)
{
    this->set_SpriteColor(Microsoft::Xna::Framework::Color::get_Transparent());
}

HeartGemDisplay::HeartGemDisplay(int32_t heartgem, bool hasGem) : Component(true, true)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Sprites = System::MakeArray<System::SharedPtr<Monocle::Sprite>>(3);
    for (int32_t i = 0; i < this->Sprites->get_Length(); i++)
    {
        this->Sprites[i] = GFX::GuiSpriteBank->Create(System::String(u"heartgem") + i);
        this->Sprites[i]->Visible = (heartgem == i && hasGem);
        this->Sprites[i]->Play(u"spin", false, false);
    }
    this->bg = System::MakeObject<Image>(GFX::Gui->idx_get(u"collectables/heartgem/0/spin00"));
    this->bg->Color = Microsoft::Xna::Framework::Color::get_Black();
    this->bg->CenterOrigin();
    this->rotateWiggler = Wiggler::Create(0.4f, 6.f, static_cast<System::Action<float>>(nullptr), false, false);
    this->rotateWiggler->UseRawDeltaTime = true;
    System::Details::LambdaCaptureHolder<SimpleCurve> _lch_curve(Microsoft::Xna::Framework::Vector2::get_UnitY() * 80.f, Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Vector2::get_UnitY() * -160.f);
    SimpleCurve &curve = _lch_curve.GetCapture();
    this->tween = Tween::Create(Monocle::Tween::TweenMode::Oneshot, static_cast<Ease::Easer>(nullptr), 0.4f, false);
    this->tween->OnStart = std::bind(&HeartGemDisplay::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1);
    auto self = System::SharedPtr<HeartGemDisplay>(this);
    // TO DO: The lambda expression captures this by the strong reference, and is assigned to the class field or property
    this->tween->OnUpdate = System::Action<System::SharedPtr<Tween>>(static_cast<std::function<void(System::SharedPtr<Tween> t)>>([_lch_curve, &curve, self](System::SharedPtr<Tween> t) -> void
    {
        self->bounce = curve.GetPoint(t->get_Eased());
        self->set_SpriteColor(Microsoft::Xna::Framework::Color::get_White() * Calc::LerpClamp(0.f, 1.f, t->get_Percent() * 1.5f));
    })).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("curve", curve).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("self", self);
}

void HeartGemDisplay::Wiggle()
{
    this->rotateWiggler->Start();
    for (int32_t i = 0; i < this->Sprites->get_Length(); i++)
    {
        if (this->Sprites[i]->Visible)
        {
            this->Sprites[i]->Play(u"spin", true, false);
            this->Sprites[i]->SetAnimationFrame(19);
        }
    }
}

void HeartGemDisplay::Appear(AreaMode mode)
{
    this->tween->Start();
    this->routine = System::MakeObject<Coroutine>(this->AppearSequence(this->Sprites[(int32_t)mode]), true);
    this->routine->UseRawDeltaTime = true;
}

void HeartGemDisplay::SetCurrentMode(AreaMode mode, bool has)
{
    for (int32_t i = 0; i < this->Sprites->get_Length(); i++)
    {
        this->Sprites[i]->Visible = (i == (int32_t)mode && has);
    }
    if (!has)
    {
        this->routine.reset();
    }
}

void HeartGemDisplay::Update()
{
    Monocle::Component::Update();
    if (this->routine != nullptr && this->routine->Active)
    {
        this->routine->Update();
    }
    if (this->rotateWiggler->Active)
    {
        this->rotateWiggler->Update();
    }
    for (int32_t i = 0; i < this->Sprites->get_Length(); i++)
    {
        if (this->Sprites[i]->Active)
        {
            this->Sprites[i]->Update();
        }
    }
    if (this->tween != nullptr && this->tween->Active)
    {
        this->tween->Update();
    }
    this->Position = Calc::Approach(this->Position, this->TargetPosition, 200.f * Engine::get_DeltaTime());
    for (int32_t j = 0; j < this->Sprites->get_Length(); j++)
    {
        this->Sprites[j]->Scale.X = Calc::Approach(this->Sprites[j]->Scale.X, 1.f, 2.f * Engine::get_DeltaTime());
        this->Sprites[j]->Scale.Y = Calc::Approach(this->Sprites[j]->Scale.Y, 1.f, 2.f * Engine::get_DeltaTime());
    }
}

void HeartGemDisplay::Render()
{
    Monocle::Component::Render();
    this->bg->Position = Monocle::Component::get_Entity()->Position + this->Position;
    for (int32_t i = 0; i < this->Sprites->get_Length(); i++)
    {
        if (this->Sprites[i]->Visible)
        {
            this->Sprites[i]->Rotation = this->rotateWiggler->get_Value() * 30.f * 0.017453292f;
            this->Sprites[i]->Position = Monocle::Component::get_Entity()->Position + this->Position + this->bounce;
            this->Sprites[i]->Render();
        }
    }
}

System::SharedPtr<System::Collections::IEnumerator> HeartGemDisplay::AppearSequence(System::SharedPtr<Monocle::Sprite> sprite)
{
    sprite->Play(u"idle", false, false);
    sprite->Visible = true;
    sprite->Scale = Microsoft::Xna::Framework::Vector2(0.8f, 1.4f);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.tween.Wait ();
    
    Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Medium);
    sprite->Scale = Microsoft::Xna::Framework::Vector2(1.4f, 0.8f);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.4f;
    
    sprite->CenterOrigin();
    this->rotateWiggler->Start();
    Input::Rumble(Celeste::RumbleStrength::Light, Celeste::RumbleLength::Medium);
    sprite->Play(u"spin", false, false);
    this->routine.reset();
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void HeartGemDisplay::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Component::GetSharedMembers(result);
    
    result.Add("Celeste::HeartGemDisplay::Position", this->Position);
    result.Add("Celeste::HeartGemDisplay::Sprites", this->Sprites);
    result.Add("Celeste::HeartGemDisplay::TargetPosition", this->TargetPosition);
    result.Add("Celeste::HeartGemDisplay::bg", this->bg);
    result.Add("Celeste::HeartGemDisplay::rotateWiggler", this->rotateWiggler);
    result.Add("Celeste::HeartGemDisplay::routine", this->routine);
    result.Add("Celeste::HeartGemDisplay::bounce", this->bounce);
    result.Add("Celeste::HeartGemDisplay::tween", this->tween);
}
#endif

} // namespace Celeste
