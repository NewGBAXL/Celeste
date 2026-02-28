#pragma once

#include <system/string.h>
#include <system/func.h>
#include <system/action.h>
#include <cstdint>

#include "Monocle/Entity.h"

namespace Monocle
{
class Entity;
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
template <typename ...> class Tuple;
} // namespace System

namespace Monocle {

// Token: 0x02000124 RID: 292
class CheatListener : public Entity
{
    typedef CheatListener ThisType;
    typedef Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::String CurrentInput;
    bool Logging;
    
    CheatListener();
    
    void Update() override;
    void AddCheat(System::String code, System::Action<> onEntered = nullptr);
    void AddInput(char16_t id, System::Func<bool> checker);
    
protected:

    virtual ~CheatListener();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<System::Tuple<char16_t, System::Func<bool>>>>> inputs;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<System::Tuple<System::String, System::Action<>>>>> cheats;
    int32_t maxInput;
    
};

} // namespace Monocle


