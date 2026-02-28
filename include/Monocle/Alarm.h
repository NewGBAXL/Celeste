#pragma once

#include <system/shared_ptr.h>
#include <system/action.h>

#include "Monocle/Component.h"

namespace Monocle
{
class Component;
class Entity;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class Stack;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Monocle {

// Token: 0x020000FB RID: 251
class Alarm : public Component
{
    typedef Alarm ThisType;
    typedef Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    enum class AlarmMode
    {
        Persist,
        Oneshot,
        Looping
    };
    
    
public:

    Alarm::AlarmMode get_Mode();
    float get_Duration();
    float get_TimeLeft();
    
    System::Action<> OnComplete;
    
    static System::SharedPtr<Alarm> Create(Alarm::AlarmMode mode, System::Action<> onComplete, float duration = 1.f, bool start = false);
    static System::SharedPtr<Alarm> Set(System::SharedPtr<Monocle::Entity> entity, float duration, System::Action<> onComplete, Alarm::AlarmMode alarmMode = Monocle::Alarm::AlarmMode::Oneshot);
    void Update() override;
    void Removed(System::SharedPtr<Monocle::Entity> entity) override;
    void Start();
    void Start(float duration);
    void Stop();
    
protected:

    virtual ~Alarm();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    Alarm::AlarmMode pr_Mode;
    
    void set_Mode(Alarm::AlarmMode value);
    
    float pr_Duration;
    
    void set_Duration(float value);
    
    float pr_TimeLeft;
    
    void set_TimeLeft(float value);
    
    static System::SharedPtr<System::Collections::Generic::Stack<System::SharedPtr<Alarm>>> cached;
    
    Alarm();
    
    MEMBER_FUNCTION_MAKE_OBJECT_DECLARATION(Alarm, CODEPORTING_ARGS());
    void Init(Alarm::AlarmMode mode, System::Action<> onComplete, float duration = 1.f, bool start = false);
    
};

} // namespace Monocle


