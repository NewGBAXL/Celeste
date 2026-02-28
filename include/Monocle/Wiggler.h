#pragma once

#include <system/shared_ptr.h>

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

// Token: 0x02000104 RID: 260
class Wiggler : public Component
{
    typedef Wiggler ThisType;
    typedef Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    float get_Counter();
    float get_Value();
    
    bool StartZero;
    bool UseRawDeltaTime;
    
    static System::SharedPtr<Wiggler> Create(float duration, float frequency, System::Action<float> onChange = nullptr, bool start = false, bool removeSelfOnFinish = false);
    void Removed(System::SharedPtr<Monocle::Entity> entity) override;
    void Start();
    void Start(float duration, float frequency);
    void Stop();
    void StopAndClear();
    void Update() override;
    
protected:

    virtual ~Wiggler();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    float pr_Counter;
    
    void set_Counter(float value);
    
    float pr_Value;
    
    void set_Value(float value);
    
    static System::SharedPtr<System::Collections::Generic::Stack<System::SharedPtr<Wiggler>>> cache;
    float sineCounter;
    float increment;
    float sineAdd;
    System::Action<float> onChange;
    bool removeSelfOnFinish;
    
    Wiggler();
    
    MEMBER_FUNCTION_MAKE_OBJECT_DECLARATION(Wiggler, CODEPORTING_ARGS());
    void Init(float duration, float frequency, System::Action<float> onChange, bool start, bool removeSelfOnFinish);
    
};

} // namespace Monocle


