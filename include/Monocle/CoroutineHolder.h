#pragma once

#include <system/object.h>
#include <cstdint>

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
template <typename> class HashSet;
template <typename> class List;
template <typename> class Stack;
} // namespace Generic
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Monocle {

// Token: 0x020000FD RID: 253
class CoroutineHolder : public Component
{
    typedef CoroutineHolder ThisType;
    typedef Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class CoroutineData : public System::Object
    {
        typedef CoroutineData ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        int32_t ID;
        System::SharedPtr<System::Collections::Generic::Stack<System::SharedPtr<System::Collections::IEnumerator>>> Data;
        
        CoroutineData(int32_t id, System::SharedPtr<System::Collections::IEnumerator> functionCall);
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    CoroutineHolder();
    
    void Update() override;
    void EndCoroutine(int32_t id);
    int32_t StartCoroutine(System::SharedPtr<System::Collections::IEnumerator> functionCall);
    static System::SharedPtr<System::Collections::IEnumerator> WaitForFrames(int32_t frames);
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<CoroutineHolder::CoroutineData>>> coroutineList;
    System::SharedPtr<System::Collections::Generic::HashSet<System::SharedPtr<CoroutineHolder::CoroutineData>>> toRemove;
    int32_t nextID;
    bool isRunning;
    
};

} // namespace Monocle


