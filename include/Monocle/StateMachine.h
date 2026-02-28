#pragma once

#include <system/func.h>
#include <system/collections/ienumerator_ng.h>

#include "Monocle/Component.h"

namespace Monocle
{
class Component;
class Coroutine;
class Entity;
class Scene;
} // namespace Monocle

namespace Monocle {

// Token: 0x02000102 RID: 258
class StateMachine : public Component
{
    typedef StateMachine ThisType;
    typedef Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    int32_t get_PreviousState();
    int32_t get_State();
    void set_State(int32_t value);
    
    bool ChangedStates;
    bool Log;
    bool Locked;
    
    StateMachine(int32_t maxStates = 10);
    
    void Added(System::SharedPtr<Monocle::Entity> entity) override;
    void EntityAdded(System::SharedPtr<Monocle::Scene> scene) override;
    void ForceState(int32_t toState);
    void SetCallbacks(int32_t state, System::Func<int32_t> onUpdate, System::Func<System::SharedPtr<System::Collections::IEnumerator>> coroutine = nullptr, System::Action<> begin = nullptr, System::Action<> end = nullptr);
    void ReflectState(System::SharedPtr<Monocle::Entity> from, int32_t index, System::String name);
    void Update() override;
    
    static int32_t to_Int32(System::SharedPtr<StateMachine> s);
    
    void LogAllStates();
    void LogState(int32_t index);
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    int32_t pr_PreviousState;
    
    void set_PreviousState(int32_t value);
    
    int32_t state;
    System::ArrayPtr<System::Action<>> begins;
    System::ArrayPtr<System::Func<int32_t>> updates;
    System::ArrayPtr<System::Action<>> ends;
    System::ArrayPtr<System::Func<System::SharedPtr<System::Collections::IEnumerator>>> coroutines;
    System::SharedPtr<Coroutine> currentCoroutine;
    
};

} // namespace Monocle


