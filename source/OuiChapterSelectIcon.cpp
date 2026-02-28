#include "OuiChapterSelectIcon.h"

#include <system/scope_guard.h>
#include <system/details/lambda_capture_holder.h>
#include <system/collections/ienumerator_ng.h>
#include <functional>

#include "Tags.h"
#include "SpotlightWipe.h"
#include "SaveData.h"
#include "Overworld.h"
#include "OuiChapterPanel.h"
#include "Monocle/Wiggler.h"
#include "Monocle/SimpleCurve.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Monocle/Atlas.h"
#include "Language.h"
#include "HiresRenderer.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "Dialog.h"
#include "Celeste.h"
#include "Audio.h"
#include "Assists.h"
#include "AreaStats.h"
#include "AreaModeStats.h"
#include "AreaKey.h"
#include "ActiveFont.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2601975752u, ::Celeste::OuiChapterSelectIcon, ThisTypeBaseTypesInfo);

const float OuiChapterSelectIcon::IdleSize = 100.f;
const float OuiChapterSelectIcon::HoverSize = 144.f;
const float OuiChapterSelectIcon::HoverSpacing = 80.f;
const float OuiChapterSelectIcon::IdleY = 130.f;
const float OuiChapterSelectIcon::HoverY = 140.f;
const float OuiChapterSelectIcon::Spacing = 32.f;

Microsoft::Xna::Framework::Vector2 OuiChapterSelectIcon::get_IdlePosition()
{
    float num = 960.f + (float)(this->Area - SaveData::Instance->LastArea.ID) * 132.f;
    if (this->Area < SaveData::Instance->LastArea.ID)
    {
        num -= 80.f;
    }
    else if (this->Area > SaveData::Instance->LastArea.ID)
    {
        num += 80.f;
    }
    float y = 130.f;
    if (this->Area == SaveData::Instance->LastArea.ID)
    {
        y = 140.f;
    }
    return Microsoft::Xna::Framework::Vector2(num, y);
}

Microsoft::Xna::Framework::Vector2 OuiChapterSelectIcon::get_HiddenPosition()
{
    return Microsoft::Xna::Framework::Vector2(this->get_IdlePosition().X, -100.f);
}

void OuiChapterSelectIcon::_anonymous_method_0(System::SharedPtr<OuiChapterSelectIcon> self, float f)
{
    this->Rotation = (this->wiggleLeft ? (-f) : f) * 0.4f;
    this->Scale = Microsoft::Xna::Framework::Vector2::get_One() * (1.f + f * 0.5f);
}

OuiChapterSelectIcon::OuiChapterSelectIcon(int32_t area, System::SharedPtr<Monocle::MTexture> front, System::SharedPtr<Monocle::MTexture> back)
    : Area(0), New(false), Scale(Microsoft::Xna::Framework::Vector2::get_One()), Rotation(0), sizeEase(1.f)
    , AssistModeUnlockable(false), HideIcon(false), hidden(true), selected(false), wiggleLeft(false), rotateDir(-1)
    , spotlightAlpha(0), spotlightRadius(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Tag((BitTag::to_Int32(Tags::HUD) | BitTag::to_Int32(Tags::PauseUpdate)));
    this->Position = Microsoft::Xna::Framework::Vector2(0.f, -100.f);
    this->Area = area;
    this->front = front;
    this->back = back;
    Monocle::Entity::Add(this->wiggler = Wiggler::Create(0.35f, 2.f, static_cast<System::Action<float>>(std::bind(&OuiChapterSelectIcon::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1)), false, false));
    Monocle::Entity::Add(this->newWiggle = Wiggler::Create(0.8f, 2.f, static_cast<System::Action<float>>(nullptr), false, false));
    this->newWiggle->StartZero = true;
}

void OuiChapterSelectIcon::Hovered(int32_t dir)
{
    this->wiggleLeft = (dir < 0);
    this->wiggler->Start();
}

void OuiChapterSelectIcon::Select()
{
    Audio::Play(u"event:/ui/world_map/icon/flip_right");
    this->selected = true;
    this->hidden = false;
    System::Details::LambdaCaptureHolder<Microsoft::Xna::Framework::Vector2> _lch_from = this->Position;
    Microsoft::Xna::Framework::Vector2 &from = _lch_from.GetCapture();
    auto self = System::SharedPtr<OuiChapterSelectIcon>(this);
    this->StartTween(0.6f, static_cast<System::Action<System::SharedPtr<Tween>>>(static_cast<std::function<void(System::SharedPtr<Tween> t)>>([_lch_from, &from, self](System::SharedPtr<Tween> t) -> void
    {
        self->SetSelectedPercent(from, t->get_Percent());
    })).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("from", from).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("self", self));
}

void OuiChapterSelectIcon::SnapToSelected()
{
    this->selected = true;
    this->hidden = false;
    this->StopTween();
}

void OuiChapterSelectIcon::Unselect()
{
    Audio::Play(u"event:/ui/world_map/icon/flip_left");
    this->hidden = false;
    this->selected = false;
    System::Details::LambdaCaptureHolder<Microsoft::Xna::Framework::Vector2> _lch_to = this->get_IdlePosition();
    Microsoft::Xna::Framework::Vector2 &to = _lch_to.GetCapture();
    auto self = System::SharedPtr<OuiChapterSelectIcon>(this);
    this->StartTween(0.6f, static_cast<System::Action<System::SharedPtr<Tween>>>(static_cast<std::function<void(System::SharedPtr<Tween> t)>>([_lch_to, &to, self](System::SharedPtr<Tween> t) -> void
    {
        self->SetSelectedPercent(to, 1.f - t->get_Percent());
    })).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("to", to).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("self", self));
}

void OuiChapterSelectIcon::Hide()
{
    this->Scale = Microsoft::Xna::Framework::Vector2::get_One();
    this->hidden = true;
    this->selected = false;
    System::Details::LambdaCaptureHolder<Microsoft::Xna::Framework::Vector2> _lch_from = this->Position;
    Microsoft::Xna::Framework::Vector2 &from = _lch_from.GetCapture();
    auto self = System::SharedPtr<OuiChapterSelectIcon>(this);
    this->StartTween(0.25f, static_cast<System::Action<System::SharedPtr<Tween>>>(static_cast<std::function<void(System::SharedPtr<Tween> t)>>([_lch_from, &from, self](System::SharedPtr<Tween> t) -> void
    {
        self->Position = Microsoft::Xna::Framework::Vector2::Lerp(from, self->get_HiddenPosition(), self->tween->get_Eased());
    })).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("from", from).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("self", self));
}

void OuiChapterSelectIcon::Show()
{
    if (SaveData::Instance != nullptr)
    {
        this->New = (SaveData::Instance->Areas->idx_get(this->Area)->Modes[0]->TimePlayed <= INT64_C(0));
    }
    this->Scale = Microsoft::Xna::Framework::Vector2::get_One();
    this->hidden = false;
    this->selected = false;
    System::Details::LambdaCaptureHolder<Microsoft::Xna::Framework::Vector2> _lch_from = this->Position;
    Microsoft::Xna::Framework::Vector2 &from = _lch_from.GetCapture();
    auto self = System::SharedPtr<OuiChapterSelectIcon>(this);
    this->StartTween(0.25f, static_cast<System::Action<System::SharedPtr<Tween>>>(static_cast<std::function<void(System::SharedPtr<Tween> t)>>([_lch_from, &from, self](System::SharedPtr<Tween> t) -> void
    {
        self->Position = Microsoft::Xna::Framework::Vector2::Lerp(from, self->get_IdlePosition(), self->tween->get_Eased());
    })).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("from", from).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("self", self));
}

void OuiChapterSelectIcon::AssistModeUnlock(System::Action<> onComplete)
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->AssistModeUnlockRoutine(onComplete), true));
}

System::SharedPtr<System::Collections::IEnumerator> OuiChapterSelectIcon::AssistModeUnlockRoutine(System::Action<> onComplete)
{
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() * 4.f)
    {
        this->spotlightRadius = Ease::CubeOut(p) * 128.f;
        this->spotlightAlpha = Ease::CubeOut(p) * 0.8f;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->shake.X = 6.f;
    int32_t num;
    for (int32_t i = 0; i < 10; i = num + 1)
    {
        this->shake.X = -this->shake.X;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.01f;
        
        num = i;
    }
    this->shake = Microsoft::Xna::Framework::Vector2::get_Zero();
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() * 4.f)
    {
        float num2 = Ease::CubeIn(p);
        this->shake = Microsoft::Xna::Framework::Vector2(0.f, -160.f * num2);
        this->Scale = Microsoft::Xna::Framework::Vector2(1.f - p, 1.f + p * 0.25f);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->shake = Microsoft::Xna::Framework::Vector2::get_Zero();
    this->Scale = Microsoft::Xna::Framework::Vector2::get_One();
    this->AssistModeUnlockable = false;
    SaveData::Instance->UnlockedAreas++;
    this->wiggler->Start();
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    for (float p = 1.f; p > 0.f; p -= Engine::get_DeltaTime() * 4.f)
    {
        this->spotlightRadius = 128.f + (1.f - Ease::CubeOut(p)) * 128.f;
        this->spotlightAlpha = Ease::CubeOut(p) * 0.8f;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->spotlightAlpha = 0.f;
    if (onComplete != nullptr)
    {
        onComplete();
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void OuiChapterSelectIcon::HighlightUnlock(System::Action<> onComplete)
{
    this->HideIcon = true;
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->HighlightUnlockRoutine(onComplete), true));
}

System::SharedPtr<System::Collections::IEnumerator> OuiChapterSelectIcon::HighlightUnlockRoutine(System::Action<> onComplete)
{
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() * 2.f)
    {
        this->spotlightRadius = 128.f + (1.f - Ease::CubeOut(p)) * 128.f;
        this->spotlightAlpha = Ease::CubeOut(p) * 0.8f;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    Audio::Play(u"event:/ui/postgame/unlock_newchapter_icon");
    this->HideIcon = false;
    this->wiggler->Start();
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 2f;
    
    for (float p = 1.f; p > 0.f; p -= Engine::get_DeltaTime() * 2.f)
    {
        this->spotlightRadius = 128.f + (1.f - Ease::CubeOut(p)) * 128.f;
        this->spotlightAlpha = Ease::CubeOut(p) * 0.8f;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->spotlightAlpha = 0.f;
    if (onComplete != nullptr)
    {
        onComplete();
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void OuiChapterSelectIcon::_anonymous_method_1(System::SharedPtr<OuiChapterSelectIcon> self, System::SharedPtr<Monocle::Tween> t)
{
    this->tween.reset();
}

void OuiChapterSelectIcon::StartTween(float duration, System::Action<System::SharedPtr<Monocle::Tween>> callback)
{
    this->StopTween();
    Monocle::Entity::Add(this->tween = Tween::Create(Monocle::Tween::TweenMode::Oneshot, static_cast<Ease::Easer>(nullptr), duration, true));
    this->tween->OnUpdate = callback;
    this->tween->OnComplete = std::bind(&OuiChapterSelectIcon::_anonymous_method_1, this, System::MakeSharedPtr(this), std::placeholders::_1);
}

void OuiChapterSelectIcon::StopTween()
{
    if (this->tween != nullptr)
    {
        Monocle::Entity::Remove(this->tween);
    }
    this->tween.reset();
}

void OuiChapterSelectIcon::SetSelectedPercent(Microsoft::Xna::Framework::Vector2 from, float p)
{
    System::SharedPtr<OuiChapterPanel> ui = (System::AsCast<Celeste::Overworld>(Monocle::Entity::get_Scene()))->GetUI<System::SharedPtr<OuiChapterPanel> >();
    Microsoft::Xna::Framework::Vector2 vector = ui->get_OpenPosition() + ui->get_IconOffset();
    SimpleCurve simpleCurve(from, vector, (from + vector) / 2.f + Microsoft::Xna::Framework::Vector2(0.f, 30.f));
    float num = 1.f + ((p < 0.5f) ? (p * 2.f) : ((1.f - p) * 2.f));
    this->Scale.X = (float)System::Math::Cos((double)(Ease::SineInOut(p) * 6.2831855f)) * num;
    this->Scale.Y = num;
    this->Position = simpleCurve.GetPoint(Ease::Invert(Ease::CubeInOut)(p));
    this->Rotation = Ease::UpDown(Ease::SineInOut(p)) * 0.017453292f * 15.f * (float)this->rotateDir;
    if (p <= 0.f)
    {
        this->rotateDir = -1;
        return;
    }
    if (p >= 1.f)
    {
        this->rotateDir = 1;
    }
}

void OuiChapterSelectIcon::Update()
{
    if (SaveData::Instance != nullptr)
    {
        this->sizeEase = Calc::Approach(this->sizeEase, (SaveData::Instance->LastArea.ID == this->Area) ? 1.f : 0.f, Engine::get_DeltaTime() * 4.f);
        if (SaveData::Instance->LastArea.ID == this->Area)
        {
            Monocle::Entity::set_Depth(-50);
        }
        else
        {
            Monocle::Entity::set_Depth(-45);
        }
        if (this->tween == nullptr)
        {
            if (this->selected)
            {
                System::SharedPtr<OuiChapterPanel> ui = (System::AsCast<Celeste::Overworld>(Monocle::Entity::get_Scene()))->GetUI<System::SharedPtr<OuiChapterPanel> >();
                this->Position = ((!ui->EnteringChapter) ? ui->get_OpenPosition() : ui->Position) + ui->get_IconOffset();
            }
            else if (!this->hidden)
            {
                this->Position = Calc::Approach(this->Position, this->get_IdlePosition(), 2400.f * Engine::get_DeltaTime());
            }
        }
        if (this->New && Monocle::Entity::get_Scene()->OnInterval(1.5f))
        {
            this->newWiggle->Start();
        }
        Monocle::Entity::Update();
    }
}

void OuiChapterSelectIcon::Render()
{
    System::SharedPtr<MTexture> mtexture = this->front;
    Microsoft::Xna::Framework::Vector2 vector = this->Scale;
    int32_t num = mtexture->get_Width();
    if (vector.X < 0.f)
    {
        mtexture = this->back;
    }
    if (this->AssistModeUnlockable)
    {
        mtexture = GFX::Gui->idx_get(u"areas/lock");
        num -= 32;
    }
    if (!this->HideIcon)
    {
        vector *= (100.f + 44.f * Ease::CubeInOut(this->sizeEase)) / (float)num;
        if (SaveData::Instance != nullptr && SaveData::Instance->Assists.MirrorMode)
        {
            vector.X = -vector.X;
        }
        mtexture->DrawCentered(this->Position + this->shake, Microsoft::Xna::Framework::Color::get_White(), vector, this->Rotation);
        if (this->New && SaveData::Instance != nullptr && !SaveData::Instance->CheatMode && this->Area == SaveData::Instance->UnlockedAreas && !this->selected && this->tween == nullptr && !this->AssistModeUnlockable && Celeste::Celeste::PlayMode != Celeste::Celeste::PlayModes::Event)
        {
            Microsoft::Xna::Framework::Vector2 vector2 = this->Position + Microsoft::Xna::Framework::Vector2((float)num * 0.25f, (float)(-(float)mtexture->get_Height()) * 0.25f);
            vector2 += Microsoft::Xna::Framework::Vector2::get_UnitY() * -System::Math::Abs(this->newWiggle->get_Value() * 30.f);
            GFX::Gui->idx_get(u"areas/new")->DrawCentered(vector2);
        }
    }
    if (this->spotlightAlpha > 0.f)
    {
        HiresRenderer::EndRender();
        SpotlightWipe::DrawSpotlight(Microsoft::Xna::Framework::Vector2(this->Position.X, this->get_IdlePosition().Y), this->spotlightRadius, Microsoft::Xna::Framework::Color::get_Black() * this->spotlightAlpha);
        HiresRenderer::BeginRender(nullptr, nullptr);
        return;
    }
    if (this->AssistModeUnlockable && SaveData::Instance->LastArea.ID == this->Area && !this->hidden)
    {
        ActiveFont::DrawOutline(Dialog::Clean(u"ASSIST_SKIP", nullptr), this->Position + Microsoft::Xna::Framework::Vector2(0.f, 100.f), Microsoft::Xna::Framework::Vector2(0.5f, 0.f), Microsoft::Xna::Framework::Vector2::get_One() * 0.7f, Microsoft::Xna::Framework::Color::get_White(), 2.f, Microsoft::Xna::Framework::Color::get_Black());
    }
}

OuiChapterSelectIcon::~OuiChapterSelectIcon()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void OuiChapterSelectIcon::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::OuiChapterSelectIcon::Scale", this->Scale);
    result.Add("Celeste::OuiChapterSelectIcon::newWiggle", this->newWiggle);
    result.Add("Celeste::OuiChapterSelectIcon::tween", this->tween);
    result.Add("Celeste::OuiChapterSelectIcon::wiggler", this->wiggler);
    result.Add("Celeste::OuiChapterSelectIcon::shake", this->shake);
    result.Add("Celeste::OuiChapterSelectIcon::front", this->front);
    result.Add("Celeste::OuiChapterSelectIcon::back", this->back);
}
#endif

} // namespace Celeste
