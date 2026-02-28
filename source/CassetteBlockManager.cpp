#include "CassetteBlockManager.h"

#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator.h>
#include <system/action.h>
#include <functional>

#include "TransitionListener.h"
#include "Tags.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/Engine.h"
#include "Monocle/BitTag.h"
#include "Level.h"
#include "Input.h"
#include "FMOD/Studio/EventInstance.h"
#include "FMOD/RESULT.h"
#include "EntityID.h"
#include "CassetteBlock.h"
#include "Audio.h"
#include "AreaData.h"


using namespace FMOD::Studio;
using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2249882759u, ::Celeste::CassetteBlockManager, ThisTypeBaseTypesInfo);

void CassetteBlockManager::_anonymous_method_0(System::SharedPtr<CassetteBlockManager> self)
{
    if (!Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->HasCassetteBlocks)
    {
        Monocle::Entity::RemoveSelf();
        return;
    }
    this->maxBeat = Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->CassetteBlockBeats;
    this->tempoMult = Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->CassetteBlockTempo;
}

CassetteBlockManager::CassetteBlockManager() : currentIndex(0), beatTimer(0), beatIndex(0), tempoMult(0), leadBeats(0)
    , maxBeat(0), isLevelMusic(false), beatIndexOffset(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::Global));
    Monocle::Entity::Add([&]{ auto tmp_0 = System::MakeObject<TransitionListener>(); tmp_0->OnOutBegin = std::bind(&CassetteBlockManager::_anonymous_method_0, this, System::MakeSharedPtr(this)); return tmp_0; }());
}

void CassetteBlockManager::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Awake(scene);
    this->isLevelMusic = (AreaData::Areas->idx_get(Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Session->Area->ID)->CassetteSong == nullptr);
    if (this->isLevelMusic)
    {
        this->leadBeats = 0;
        this->beatIndexOffset = 5;
    }
    else
    {
        this->beatIndexOffset = 0;
        this->leadBeats = 16;
        this->snapshot = Audio::CreateSnapshot(u"snapshot:/music_mains_mute", true);
    }
    this->maxBeat = Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->CassetteBlockBeats;
    this->tempoMult = Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->CassetteBlockTempo;
}

void CassetteBlockManager::Removed(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Removed(scene);
    if (!this->isLevelMusic)
    {
        Audio::Stop(this->snapshot, true);
        Audio::Stop(this->sfx, true);
    }
}

void CassetteBlockManager::SceneEnd(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::SceneEnd(scene);
    if (!this->isLevelMusic)
    {
        Audio::Stop(this->snapshot, true);
        Audio::Stop(this->sfx, true);
    }
}

void CassetteBlockManager::Update()
{
    Monocle::Entity::Update();
    if (this->isLevelMusic)
    {
        this->sfx = Audio::get_CurrentMusicEventInstance();
    }
    if (this->sfx == nullptr && !this->isLevelMusic)
    {
        System::String cassetteSong = AreaData::Areas->idx_get(Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Session->Area->ID)->CassetteSong;
        this->sfx = Audio::CreateInstance(cassetteSong, nullptr);
        Audio::Play(u"event:/game/general/cassette_block_switch_2");
        return;
    }
    this->AdvanceMusic(Engine::get_DeltaTime() * this->tempoMult);
}

void CassetteBlockManager::AdvanceMusic(float time)
{
    float num = this->beatTimer;
    this->beatTimer += time;
    if (this->beatTimer >= 0.16666667f)
    {
        this->beatTimer -= 0.16666667f;
        this->beatIndex++;
        this->beatIndex %= 256;
        if (this->beatIndex % 8 == 0)
        {
            this->currentIndex++;
            this->currentIndex %= this->maxBeat;
            this->SetActiveIndex(this->currentIndex);
            if (!this->isLevelMusic)
            {
                Audio::Play(u"event:/game/general/cassette_block_switch_2");
            }
            Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Short);
        }
        else if ((this->beatIndex + 1) % 8 == 0)
        {
            this->SetWillActivate((this->currentIndex + 1) % this->maxBeat);
        }
        else if ((this->beatIndex + 4) % 8 == 0 && !this->isLevelMusic)
        {
            Audio::Play(u"event:/game/general/cassette_block_switch_1");
        }
        if (this->leadBeats > 0)
        {
            this->leadBeats--;
            if (this->leadBeats == 0)
            {
                this->beatIndex = 0;
                if (!this->isLevelMusic)
                {
                    this->sfx->start();
                }
            }
        }
        if (this->leadBeats <= 0)
        {
            this->sfx->setParameterValue(u"sixteenth_note", (float)this->GetSixteenthNote());
        }
    }
}

int32_t CassetteBlockManager::GetSixteenthNote()
{
    return (this->beatIndex + this->beatIndexOffset) % 256 + 1;
}

void CassetteBlockManager::StopBlocks()
{
    
    {
        auto entity_enumerator = (Monocle::Entity::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<CassetteBlock> >())->GetEnumerator();
        while (entity_enumerator->MoveNext())
        {
            auto&& entity = entity_enumerator->get_Current();
            
            (System::ExplicitCast<Celeste::CassetteBlock>(entity))->Finish();
        }
    }
    if (!this->isLevelMusic)
    {
        Audio::Stop(this->sfx, true);
    }
}

void CassetteBlockManager::Finish()
{
    if (!this->isLevelMusic)
    {
        Audio::Stop(this->snapshot, true);
    }
    Monocle::Entity::RemoveSelf();
}

void CassetteBlockManager::OnLevelStart()
{
    this->maxBeat = Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->CassetteBlockBeats;
    this->tempoMult = Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->CassetteBlockTempo;
    if (this->beatIndex % 8 >= 5)
    {
        this->currentIndex = this->maxBeat - 2;
    }
    else
    {
        this->currentIndex = this->maxBeat - 1;
    }
    this->SilentUpdateBlocks();
}

void CassetteBlockManager::SilentUpdateBlocks()
{
    auto entity_enumerator = (Monocle::Entity::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<CassetteBlock> >())->GetEnumerator();
    while (entity_enumerator->MoveNext())
    {
        auto&& entity = entity_enumerator->get_Current();
        
        System::SharedPtr<CassetteBlock> cassetteBlock = System::ExplicitCast<Celeste::CassetteBlock>(entity);
        if (cassetteBlock->ID.Level == Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Session->Level)
        {
            cassetteBlock->SetActivatedSilently(cassetteBlock->Index == this->currentIndex);
        }
    }
}

void CassetteBlockManager::SetActiveIndex(int32_t index)
{
    auto entity_enumerator = (Monocle::Entity::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<CassetteBlock> >())->GetEnumerator();
    while (entity_enumerator->MoveNext())
    {
        auto&& entity = entity_enumerator->get_Current();
        
        System::SharedPtr<CassetteBlock> cassetteBlock = System::ExplicitCast<Celeste::CassetteBlock>(entity);
        cassetteBlock->Activated = (cassetteBlock->Index == index);
    }
}

void CassetteBlockManager::SetWillActivate(int32_t index)
{
    auto entity_enumerator = (Monocle::Entity::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<CassetteBlock> >())->GetEnumerator();
    while (entity_enumerator->MoveNext())
    {
        auto&& entity = entity_enumerator->get_Current();
        
        System::SharedPtr<CassetteBlock> cassetteBlock = System::ExplicitCast<Celeste::CassetteBlock>(entity);
        if (cassetteBlock->Index == index || cassetteBlock->Activated)
        {
            cassetteBlock->WillToggle();
        }
    }
}

CassetteBlockManager::~CassetteBlockManager()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CassetteBlockManager::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::CassetteBlockManager::sfx", this->sfx);
    result.Add("Celeste::CassetteBlockManager::snapshot", this->snapshot);
}
#endif

} // namespace Celeste
