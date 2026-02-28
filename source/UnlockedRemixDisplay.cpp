#include "UnlockedRemixDisplay.h"

#include <system/scope_guard.h>
#include <system/collections/ienumerator_ng.h>
#include <functional>

#include "TotalStrawberriesDisplay.h"
#include "Tags.h"
#include "SpeedrunType.h"
#include "Settings.h"
#include "SaveData.h"
#include "Monocle/Wiggler.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/EntityList.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "Language.h"
#include "GFX.h"
#include "Dialog.h"
#include "AreaStats.h"
#include "AreaData.h"
#include "ActiveFont.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2515427813u, ::Celeste::UnlockedRemixDisplay, ThisTypeBaseTypesInfo);

const float UnlockedRemixDisplay::DisplayDuration = 4.f;
const float UnlockedRemixDisplay::LerpInSpeed = 1.2f;
const float UnlockedRemixDisplay::LerpOutSpeed = 2.f;
const float UnlockedRemixDisplay::IconSize = 128.f;
const float UnlockedRemixDisplay::Spacing = 20.f;

UnlockedRemixDisplay::UnlockedRemixDisplay() : drawLerp(0), rotation(0), unlockedRemix(false)
    , hasCassetteAlready(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Tag((BitTag::to_Int32(Tags::HUD) | BitTag::to_Int32(Tags::Global) | BitTag::to_Int32(Tags::PauseUpdate) | BitTag::to_Int32(Tags::TransitionUpdate)));
    this->bg = GFX::Gui->idx_get(u"strawberryCountBG");
    this->icon = GFX::Gui->idx_get(u"collectables/cassette");
    this->text = Dialog::Clean(u"ui_remix_unlocked", nullptr);
    this->Visible = false;
    Monocle::Entity::set_Y(96.f);
}

void UnlockedRemixDisplay::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    this->hasCassetteAlready = SaveData::Instance->Areas->idx_get(AreaData::Get(Monocle::Entity::get_Scene())->ID)->Cassette;
    this->unlockedRemix = (System::AsCast<Celeste::Level>(scene))->Session->Cassette;
}

void UnlockedRemixDisplay::Update()
{
    Monocle::Entity::Update();
    if (!this->unlockedRemix && (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Session->Cassette)
    {
        this->unlockedRemix = true;
        Monocle::Entity::Add(System::MakeObject<Coroutine>(this->DisplayRoutine(), true));
    }
    if (this->Visible)
    {
        float num = 96.f;
        if (Settings::Instance->SpeedrunClock == Celeste::SpeedrunType::Chapter)
        {
            num += 58.f;
        }
        else if (Settings::Instance->SpeedrunClock == Celeste::SpeedrunType::File)
        {
            num += 78.f;
        }
        if (this->strawberries->Visible)
        {
            num += 96.f;
        }
        Monocle::Entity::set_Y(Calc::Approach(Monocle::Entity::get_Y(), num, Engine::get_DeltaTime() * 800.f));
    }
}

void UnlockedRemixDisplay::_anonymous_method_0(System::SharedPtr<UnlockedRemixDisplay> self, float f)
{
    this->rotation = f * 0.1f;
}

System::SharedPtr<System::Collections::IEnumerator> UnlockedRemixDisplay::DisplayRoutine()
{
    this->strawberries = Monocle::Entity::get_Scene()->get_Entities()->FindFirst<System::SharedPtr<TotalStrawberriesDisplay> >();
    this->Visible = true;
    while ((this->drawLerp += Engine::get_DeltaTime() * 1.2f) < 1.f)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    Monocle::Entity::Add(this->wiggler = Wiggler::Create(0.8f, 4.f, static_cast<System::Action<float>>(std::bind(&UnlockedRemixDisplay::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1)), true, false));
    this->drawLerp = 1.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 4f;
    
    while ((this->drawLerp -= Engine::get_DeltaTime() * 2.f) > 0.f)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->Visible = false;
    Monocle::Entity::RemoveSelf();
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void UnlockedRemixDisplay::Render()
{
    float num;
    if (this->hasCassetteAlready)
    {
        num = 188.f;
    }
    else
    {
        num = ActiveFont::Measure(this->text).X + 128.f + 80.f;
    }
    Microsoft::Xna::Framework::Vector2 vector = Microsoft::Xna::Framework::Vector2::Lerp(Microsoft::Xna::Framework::Vector2(-num, Monocle::Entity::get_Y()), Microsoft::Xna::Framework::Vector2(0.f, Monocle::Entity::get_Y()), Ease::CubeOut(this->drawLerp));
    this->bg->DrawJustified(vector + Microsoft::Xna::Framework::Vector2(num, 0.f), Microsoft::Xna::Framework::Vector2(1.f, 0.5f));
    Draw::Rect(vector.X, vector.Y - (float)(this->bg->get_Height() / 2), num - (float)this->bg->get_Width() + 1.f, (float)this->bg->get_Height(), Microsoft::Xna::Framework::Color::get_Black());
    float num2 = 128.f / (float)this->icon->get_Width();
    this->icon->DrawJustified(vector + Microsoft::Xna::Framework::Vector2(20.f + (float)this->icon->get_Width() * num2 * 0.5f, 0.f), Microsoft::Xna::Framework::Vector2(0.5f, 0.5f), Microsoft::Xna::Framework::Color::get_White(), num2, this->rotation);
    if (!this->hasCassetteAlready)
    {
        ActiveFont::DrawOutline(this->text, vector + Microsoft::Xna::Framework::Vector2(168.f, 0.f), Microsoft::Xna::Framework::Vector2(0.f, 0.6f), Microsoft::Xna::Framework::Vector2::get_One(), Microsoft::Xna::Framework::Color::get_White(), 2.f, Microsoft::Xna::Framework::Color::get_Black());
    }
}

UnlockedRemixDisplay::~UnlockedRemixDisplay()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void UnlockedRemixDisplay::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::UnlockedRemixDisplay::bg", this->bg);
    result.Add("Celeste::UnlockedRemixDisplay::icon", this->icon);
    result.Add("Celeste::UnlockedRemixDisplay::strawberries", this->strawberries);
    result.Add("Celeste::UnlockedRemixDisplay::wiggler", this->wiggler);
}
#endif

} // namespace Celeste
