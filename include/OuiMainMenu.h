#pragma once

#include <system/object.h>

#include "Overworld.h"
#include "Oui.h"
#include "Monocle/Tween.h"

namespace Celeste
{
class MainMenuClimb;
class MenuButton;
class Oui;
class Overworld;
} // namespace Celeste
namespace Monocle
{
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

// Token: 0x020002FE RID: 766
class OuiMainMenu : public Oui
{
    typedef OuiMainMenu ThisType;
    typedef Oui BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    Microsoft::Xna::Framework::Color get_SelectionColor();
    
    OuiMainMenu();
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void CreateButtons();
    void Removed(System::SharedPtr<Monocle::Scene> scene) override;
    bool IsStart(System::SharedPtr<Celeste::Overworld> overworld, Celeste::Overworld::StartMode start) override;
    System::SharedPtr<System::Collections::IEnumerator> Enter(System::SharedPtr<Oui> from) override;
    void _anonymous_method_0(System::SharedPtr<OuiMainMenu> self, System::SharedPtr<Monocle::Tween> t);
    System::SharedPtr<System::Collections::IEnumerator> Leave(System::SharedPtr<Oui> next) override;
    void Update() override;
    void Render() override;
    void _anonymous_method_1(System::SharedPtr<OuiMainMenu> self);
    static void _anonymous_method_2();
    
protected:

    virtual ~OuiMainMenu();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static Microsoft::Xna::Framework::Vector2 TargetPosition;
    static Microsoft::Xna::Framework::Vector2 TweenFrom;
    static Microsoft::Xna::Framework::Color UnselectedColor;
    static Microsoft::Xna::Framework::Color SelectedColorA;
    static Microsoft::Xna::Framework::Color SelectedColorB;
    static const float IconWidth;
    static const float IconSpacing;
    float ease;
    System::SharedPtr<MainMenuClimb> climbButton;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<MenuButton>>> buttons;
    bool startOnOptions;
    bool mountainStartFront;
    
    System::SharedPtr<System::Collections::IEnumerator> SlideClimbOutLate();
    void OnDebug();
    void OnBegin();
    void OnPico8();
    void OnOptions();
    void OnCredits();
    void OnExit();
    
};

} // namespace Celeste


