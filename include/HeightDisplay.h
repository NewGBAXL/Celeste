#pragma once

#include <system/string.h>
#include <cstdint>

#include "Monocle/Entity.h"

namespace Monocle
{
class Entity;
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

// Token: 0x020001ED RID: 493
class HeightDisplay : public Monocle::Entity
{
    typedef HeightDisplay ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    HeightDisplay(int32_t index);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void Render() override;
    void Removed(System::SharedPtr<Monocle::Scene> scene) override;
    
protected:

    virtual ~HeightDisplay();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool get_drawText();
    
    int32_t index;
    System::String text;
    System::String leftText;
    System::String rightText;
    float leftSize;
    float rightSize;
    float numberSize;
    Microsoft::Xna::Framework::Vector2 size;
    int32_t height;
    float approach;
    float ease;
    float pulse;
    System::String spawnedLevel;
    bool setAudioProgression;
    bool easingCamera;
    
    System::SharedPtr<System::Collections::IEnumerator> Routine();
    System::SharedPtr<System::Collections::IEnumerator> CameraUp();
    void StepAudioProgression();
    
};

} // namespace Celeste


