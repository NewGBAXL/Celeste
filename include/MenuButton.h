#pragma once

#include <system/shared_ptr.h>
#include <system/action.h>

#include "Monocle/Entity.h"

namespace Celeste
{
class Oui;
} // namespace Celeste
namespace Microsoft
{
namespace Xna
{
namespace Framework
{
class Color;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Entity;
class Scene;
class Tween;
} // namespace Monocle

namespace Celeste {

// Token: 0x020002A0 RID: 672
class MenuButton : public Monocle::Entity
{
    typedef MenuButton ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    Microsoft::Xna::Framework::Color get_SelectionColor();
    bool get_Selected();
    void set_Selected(bool value);
    virtual float get_ButtonHeight() = 0;
    
    Microsoft::Xna::Framework::Vector2 TargetPosition;
    Microsoft::Xna::Framework::Vector2 TweenFrom;
    System::SharedPtr<MenuButton> LeftButton;
    System::SharedPtr<MenuButton> RightButton;
    System::SharedPtr<MenuButton> UpButton;
    System::SharedPtr<MenuButton> DownButton;
    System::Action<> OnConfirm;
    
    static System::SharedPtr<MenuButton> GetSelection(System::SharedPtr<Monocle::Scene> scene);
    static void ClearSelection(System::SharedPtr<Monocle::Scene> scene);
    
    MenuButton(System::SharedPtr<Oui> oui, Microsoft::Xna::Framework::Vector2 targetPosition, Microsoft::Xna::Framework::Vector2 tweenFrom, System::Action<> onConfirm);
    
    void Update() override;
    void TweenIn(float time);
    void TweenOut(float time);
    virtual void OnSelect();
    virtual void OnDeselect();
    virtual void Confirm();
    virtual void StartSelected();
    
protected:

    virtual ~MenuButton();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool canAcceptInput;
    System::SharedPtr<Oui> oui;
    bool selected;
    System::SharedPtr<Monocle::Tween> tween;
    
};

} // namespace Celeste


