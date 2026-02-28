#include "CSGEN_StrawberrySeeds.h"

#include <system/details/lambda_capture_holder.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator_ng.h>
#include <system/collections/ienumerator.h>
#include <system/action.h>
#include <functional>
#include <cstdint>

#include "Tags.h"
#include "StrawberrySeed.h"
#include "Strawberry.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleSystem.h"
#include "Monocle/Entity.h"
#include "Monocle/Ease.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Level.h"
#include "Input.h"
#include "FMOD/Studio/EventInstance.h"
#include "Audio.h"


using namespace FMOD::Studio;
using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1401531563u, ::Celeste::CSGEN_StrawberrySeeds, ThisTypeBaseTypesInfo);

CSGEN_StrawberrySeeds::CSGEN_StrawberrySeeds(System::SharedPtr<Strawberry> strawberry) : CutsceneEntity(true, false)
{
    this->strawberry = strawberry;
}

void CSGEN_StrawberrySeeds::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    this->cameraStart = level->Camera->Position;
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Cutscene(level), true));
}

System::SharedPtr<System::Collections::IEnumerator> CSGEN_StrawberrySeeds::Cutscene(System::SharedPtr<Celeste::Level> level)
{
    this->sfx = Audio::Play(u"event:/game/general/seed_complete_main", this->Position);
    this->snapshot = Audio::CreateSnapshot(u"snapshot:/music_mains_mute", true);
    System::SharedPtr<Player> entity = Celeste::CutsceneEntity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (entity != nullptr)
    {
        this->cameraStart = entity->get_CameraTarget();
    }
    
    {
        auto strawberrySeed_enumerator = (this->strawberry->Seeds)->GetEnumerator();
        while (strawberrySeed_enumerator->MoveNext())
        {
            auto&& strawberrySeed = strawberrySeed_enumerator->get_Current();
            
            strawberrySeed->OnAllCollected();
        }
    }
    this->strawberry->set_Depth(-2000002);
    this->strawberry->AddTag(BitTag::to_Int32(Tags::FrozenUpdate));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.35f;
    
    Celeste::CutsceneEntity::set_Tag((BitTag::to_Int32(Tags::FrozenUpdate) | BitTag::to_Int32(Tags::HUD)));
    level->Frozen = true;
    level->FormationBackdrop->Display = true;
    level->FormationBackdrop->Alpha = 0.5f;
    level->Displacement->Clear();
    level->Displacement->Enabled = false;
    Audio::BusPaused(u"bus:/gameplay_sfx/ambience", System::Nullable<bool>(true));
    Audio::BusPaused(u"bus:/gameplay_sfx/char", System::Nullable<bool>(true));
    Audio::BusPaused(u"bus:/gameplay_sfx/game/general/yes_pause", System::Nullable<bool>(true));
    Audio::BusPaused(u"bus:/gameplay_sfx/game/chapters", System::Nullable<bool>(true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    this->system = System::MakeObject<ParticleSystem>(-2000002, 50);
    this->system->set_Tag(BitTag::to_Int32(Tags::FrozenUpdate));
    level->Add(this->system);
    float num = 6.2831855f / (float)this->strawberry->Seeds->get_Count();
    float num2 = 1.5707964f;
    Microsoft::Xna::Framework::Vector2 vector = Microsoft::Xna::Framework::Vector2::get_Zero();
    
    {
        auto strawberrySeed2_enumerator = (this->strawberry->Seeds)->GetEnumerator();
        while (strawberrySeed2_enumerator->MoveNext())
        {
            auto&& strawberrySeed2 = strawberrySeed2_enumerator->get_Current();
            
            vector += strawberrySeed2->Position;
        }
    }
    vector /= (float)this->strawberry->Seeds->get_Count();
    
    {
        auto strawberrySeed3_enumerator = (this->strawberry->Seeds)->GetEnumerator();
        while (strawberrySeed3_enumerator->MoveNext())
        {
            auto&& strawberrySeed3 = strawberrySeed3_enumerator->get_Current();
            
            strawberrySeed3->StartSpinAnimation(vector, this->strawberry->Position, num2, 4.f);
            num2 -= num;
        }
    }
    Microsoft::Xna::Framework::Vector2 vector2 = this->strawberry->Position - Microsoft::Xna::Framework::Vector2(160.f, 90.f);
    vector2 = Calc::Clamp(vector2, (float)level->get_Bounds().get_Left(), (float)level->get_Bounds().get_Top(), (float)(level->get_Bounds().get_Right() - 320), (float)(level->get_Bounds().get_Bottom() - 180));
    Monocle::Entity::Add(System::MakeObject<Coroutine>(CutsceneEntity::CameraTo(vector2, 3.5f, Ease::CubeInOut, 0.f), true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 4f;
    
    Input::Rumble(Celeste::RumbleStrength::Light, Celeste::RumbleLength::Long);
    Audio::Play(u"event:/game/general/seed_complete_berry", this->strawberry->Position);
    
    {
        auto strawberrySeed4_enumerator = (this->strawberry->Seeds)->GetEnumerator();
        while (strawberrySeed4_enumerator->MoveNext())
        {
            auto&& strawberrySeed4 = strawberrySeed4_enumerator->get_Current();
            
            strawberrySeed4->StartCombineAnimation(this->strawberry->Position, 0.6f, this->system);
        }
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.6f;
    
    Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Medium);
    
    {
        auto strawberrySeed5_enumerator = (this->strawberry->Seeds)->GetEnumerator();
        while (strawberrySeed5_enumerator->MoveNext())
        {
            auto&& strawberrySeed5 = strawberrySeed5_enumerator->get_Current();
            
            strawberrySeed5->RemoveSelf();
        }
    }
    this->strawberry->CollectedSeeds();
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    float dist = (level->Camera->Position - this->cameraStart).Length();
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return CutsceneEntity.CameraTo (this.cameraStart, dist / 180f, null, 0f);
    
    if (dist > 80.f)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.25f;
        
    }
    level->EndCutscene();
    this->OnEnd(level);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CSGEN_StrawberrySeeds::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    System::Details::LambdaCaptureHolder<System::SharedPtr<Celeste::Level>> _lch_level = level;
    System::SharedPtr<Celeste::Level>& _level = _lch_level.GetCapture();
    if (this->WasSkipped)
    {
        Audio::Stop(this->sfx, true);
    }
    auto self = System::SharedPtr<CSGEN_StrawberrySeeds>(this);
    level->OnEndOfFrame.connect(static_cast<std::function<void()>>([_lch_level, &_level, self]() -> void
    {
        if (self->WasSkipped)
        {
            
            {
                auto strawberrySeed_enumerator = (self->strawberry->Seeds)->GetEnumerator();
                while (strawberrySeed_enumerator->MoveNext())
                {
                    auto&& strawberrySeed = strawberrySeed_enumerator->get_Current();
                    
                    strawberrySeed->RemoveSelf();
                }
            }
            self->strawberry->CollectedSeeds();
            _level->Camera->Position = self->cameraStart;
        }
        self->strawberry->set_Depth(-100);
        self->strawberry->RemoveTag(BitTag::to_Int32(Tags::FrozenUpdate));
        _level->Frozen = false;
        _level->FormationBackdrop->Display = false;
        _level->Displacement->Enabled = true;
    }));
    Monocle::Entity::RemoveSelf();
}

void CSGEN_StrawberrySeeds::EndSfx()
{
    Audio::BusPaused(u"bus:/gameplay_sfx/ambience", System::Nullable<bool>(false));
    Audio::BusPaused(u"bus:/gameplay_sfx/char", System::Nullable<bool>(false));
    Audio::BusPaused(u"bus:/gameplay_sfx/game/general/yes_pause", System::Nullable<bool>(false));
    Audio::BusPaused(u"bus:/gameplay_sfx/game/chapters", System::Nullable<bool>(false));
    Audio::ReleaseSnapshot(this->snapshot);
}

void CSGEN_StrawberrySeeds::Removed(System::SharedPtr<Monocle::Scene> scene)
{
    this->EndSfx();
    Monocle::Entity::Removed(scene);
}

void CSGEN_StrawberrySeeds::SceneEnd(System::SharedPtr<Monocle::Scene> scene)
{
    this->EndSfx();
    Monocle::Entity::SceneEnd(scene);
}

CSGEN_StrawberrySeeds::~CSGEN_StrawberrySeeds()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CSGEN_StrawberrySeeds::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CutsceneEntity::GetSharedMembers(result);
    
    result.Add("Celeste::CSGEN_StrawberrySeeds::strawberry", this->strawberry);
    result.Add("Celeste::CSGEN_StrawberrySeeds::cameraStart", this->cameraStart);
    result.Add("Celeste::CSGEN_StrawberrySeeds::system", this->system);
    result.Add("Celeste::CSGEN_StrawberrySeeds::snapshot", this->snapshot);
    result.Add("Celeste::CSGEN_StrawberrySeeds::sfx", this->sfx);
}
#endif

} // namespace Celeste
