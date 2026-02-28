#pragma once

#include <system/string.h>
#include <system/action.h>

#include "MenuButton.h"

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
class Vector2;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class MTexture;
class Wiggler;
} // namespace Monocle

namespace Celeste {

// Token: 0x0200029F RID: 671
class MainMenuSmallButton : public MenuButton
{
    typedef MainMenuSmallButton ThisType;
    typedef MenuButton BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    float get_ButtonHeight() override;
    
    MainMenuSmallButton(System::String labelName, System::String iconName, System::SharedPtr<Oui> oui, Microsoft::Xna::Framework::Vector2 targetPosition, Microsoft::Xna::Framework::Vector2 tweenFrom, System::Action<> onConfirm);
    
    void Update() override;
    void Render() override;
    void OnSelect() override;
    
protected:

    virtual ~MainMenuSmallButton();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const float IconWidth;
    static const float IconSpacing;
    static const float MaxLabelWidth;
    System::SharedPtr<Monocle::MTexture> icon;
    System::String label;
    float labelScale;
    System::SharedPtr<Monocle::Wiggler> wiggler;
    float ease;
    
};

} // namespace Celeste


