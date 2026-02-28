#include "TotalStrawberriesDisplay.h"

#include <system/scope_guard.h>

#include "Tags.h"
#include "StrawberriesCounter.h"
#include "SpeedrunType.h"
#include "Settings.h"
#include "SaveData.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "GFX.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1761399162u, ::Celeste::TotalStrawberriesDisplay, ThisTypeBaseTypesInfo);

const float TotalStrawberriesDisplay::NumberUpdateDelay = 0.4f;
const float TotalStrawberriesDisplay::ComboUpdateDelay = 0.3f;
const float TotalStrawberriesDisplay::AfterUpdateDelay = 2.f;
const float TotalStrawberriesDisplay::LerpInSpeed = 1.2f;
const float TotalStrawberriesDisplay::LerpOutSpeed = 2.f;
Microsoft::Xna::Framework::Color TotalStrawberriesDisplay::FlashColor;

TotalStrawberriesDisplay::__StaticConstructor__ TotalStrawberriesDisplay::s_constructor__;

TotalStrawberriesDisplay::TotalStrawberriesDisplay() : DrawLerp(0), strawberriesUpdateTimer(0)
    , strawberriesWaitTimer(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Y(96.f);
    Monocle::Entity::set_Depth(-101);
    Monocle::Entity::set_Tag((BitTag::to_Int32(Tags::HUD) | BitTag::to_Int32(Tags::Global) | BitTag::to_Int32(Tags::PauseUpdate) | BitTag::to_Int32(Tags::TransitionUpdate)));
    this->bg = GFX::Gui->idx_get(u"strawberryCountBG");
    Monocle::Entity::Add(this->strawberries = System::MakeObject<StrawberriesCounter>(false, SaveData::Instance->TotalStrawberries, 0, false));
}

void TotalStrawberriesDisplay::Update()
{
    Monocle::Entity::Update();
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
    if (SaveData::Instance->TotalStrawberries > this->strawberries->get_Amount() && this->strawberriesUpdateTimer <= 0.f)
    {
        this->strawberriesUpdateTimer = 0.4f;
    }
    if (SaveData::Instance->TotalStrawberries > this->strawberries->get_Amount() || this->strawberriesUpdateTimer > 0.f || this->strawberriesWaitTimer > 0.f || (level->Paused && level->PauseMainMenuOpen))
    {
        this->DrawLerp = Calc::Approach(this->DrawLerp, 1.f, 1.2f * Engine::get_RawDeltaTime());
    }
    else
    {
        this->DrawLerp = Calc::Approach(this->DrawLerp, 0.f, 2.f * Engine::get_RawDeltaTime());
    }
    if (this->strawberriesWaitTimer > 0.f)
    {
        this->strawberriesWaitTimer -= Engine::get_RawDeltaTime();
    }
    if (this->strawberriesUpdateTimer > 0.f && this->DrawLerp == 1.f)
    {
        this->strawberriesUpdateTimer -= Engine::get_RawDeltaTime();
        if (this->strawberriesUpdateTimer <= 0.f)
        {
            if (this->strawberries->get_Amount() < SaveData::Instance->TotalStrawberries)
            {
                System::SharedPtr<StrawberriesCounter> strawberriesCounter = this->strawberries;
                int32_t amount = strawberriesCounter->get_Amount();
                strawberriesCounter->set_Amount(amount + 1);
            }
            this->strawberriesWaitTimer = 2.f;
            if (this->strawberries->get_Amount() < SaveData::Instance->TotalStrawberries)
            {
                this->strawberriesUpdateTimer = 0.3f;
            }
        }
    }
    if (this->Visible)
    {
        float num = 96.f;
        if (!level->TimerHidden)
        {
            if (Settings::Instance->SpeedrunClock == Celeste::SpeedrunType::Chapter)
            {
                num += 58.f;
            }
            else if (Settings::Instance->SpeedrunClock == Celeste::SpeedrunType::File)
            {
                num += 78.f;
            }
        }
        Monocle::Entity::set_Y(Calc::Approach(Monocle::Entity::get_Y(), num, Engine::get_DeltaTime() * 800.f));
    }
    this->Visible = (this->DrawLerp > 0.f);
}

void TotalStrawberriesDisplay::Render()
{
    Microsoft::Xna::Framework::Vector2 vector = Microsoft::Xna::Framework::Vector2::Lerp(Microsoft::Xna::Framework::Vector2((float)(-(float)this->bg->get_Width()), Monocle::Entity::get_Y()), Microsoft::Xna::Framework::Vector2(32.f, Monocle::Entity::get_Y()), Ease::CubeOut(this->DrawLerp));
    vector = Calc::Round(vector);
    this->bg->DrawJustified(vector + Microsoft::Xna::Framework::Vector2(-96.f, 12.f), Microsoft::Xna::Framework::Vector2(0.f, 0.5f));
    this->strawberries->Position = vector + Microsoft::Xna::Framework::Vector2(0.f, -Monocle::Entity::get_Y());
    this->strawberries->Render();
}

TotalStrawberriesDisplay::__StaticConstructor__::__StaticConstructor__()
{
    FlashColor = Calc::HexToColor(u"FF5E76");
}

TotalStrawberriesDisplay::~TotalStrawberriesDisplay()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void TotalStrawberriesDisplay::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::TotalStrawberriesDisplay::bg", this->bg);
    result.Add("Celeste::TotalStrawberriesDisplay::strawberries", this->strawberries);
}
#endif

} // namespace Celeste
