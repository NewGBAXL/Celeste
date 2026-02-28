#pragma once

#include <system/shared_ptr.h>

#include "CutsceneEntity.h"

namespace Celeste
{
class Level;
class Strawberry;
} // namespace Celeste
namespace FMOD
{
namespace Studio
{
class EventInstance;
} // namespace Studio
} // namespace FMOD
namespace Monocle
{
class ParticleSystem;
class Scene;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000175 RID: 373
class CSGEN_StrawberrySeeds : public CutsceneEntity
{
    typedef CSGEN_StrawberrySeeds ThisType;
    typedef CutsceneEntity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    CSGEN_StrawberrySeeds(System::SharedPtr<Strawberry> strawberry);
    
    void OnBegin(System::SharedPtr<Celeste::Level> level) override;
    void OnEnd(System::SharedPtr<Celeste::Level> level) override;
    void Removed(System::SharedPtr<Monocle::Scene> scene) override;
    void SceneEnd(System::SharedPtr<Monocle::Scene> scene) override;
    
protected:

    virtual ~CSGEN_StrawberrySeeds();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Strawberry> strawberry;
    Microsoft::Xna::Framework::Vector2 cameraStart;
    System::SharedPtr<Monocle::ParticleSystem> system;
    System::SharedPtr<FMOD::Studio::EventInstance> snapshot;
    System::SharedPtr<FMOD::Studio::EventInstance> sfx;
    
    System::SharedPtr<System::Collections::IEnumerator> Cutscene(System::SharedPtr<Celeste::Level> level);
    void EndSfx();
    
};

} // namespace Celeste


