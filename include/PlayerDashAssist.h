#pragma once

#include <system/shared_ptr.h>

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
class MTexture;
class Scene;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class List;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x0200017D RID: 381
class PlayerDashAssist : public Monocle::Entity
{
    typedef PlayerDashAssist ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    float Direction;
    float Scale;
    Microsoft::Xna::Framework::Vector2 Offset;
    
    PlayerDashAssist();
    
    void Update() override;
    void Render() override;
    void Removed(System::SharedPtr<Monocle::Scene> scene) override;
    void SceneEnd(System::SharedPtr<Monocle::Scene> scene) override;
    
protected:

    virtual ~PlayerDashAssist();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::MTexture>>> images;
    System::SharedPtr<FMOD::Studio::EventInstance> snapshot;
    float timer;
    bool paused;
    int32_t lastIndex;
    
    void EnableSnapshot();
    void DisableSnapshot();
    
};

} // namespace Celeste


