#pragma once

#include "JumpThru.h"

namespace Celeste
{
class EntityData;
class Level;
class Player;
class Solid;
class SoundSource;
class TalkComponent;
class WaveDashPresentation;
} // namespace Celeste
namespace FMOD
{
namespace Studio
{
class EventInstance;
} // namespace Studio
} // namespace FMOD
namespace Microsoft
{
namespace Xna
{
namespace Framework
{
class Vector2;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Coroutine;
class Entity;
class Image;
class Scene;
class Sprite;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x020001DF RID: 479
class WaveDashTutorialMachine : public JumpThru
{
    typedef WaveDashTutorialMachine ThisType;
    typedef JumpThru BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    WaveDashTutorialMachine(Microsoft::Xna::Framework::Vector2 position);
    WaveDashTutorialMachine(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 position);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void Removed(System::SharedPtr<Monocle::Scene> scene) override;
    void SceneEnd(System::SharedPtr<Monocle::Scene> scene) override;
    
protected:

    virtual ~WaveDashTutorialMachine();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Monocle::Entity> frontEntity;
    System::SharedPtr<Monocle::Image> backSprite;
    System::SharedPtr<Monocle::Image> frontRightSprite;
    System::SharedPtr<Monocle::Image> frontLeftSprite;
    System::SharedPtr<Monocle::Sprite> noise;
    System::SharedPtr<Monocle::Sprite> neon;
    System::SharedPtr<Solid> frontWall;
    float insideEase;
    float cameraEase;
    bool playerInside;
    bool inCutscene;
    System::SharedPtr<Monocle::Coroutine> routine;
    System::SharedPtr<WaveDashPresentation> presentation;
    float interactStartZoom;
    System::SharedPtr<FMOD::Studio::EventInstance> snapshot;
    System::SharedPtr<FMOD::Studio::EventInstance> usingSfx;
    System::SharedPtr<SoundSource> signSfx;
    System::SharedPtr<TalkComponent> talk;
    
    void OnInteract(System::SharedPtr<Player> player);
    System::SharedPtr<System::Collections::IEnumerator> InteractRoutine(System::SharedPtr<Player> player);
    void SkipInteraction(System::SharedPtr<Level> level);
    void Dispose();
    
};

} // namespace Celeste


