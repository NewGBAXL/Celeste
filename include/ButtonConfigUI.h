#pragma once

#include <system/string.h>
#include <system/enum_helpers.h>

#include "TextMenu.h"

namespace Celeste
{
class TextMenu;
} // namespace Celeste
namespace Microsoft
{
namespace Xna
{
namespace Framework
{
namespace Input
{
enum class Buttons;
} // namespace Input
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Binding;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class List;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x020001FC RID: 508
class ButtonConfigUI : public TextMenu
{
    typedef ButtonConfigUI ThisType;
    typedef TextMenu BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static System::String StadiaControllerDisclaimer;
    
    void _anonymous_method_0(System::SharedPtr<ButtonConfigUI> self);
    void _anonymous_method_1(System::SharedPtr<ButtonConfigUI> self);
    
    ButtonConfigUI();
    
    void Update() override;
    void Render() override;
    
protected:

    virtual ~ButtonConfigUI();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool remapping;
    float remappingEase;
    System::SharedPtr<Monocle::Binding> remappingBinding;
    System::String remappingText;
    float inputDelay;
    float timeout;
    bool closing;
    float closingDelay;
    bool waitingForController;
    bool resetHeld;
    float resetTime;
    float resetDelay;
    System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Input::Buttons>> all;
    
    void AddMap(System::String label, System::SharedPtr<Monocle::Binding> binding);
    void Remap(System::SharedPtr<Monocle::Binding> binding);
    void AddRemap(Microsoft::Xna::Framework::Input::Buttons btn);
    void Clear(System::SharedPtr<Monocle::Binding> binding);
    
};

} // namespace Celeste


