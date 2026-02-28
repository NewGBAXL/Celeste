#pragma once

#include <system/string.h>

#include "Monocle/Scene.h"
#include "FancyText.h"

namespace Celeste
{
class HiresSnow;
class HudRenderer;
class Session;
class TextMenu;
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
class Coroutine;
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

// Token: 0x020002A3 RID: 675
class IntroVignette : public Monocle::Scene
{
    typedef IntroVignette ThisType;
    typedef Monocle::Scene BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    bool get_CanPause();
    
    IntroVignette(System::SharedPtr<Session> session, System::SharedPtr<HiresSnow> snow = nullptr);
    
    void Update() override;
    void OpenMenu();
    void _anonymous_method_0(System::SharedPtr<IntroVignette> self);
    void _anonymous_method_1(System::SharedPtr<IntroVignette> self, float f);
    void _anonymous_method_2(System::SharedPtr<IntroVignette> self, float f);
    void End() override;
    void Render() override;
    
protected:

    virtual ~IntroVignette();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const float SFXDuration;
    System::SharedPtr<Session> session;
    bool started;
    float timer;
    System::String areaMusic;
    float fade;
    System::SharedPtr<FMOD::Studio::EventInstance> sfx;
    System::SharedPtr<TextMenu> menu;
    float pauseFade;
    System::SharedPtr<HudRenderer> hud;
    bool exiting;
    System::SharedPtr<Monocle::Coroutine> textCoroutine;
    System::SharedPtr<FancyText::Text> text;
    int32_t textStart;
    float textAlpha;
    System::SharedPtr<HiresSnow> snow;
    
    System::SharedPtr<System::Collections::IEnumerator> TextSequence();
    void CloseMenu();
    void StartGame();
    void ReturnToMap();
    void StopSfx();
    
};

} // namespace Celeste


