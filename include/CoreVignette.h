#pragma once

#include <system/object.h>
#include <cstdint>

#include "Monocle/Scene.h"
#include "FancyText.h"

namespace Celeste
{
class FancyText;
class HiresSnow;
class HudRenderer;
class Session;
class TextMenu;
} // namespace Celeste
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

// Token: 0x0200024B RID: 587
class CoreVignette : public Monocle::Scene
{
    typedef CoreVignette ThisType;
    typedef Monocle::Scene BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    bool get_CanPause();
    
    CoreVignette(System::SharedPtr<Session> session, System::SharedPtr<HiresSnow> snow = nullptr);
    
    void Update() override;
    void OpenMenu();
    void _anonymous_method_0(System::SharedPtr<CoreVignette> self);
    void _anonymous_method_1(System::SharedPtr<CoreVignette> self, float f);
    void _anonymous_method_2(System::SharedPtr<CoreVignette> self, float f);
    void Render() override;
    
protected:

    virtual ~CoreVignette();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Session> session;
    System::SharedPtr<Monocle::Coroutine> textCoroutine;
    System::SharedPtr<FancyText::Text> text;
    int32_t textStart;
    float textAlpha;
    System::SharedPtr<HiresSnow> snow;
    System::SharedPtr<HudRenderer> hud;
    System::SharedPtr<TextMenu> menu;
    float fade;
    float pauseFade;
    bool started;
    bool exiting;
    
    System::SharedPtr<System::Collections::IEnumerator> TextSequence();
    void CloseMenu();
    void StartGame();
    void ReturnToMap();
    
};

} // namespace Celeste


