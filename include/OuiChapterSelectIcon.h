#pragma once

#include <system/object.h>

#include "Monocle/Tween.h"
#include "Monocle/Entity.h"

namespace Monocle
{
class Entity;
class MTexture;
class Wiggler;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000298 RID: 664
class OuiChapterSelectIcon : public Monocle::Entity
{
    typedef OuiChapterSelectIcon ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    Microsoft::Xna::Framework::Vector2 get_IdlePosition();
    Microsoft::Xna::Framework::Vector2 get_HiddenPosition();
    
    static const float IdleSize;
    static const float HoverSize;
    static const float HoverSpacing;
    static const float IdleY;
    static const float HoverY;
    static const float Spacing;
    int32_t Area;
    bool New;
    Microsoft::Xna::Framework::Vector2 Scale;
    float Rotation;
    float sizeEase;
    bool AssistModeUnlockable;
    bool HideIcon;
    
    void _anonymous_method_0(System::SharedPtr<OuiChapterSelectIcon> self, float f);
    
    OuiChapterSelectIcon(int32_t area, System::SharedPtr<Monocle::MTexture> front, System::SharedPtr<Monocle::MTexture> back);
    
    void Hovered(int32_t dir);
    void Select();
    void SnapToSelected();
    void Unselect();
    void Hide();
    void Show();
    void AssistModeUnlock(System::Action<> onComplete);
    void HighlightUnlock(System::Action<> onComplete);
    void _anonymous_method_1(System::SharedPtr<OuiChapterSelectIcon> self, System::SharedPtr<Monocle::Tween> t);
    void Update() override;
    void Render() override;
    
protected:

    virtual ~OuiChapterSelectIcon();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Monocle::Wiggler> newWiggle;
    bool hidden;
    bool selected;
    System::SharedPtr<Monocle::Tween> tween;
    System::SharedPtr<Monocle::Wiggler> wiggler;
    bool wiggleLeft;
    int32_t rotateDir;
    Microsoft::Xna::Framework::Vector2 shake;
    float spotlightAlpha;
    float spotlightRadius;
    System::SharedPtr<Monocle::MTexture> front;
    System::SharedPtr<Monocle::MTexture> back;
    
    System::SharedPtr<System::Collections::IEnumerator> AssistModeUnlockRoutine(System::Action<> onComplete);
    System::SharedPtr<System::Collections::IEnumerator> HighlightUnlockRoutine(System::Action<> onComplete);
    void StartTween(float duration, System::Action<System::SharedPtr<Monocle::Tween>> callback);
    void StopTween();
    void SetSelectedPercent(Microsoft::Xna::Framework::Vector2 from, float p);
    
};

} // namespace Celeste


