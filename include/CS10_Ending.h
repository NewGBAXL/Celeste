#pragma once

#include <system/string.h>
#include <cstdint>

#include "Monocle/Ease.h"
#include "CutsceneEntity.h"

namespace Celeste
{
class Level;
class Player;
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
class Atlas;
class Coroutine;
class Image;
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
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x0200015F RID: 351
class CS10_Ending : public CutsceneEntity
{
    typedef CS10_Ending ThisType;
    typedef CutsceneEntity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    void _anonymous_method_0(System::SharedPtr<CS10_Ending> self);
    
    CS10_Ending(System::SharedPtr<Player> player);
    
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    void OnBegin(System::SharedPtr<Celeste::Level> level) override;
    static void _anonymous_method_1();
    void OnEnd(System::SharedPtr<Celeste::Level> level) override;
    void Update() override;
    void Render() override;
    
protected:

    virtual ~CS10_Ending();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const int32_t FPS;
    static const float DELAY;
    System::SharedPtr<Monocle::Atlas> Atlas;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::MTexture>>> Frames;
    int32_t frame;
    float fade;
    float zoom;
    float computerFade;
    System::SharedPtr<Monocle::Coroutine> talkingLoop;
    Microsoft::Xna::Framework::Vector2 center;
    System::SharedPtr<Monocle::Coroutine> cutscene;
    Microsoft::Xna::Framework::Color fadeColor;
    System::SharedPtr<Monocle::Image> attachment;
    System::SharedPtr<Monocle::Image> cursor;
    System::SharedPtr<Monocle::Image> ok;
    System::SharedPtr<Monocle::Image> picture;
    static const float PictureIdleScale;
    float speedrunTimerEase;
    System::String speedrunTimerChapterString;
    System::String speedrunTimerFileString;
    System::String chapterSpeedrunText;
    System::String version;
    bool showTimer;
    System::SharedPtr<FMOD::Studio::EventInstance> endAmbience;
    System::SharedPtr<FMOD::Studio::EventInstance> cinIntro;
    bool counting;
    float timer;
    
    System::SharedPtr<System::Collections::IEnumerator> Cutscene(System::SharedPtr<Celeste::Level> level);
    System::SharedPtr<System::Collections::IEnumerator> ShowPicture();
    System::SharedPtr<System::Collections::IEnumerator> EndingRoutine();
    System::SharedPtr<System::Collections::Generic::List<int32_t>> GetFrameData(System::String data);
    System::SharedPtr<System::Collections::IEnumerator> Zoom(float from, float to, float duration, Monocle::Ease::Easer ease = nullptr);
    System::SharedPtr<System::Collections::IEnumerator> Play(System::String data);
    System::SharedPtr<System::Collections::IEnumerator> Play(System::SharedPtr<System::Collections::Generic::List<int32_t>> frames);
    System::SharedPtr<System::Collections::IEnumerator> Loop(System::String data, float duration = -1.f);
    System::SharedPtr<System::Collections::IEnumerator> Fade(float from, float to, float duration, float delay = 0.f);
    
};

} // namespace Celeste


