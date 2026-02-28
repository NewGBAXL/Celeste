#pragma once

#include <system/func.h>
#include <system/collections/ienumerator_ng.h>

#include "Monocle/Entity.h"
#include "FancyText.h"

namespace Celeste
{
class Language;
class SoundSource;
} // namespace Celeste
namespace Monocle
{
class Coroutine;
class Entity;
class MTexture;
class PixelFont;
class Scene;
class Sprite;
class Wiggler;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename, typename> class Dictionary;
template <typename> class List;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x020002EB RID: 747
class Textbox : public Monocle::Entity
{
    typedef Textbox ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    bool get_Opened();
    int32_t get_Page();
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<FancyText::Node>>> get_Nodes();
    void set_UseRawDeltaTime(bool value);
    int32_t get_Start();
    System::String get_PortraitName();
    System::String get_PortraitAnimation();
    
    Microsoft::Xna::Framework::Vector2 RenderOffset;
    
    Textbox(System::String dialog, const System::ArrayPtr<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>& events);
    Textbox(System::String dialog, System::SharedPtr<Language> language, const System::ArrayPtr<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>& events);
    
    void SetStart(int32_t value);
    bool SkipToPage(int32_t page);
    void Close();
    void Update() override;
    void Render() override;
    int32_t PortraitSide(System::SharedPtr<FancyText::Portrait> portrait);
    void Removed(System::SharedPtr<Monocle::Scene> scene) override;
    void SceneEnd(System::SharedPtr<Monocle::Scene> scene) override;
    static System::SharedPtr<System::Collections::IEnumerator> Say(System::String dialog, const System::ArrayPtr<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>& events);
    static System::SharedPtr<System::Collections::IEnumerator> SayWhileFrozen(System::String dialog, const System::ArrayPtr<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>& events);
    
protected:

    virtual ~Textbox();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool pr_Opened;
    
    void set_Opened(bool value);
    
    int32_t pr_Page;
    
    void set_Page(int32_t value);
    
    int32_t pr_Start;
    
    void set_Start(int32_t value);
    
    System::SharedPtr<Monocle::MTexture> textbox;
    System::SharedPtr<Monocle::MTexture> textboxOverlay;
    static const int32_t textboxInnerWidth;
    static const int32_t textboxInnerHeight;
    static const float portraitPadding;
    static const float tweenDuration;
    static const float switchToIdleAnimationDelay;
    float innerTextPadding;
    float maxLineWidthNoPortrait;
    float maxLineWidth;
    int32_t linesPerPage;
    static const int32_t stopVoiceCharactersEarly;
    float ease;
    System::SharedPtr<FancyText::Text> text;
    System::ArrayPtr<System::Func<System::SharedPtr<System::Collections::IEnumerator>>> events;
    System::SharedPtr<Monocle::Coroutine> runRoutine;
    System::SharedPtr<Monocle::Coroutine> skipRoutine;
    System::SharedPtr<Monocle::PixelFont> font;
    float lineHeight;
    FancyText::Anchors anchor;
    System::SharedPtr<FancyText::Portrait> portrait;
    int32_t index;
    bool waitingForInput;
    bool disableInput;
    int32_t shakeSeed;
    float timer;
    float gradientFade;
    bool isInTrigger;
    bool canSkip;
    bool easingClose;
    bool easingOpen;
    bool autoPressContinue;
    char16_t lastChar;
    System::SharedPtr<Monocle::Sprite> portraitSprite;
    bool portraitExists;
    bool portraitIdling;
    float portraitScale;
    System::SharedPtr<Monocle::Wiggler> portraitWiggle;
    System::SharedPtr<Monocle::Sprite> portraitGlitchy;
    bool isPortraitGlitchy;
    System::SharedPtr<System::Collections::Generic::Dictionary<System::String, System::SharedPtr<SoundSource>>> talkers;
    System::SharedPtr<SoundSource> activeTalker;
    System::SharedPtr<SoundSource> phonestatic;
    
    System::SharedPtr<System::Collections::IEnumerator> RunRoutine();
    void PlayIdleAnimation();
    void StopTalker();
    void PlayTalkAnimation();
    void StartTalker();
    System::SharedPtr<System::Collections::IEnumerator> EaseOpen();
    System::SharedPtr<System::Collections::IEnumerator> EaseClose(bool final);
    System::SharedPtr<System::Collections::IEnumerator> SkipDialog();
    bool ContinuePressed();
    
};

} // namespace Celeste


