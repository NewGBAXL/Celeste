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

// Token: 0x020002A1 RID: 673
class MainMenuClimb : public MenuButton
{
    typedef MainMenuClimb ThisType;
    typedef MenuButton BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    float get_ButtonHeight() override;
    
    MainMenuClimb(System::SharedPtr<Oui> oui, Microsoft::Xna::Framework::Vector2 targetPosition, Microsoft::Xna::Framework::Vector2 tweenFrom, System::Action<> onConfirm);
    
    void OnSelect() override;
    void Confirm() override;
    void Render() override;
    
protected:

    virtual ~MainMenuClimb();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const float MaxLabelWidth;
    static const float BaseLabelScale;
    System::String label;
    System::SharedPtr<Monocle::MTexture> icon;
    float labelScale;
    System::SharedPtr<Monocle::Wiggler> bounceWiggler;
    System::SharedPtr<Monocle::Wiggler> rotateWiggler;
    System::SharedPtr<Monocle::Wiggler> bigBounceWiggler;
    bool confirmed;
    
};

} // namespace Celeste


