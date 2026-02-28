#pragma once

#include <system/shared_ptr.h>

#include "Monocle/Component.h"

namespace Monocle
{
class Component;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class Stack;
} // namespace Generic
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Monocle {

// Token: 0x020000FC RID: 252
class Coroutine : public Component
{
    typedef Coroutine ThisType;
    typedef Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    bool get_Finished();
    
    bool RemoveOnComplete;
    bool UseRawDeltaTime;
    
    Coroutine(System::SharedPtr<System::Collections::IEnumerator> functionCall, bool removeOnComplete = true);
    Coroutine(bool removeOnComplete = true);
    
    void Update() override;
    void Cancel();
    void Replace(System::SharedPtr<System::Collections::IEnumerator> functionCall);
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool pr_Finished;
    
    void set_Finished(bool value);
    
    System::SharedPtr<System::Collections::Generic::Stack<System::SharedPtr<System::Collections::IEnumerator>>> enumerators;
    float waitTimer;
    bool ended;
    
};

} // namespace Monocle


