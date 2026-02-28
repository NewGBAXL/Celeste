#pragma once

#include <system/string.h>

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
enum class Keys;
} // namespace Input
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Binding;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000234 RID: 564
class KeyboardConfigUI : public TextMenu
{
    typedef KeyboardConfigUI ThisType;
    typedef TextMenu BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    void _anonymous_method_0(System::SharedPtr<KeyboardConfigUI> self);
    void _anonymous_method_1(System::SharedPtr<KeyboardConfigUI> self);
    
    KeyboardConfigUI();
    
    void Update() override;
    void Render() override;
    
protected:

    virtual ~KeyboardConfigUI();
    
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
    bool resetHeld;
    float resetTime;
    float resetDelay;
    
    void AddMap(System::String label, System::SharedPtr<Monocle::Binding> binding);
    void Remap(System::SharedPtr<Monocle::Binding> binding);
    void AddRemap(Microsoft::Xna::Framework::Input::Keys key);
    void Clear(System::SharedPtr<Monocle::Binding> binding);
    
};

} // namespace Celeste


