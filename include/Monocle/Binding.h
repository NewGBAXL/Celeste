#pragma once

#include <system/enum_helpers.h>
#include <system/array.h>
#include <cstdint>

namespace Microsoft
{
namespace Xna
{
namespace Framework
{
namespace Input
{
enum class Buttons;
enum class Keys;
} // namespace Input
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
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

namespace Monocle {

// Token: 0x020000E7 RID: 231
class Binding : public System::Object
{
    typedef Binding ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    bool get_HasInput();
    
    System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Input::Keys>> Keyboard;
    System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Input::Buttons>> Controller;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Binding>>> ExclusiveFrom;
    
    bool Add(const System::ArrayPtr<Microsoft::Xna::Framework::Input::Keys>& keys);
    bool Add(const System::ArrayPtr<Microsoft::Xna::Framework::Input::Buttons>& buttons);
    bool Needs(Microsoft::Xna::Framework::Input::Buttons button);
    bool Needs(Microsoft::Xna::Framework::Input::Keys key);
    bool IsExclusive(Microsoft::Xna::Framework::Input::Buttons button);
    bool IsExclusive(Microsoft::Xna::Framework::Input::Keys key);
    bool ClearKeyboard();
    bool ClearGamepad();
    float Axis(int32_t gamepadIndex, float threshold);
    bool Check(int32_t gamepadIndex, float threshold);
    bool Pressed(int32_t gamepadIndex, float threshold);
    bool Released(int32_t gamepadIndex, float threshold);
    static void SetExclusive(const System::ArrayPtr<System::SharedPtr<Binding>>& list);
    
    Binding();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Monocle


