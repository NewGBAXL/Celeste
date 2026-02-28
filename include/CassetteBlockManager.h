#pragma once

#include <system/shared_ptr.h>
#include <cstdint>

#include "Monocle/Entity.h"

namespace FMOD
{
namespace Studio
{
class EventInstance;
} // namespace Studio
} // namespace FMOD
namespace Monocle
{
class Entity;
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000143 RID: 323
class CassetteBlockManager : public Monocle::Entity
{
    typedef CassetteBlockManager ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    void _anonymous_method_0(System::SharedPtr<CassetteBlockManager> self);
    
    CassetteBlockManager();
    
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    void Removed(System::SharedPtr<Monocle::Scene> scene) override;
    void SceneEnd(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void AdvanceMusic(float time);
    int32_t GetSixteenthNote();
    void StopBlocks();
    void Finish();
    void OnLevelStart();
    void SetActiveIndex(int32_t index);
    void SetWillActivate(int32_t index);
    
protected:

    virtual ~CassetteBlockManager();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    int32_t currentIndex;
    float beatTimer;
    int32_t beatIndex;
    float tempoMult;
    int32_t leadBeats;
    int32_t maxBeat;
    bool isLevelMusic;
    int32_t beatIndexOffset;
    System::SharedPtr<FMOD::Studio::EventInstance> sfx;
    System::SharedPtr<FMOD::Studio::EventInstance> snapshot;
    
    void SilentUpdateBlocks();
    
};

} // namespace Celeste


