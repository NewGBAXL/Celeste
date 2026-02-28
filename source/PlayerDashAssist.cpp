#include "PlayerDashAssist.h"

#include <system/scope_guard.h>
#include <system/primitive_types.h>

#include "Tags.h"
#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Monocle/Atlas.h"
#include "Input.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "Facings.h"
#include "Audio.h"


using namespace FMOD::Studio;
using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(127139781u, ::Celeste::PlayerDashAssist, ThisTypeBaseTypesInfo);

PlayerDashAssist::PlayerDashAssist() : Direction(0), Scale(0), timer(0), paused(false), lastIndex(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::Global));
    Monocle::Entity::set_Depth(-1000000);
    this->Visible = false;
    this->images = GFX::Game->GetAtlasSubtextures(u"util/dasharrow/dasharrow");
}

void PlayerDashAssist::Update()
{
    if (!Engine::DashAssistFreeze)
    {
        if (this->paused)
        {
            if (!Monocle::Entity::get_Scene()->Paused)
            {
                Audio::set_PauseGameplaySfx(false);
            }
            this->DisableSnapshot();
            this->timer = 0.f;
            this->paused = false;
        }
        return;
    }
    this->paused = true;
    Audio::set_PauseGameplaySfx(true);
    this->timer += Engine::get_RawDeltaTime();
    if (this->timer > 0.2f && this->snapshot == nullptr)
    {
        this->EnableSnapshot();
    }
    System::SharedPtr<Player> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (entity == nullptr)
    {
        return;
    }
    float num = Calc::Angle(Input::GetAimVector(entity->Facing));
    if (Calc::AbsAngleDiff(num, this->Direction) >= 1.5807964f)
    {
        this->Direction = num;
        this->Scale = 0.f;
    }
    else
    {
        this->Direction = Calc::AngleApproach(this->Direction, num, 18.849556f * Engine::get_RawDeltaTime());
    }
    this->Scale = Calc::Approach(this->Scale, 1.f, Engine::get_DeltaTime() * 4.f);
    int32_t num2 = 1 + (8 + (int32_t)System::Math::Round((double)(num / 0.7853982f))) % 8;
    if (this->lastIndex != 0 && this->lastIndex != num2)
    {
        Audio::Play(u"event:/game/general/assist_dash_aim", entity->get_Center(), u"dash_direction", (float)num2);
    }
    this->lastIndex = num2;
}

void PlayerDashAssist::Render()
{
    System::SharedPtr<Player> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (entity == nullptr)
    {
        return;
    }
    if (!Engine::DashAssistFreeze)
    {
        return;
    }
    System::SharedPtr<MTexture> mtexture;
    float num = std::numeric_limits<float>::max();
    for (int32_t i = 0; i < 8; i++)
    {
        float num2 = Calc::AngleDiff(6.2831855f * ((float)i / 8.f), this->Direction);
        if (System::Math::Abs(num2) < System::Math::Abs(num))
        {
            num = num2;
            mtexture = this->images->idx_get(i);
        }
    }
    if (mtexture != nullptr)
    {
        if (System::Math::Abs(num) < 0.05f)
        {
            num = 0.f;
        }
        mtexture->DrawOutlineCentered(Calc::Round((entity->get_Center() + this->Offset + Calc::AngleToVector(this->Direction, 20.f))), Microsoft::Xna::Framework::Color::get_White(), Ease::BounceOut(this->Scale), num);
    }
}

void PlayerDashAssist::EnableSnapshot()
{
}

void PlayerDashAssist::DisableSnapshot()
{
    if (this->snapshot != nullptr)
    {
        Audio::ReleaseSnapshot(this->snapshot);
        this->snapshot.reset();
    }
}

void PlayerDashAssist::Removed(System::SharedPtr<Monocle::Scene> scene)
{
    this->DisableSnapshot();
    Monocle::Entity::Removed(scene);
}

void PlayerDashAssist::SceneEnd(System::SharedPtr<Monocle::Scene> scene)
{
    this->DisableSnapshot();
    Monocle::Entity::SceneEnd(scene);
}

PlayerDashAssist::~PlayerDashAssist()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void PlayerDashAssist::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::PlayerDashAssist::Offset", this->Offset);
    result.Add("Celeste::PlayerDashAssist::images", this->images);
    result.Add("Celeste::PlayerDashAssist::snapshot", this->snapshot);
}
#endif

} // namespace Celeste
