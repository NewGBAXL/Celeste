#include "OuiJournalPoem.h"

#include <system/scope_guard.h>
#include <system/details/lambda_capture_holder.h>
#include <system/collections/ienumerator_ng.h>
#include <functional>

#include "SaveData.h"
#include "OuiJournal.h"
#include "MTN.h"
#include "Monocle/Wiggler.h"
#include "Monocle/VirtualRenderTarget.h"
#include "Monocle/VirtualButton.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "Language.h"
#include "Input.h"
#include "FMOD/Studio/EventInstance.h"
#include "Dialog.h"
#include "Audio.h"
#include "AreaData.h"
#include "ActiveFont.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(912652863u, ::Celeste::OuiJournalPoem::PoemLine, ThisTypeBaseTypesInfo);

void OuiJournalPoem::PoemLine::Render()
{
    float num = 100.f + Ease::CubeInOut(this->HoveringEase) * 20.f;
    float y = OuiJournalPoem::GetY(this->Index);
    Draw::Rect(num, y - 22.f, 810.f, 44.f, Microsoft::Xna::Framework::Color::get_White() * 0.25f);
    Microsoft::Xna::Framework::Vector2 scale = Microsoft::Xna::Framework::Vector2::get_One() * (0.6f + this->HoldingEase * 0.4f);
    MTN::Journal->idx_get(this->Remix ? System::String(u"heartgem1") : System::String(u"heartgem0"))->DrawCentered(Microsoft::Xna::Framework::Vector2(num + 20.f, y), Microsoft::Xna::Framework::Color::get_White(), scale);
    Microsoft::Xna::Framework::Color color = Microsoft::Xna::Framework::Color::get_Black() * (0.7f + this->HoveringEase * 0.3f);
    Microsoft::Xna::Framework::Vector2 scale2 = Microsoft::Xna::Framework::Vector2::get_One() * (0.5f + this->HoldingEase * 0.1f);
    ActiveFont::Draw(this->Text, Microsoft::Xna::Framework::Vector2(num + 60.f, y), Microsoft::Xna::Framework::Vector2(0.f, 0.5f), scale2, color);
}

OuiJournalPoem::PoemLine::PoemLine() : Index(0), HoveringEase(0), HoldingEase(0), Remix(false)
{
}


RTTI_INFO_IMPL_HASH(1879203524u, ::Celeste::OuiJournalPoem, ThisTypeBaseTypesInfo);

const float OuiJournalPoem::textScale = 0.5f;
const float OuiJournalPoem::holdingScaleAdd = 0.1f;
const float OuiJournalPoem::poemHeight = 44.f;
const float OuiJournalPoem::poemSpacing = 4.f;
const float OuiJournalPoem::poemStanzaSpacing = 16.f;

OuiJournalPoem::OuiJournalPoem(System::SharedPtr<OuiJournal> journal) : OuiJournalPage(journal)
    , lines(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<OuiJournalPoem::PoemLine>>>())
    , index(0), slider(0), dragging(false), swapping(false), swapRoutine(System::MakeObject<Coroutine>(true))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->wiggler = Wiggler::Create(0.4f, 4.f, static_cast<System::Action<float>>(nullptr), false, false);
    
    this->PageTexture = u"page";
    this->swapRoutine->RemoveOnComplete = false;
    float num = 0.f;
    
    {
        auto text_enumerator = (SaveData::Instance->Poem)->GetEnumerator();
        while (text_enumerator->MoveNext())
        {
            auto&& text = text_enumerator->get_Current();
            
            System::String text2 = Dialog::Clean(System::String(u"poem_") + text, nullptr);
            text2 = text2.Replace(u"\n", u" - ");
            this->lines->Add([&]{ auto tmp_0 = System::MakeObject<OuiJournalPoem::PoemLine>(); tmp_0->Text = text2; tmp_0->Index = num; tmp_0->Remix = AreaData::IsPoemRemix(text); return tmp_0; }());
            num += 1.f;
        }
    }
}

float OuiJournalPoem::GetY(float index)
{
    return 120.f + 44.f * (index + 0.5f) + 4.f * index + (float)((int32_t)index / 4) * 16.f;
}

void OuiJournalPoem::Redraw(System::SharedPtr<Monocle::VirtualRenderTarget> buffer)
{
    Celeste::OuiJournalPage::Redraw(buffer);
    Draw::get_SpriteBatch()->Begin();
    ActiveFont::Draw(Dialog::Clean(u"journal_poem", nullptr), Microsoft::Xna::Framework::Vector2(60.f, 60.f), Microsoft::Xna::Framework::Vector2(0.f, 0.5f), Microsoft::Xna::Framework::Vector2::get_One(), Microsoft::Xna::Framework::Color::get_Black() * 0.6f);
    
    {
        auto poemLine_enumerator = (this->lines)->GetEnumerator();
        while (poemLine_enumerator->MoveNext())
        {
            auto&& poemLine = poemLine_enumerator->get_Current();
            
            poemLine->Render();
        }
    }
    if (this->lines->get_Count() > 0)
    {
        System::SharedPtr<MTexture> mtexture = MTN::Journal->idx_get(this->dragging ? System::String(u"poemSlider") : System::String(u"poemArrow"));
        Microsoft::Xna::Framework::Vector2 position(50.f, OuiJournalPoem::GetY(this->slider));
        mtexture->DrawCentered(position, Microsoft::Xna::Framework::Color::get_White(), 1.f + 0.25f * this->wiggler->get_Value());
    }
    Draw::get_SpriteBatch()->End();
}

void OuiJournalPoem::_anonymous_method_0(System::SharedPtr<OuiJournalPoem> self, System::SharedPtr<Monocle::Tween> t)
{
    this->tween.reset();
}

System::SharedPtr<System::Collections::IEnumerator> OuiJournalPoem::Swap(int32_t a, int32_t b)
{
    System::Details::LambdaCaptureHolder<int32_t> _lch_a = a;
    int32_t& _a = _lch_a.GetCapture();
    System::Details::LambdaCaptureHolder<int32_t> _lch_b = b;
    int32_t& _b = _lch_b.GetCapture();
    System::String value = SaveData::Instance->Poem->idx_get(a);
    SaveData::Instance->Poem->idx_set(a, SaveData::Instance->Poem->idx_get(b));
    SaveData::Instance->Poem->idx_set(b, value);
    System::Details::LambdaCaptureHolder<System::SharedPtr<OuiJournalPoem::PoemLine>> _lch_poemA = this->lines->idx_get(a);
    System::SharedPtr<OuiJournalPoem::PoemLine> &poemA = _lch_poemA.GetCapture();
    System::Details::LambdaCaptureHolder<System::SharedPtr<OuiJournalPoem::PoemLine>> _lch_poemB = this->lines->idx_get(b);
    System::SharedPtr<OuiJournalPoem::PoemLine> &poemB = _lch_poemB.GetCapture();
    System::SharedPtr<OuiJournalPoem::PoemLine> value2 = this->lines->idx_get(a);
    this->lines->idx_set(a, this->lines->idx_get(b));
    this->lines->idx_set(b, value2);
    this->tween = Tween::Create(Monocle::Tween::TweenMode::Oneshot, Ease::CubeInOut, 0.125f, true);
    this->tween->OnUpdate = System::Action<System::SharedPtr<Tween>>(static_cast<std::function<void(System::SharedPtr<Tween> t)>>([_lch_poemA, &poemA, _lch_a, &_a, _lch_b, &_b, _lch_poemB, &poemB](System::SharedPtr<Tween> t) -> void
    {
        poemA->Index = Microsoft::Xna::Framework::MathHelper::Lerp((float)_a, (float)_b, t->get_Eased());
        poemB->Index = Microsoft::Xna::Framework::MathHelper::Lerp((float)_b, (float)_a, t->get_Eased());
    })).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("poemA", poemA).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("_a", _a).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("_b", _b).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("poemB", poemB);
    this->tween->OnComplete = std::bind(&OuiJournalPoem::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.tween.Wait ();
    
    this->swapping = false;
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void OuiJournalPoem::Update()
{
    if (this->lines->get_Count() <= 0)
    {
        return;
    }
    if (this->tween != nullptr && this->tween->Active)
    {
        this->tween->Update();
    }
    if (Input::MenuDown->get_Pressed() && this->index + 1 < this->lines->get_Count() && !this->swapping)
    {
        if (this->dragging)
        {
            Audio::Play(u"event:/ui/world_map/journal/heart_shift_down");
            this->swapRoutine->Replace(this->Swap(this->index, this->index + 1));
            this->swapping = true;
        }
        else
        {
            Audio::Play(u"event:/ui/world_map/journal/heart_roll");
        }
        this->index++;
    }
    else if (Input::MenuUp->get_Pressed() && this->index > 0 && !this->swapping)
    {
        if (this->dragging)
        {
            Audio::Play(u"event:/ui/world_map/journal/heart_shift_up");
            this->swapRoutine->Replace(this->Swap(this->index, this->index - 1));
            this->swapping = true;
        }
        else
        {
            Audio::Play(u"event:/ui/world_map/journal/heart_roll");
        }
        this->index--;
    }
    else if (Input::MenuConfirm->get_Pressed())
    {
        this->Journal->PageTurningLocked = true;
        Audio::Play(u"event:/ui/world_map/journal/heart_grab");
        this->dragging = true;
        this->wiggler->Start();
    }
    else if (!Input::MenuConfirm->get_Check() && this->dragging)
    {
        this->Journal->PageTurningLocked = false;
        Audio::Play(u"event:/ui/world_map/journal/heart_release");
        this->dragging = false;
        this->wiggler->Start();
    }
    for (int32_t i = 0; i < this->lines->get_Count(); i++)
    {
        System::SharedPtr<OuiJournalPoem::PoemLine> poemLine = this->lines->idx_get(i);
        poemLine->HoveringEase = Calc::Approach(poemLine->HoveringEase, (this->index == i) ? 1.f : 0.f, 8.f * Engine::get_DeltaTime());
        poemLine->HoldingEase = Calc::Approach(poemLine->HoldingEase, (this->index == i && this->dragging) ? 1.f : 0.f, 8.f * Engine::get_DeltaTime());
    }
    this->slider = Calc::Approach(this->slider, (float)this->index, 16.f * Engine::get_DeltaTime());
    if (this->swapRoutine != nullptr && this->swapRoutine->Active)
    {
        this->swapRoutine->Update();
    }
    this->wiggler->Update();
    this->Redraw(this->Journal->CurrentPageBuffer);
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void OuiJournalPoem::GetSharedMembers(System::Object::shared_members_type& result) const
{
    OuiJournalPage::GetSharedMembers(result);
    
    result.Add("Celeste::OuiJournalPoem::lines", this->lines);
    result.Add("Celeste::OuiJournalPoem::swapRoutine", this->swapRoutine);
    result.Add("Celeste::OuiJournalPoem::wiggler", this->wiggler);
    result.Add("Celeste::OuiJournalPoem::tween", this->tween);
}
#endif

} // namespace Celeste
