#pragma once

#include "Monocle/Component.h"

namespace FMOD
{
namespace Studio
{
class EventInstance;
} // namespace Studio
} // namespace FMOD
namespace Monocle
{
class Camera;
class Component;
class Entity;
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x020002BB RID: 699
class SoundSource : public Monocle::Component
{
    typedef SoundSource ThisType;
    typedef Monocle::Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    bool get_Playing();
    bool get_Is3D();
    bool get_IsOneshot();
    bool get_InstancePlaying();
    
    System::String EventName;
    Microsoft::Xna::Framework::Vector2 Position;
    bool DisposeOnTransition;
    bool RemoveOnOneshotEnd;
    
    SoundSource();
    SoundSource(System::String path);
    SoundSource(Microsoft::Xna::Framework::Vector2 offset, System::String path);
    
    void Added(System::SharedPtr<Monocle::Entity> entity) override;
    System::SharedPtr<SoundSource> Play(System::String path, System::String param = nullptr, float value = 0.f);
    System::SharedPtr<SoundSource> Param(System::String param, float value);
    System::SharedPtr<SoundSource> Pause();
    System::SharedPtr<SoundSource> Resume();
    System::SharedPtr<SoundSource> Stop(bool allowFadeout = true);
    void UpdateSfxPosition();
    void Update() override;
    void EntityRemoved(System::SharedPtr<Monocle::Scene> scene) override;
    void Removed(System::SharedPtr<Monocle::Entity> entity) override;
    void SceneEnd(System::SharedPtr<Monocle::Scene> scene) override;
    void DebugRender(System::SharedPtr<Monocle::Camera> camera) override;
    
protected:

    virtual ~SoundSource();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool pr_Playing;
    
    void set_Playing(bool value);
    
    System::SharedPtr<FMOD::Studio::EventInstance> instance;
    bool is3D;
    bool isOneshot;
    
};

} // namespace Celeste


