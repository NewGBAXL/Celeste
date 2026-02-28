#pragma once

#include <system/shared_ptr.h>

#include "Monocle/Ease.h"
#include "Monocle/Component.h"

namespace Microsoft
{
namespace Xna
{
namespace Framework
{
class Vector2;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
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
template <typename> class List;
} // namespace Generic
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Monocle {

// Token: 0x02000103 RID: 259
class Tween : public Component
{
    typedef Tween ThisType;
    typedef Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    enum class TweenMode
    {
        Persist,
        Oneshot,
        Looping,
        YoyoOneshot,
        YoyoLooping
    };
    
    
public:

    Tween::TweenMode get_Mode();
    float get_Duration();
    float get_TimeLeft();
    float get_Percent();
    float get_Eased();
    bool get_Reverse();
    float get_Inverted();
    
    Monocle::Ease::Easer Easer;
    System::Action<System::SharedPtr<Tween>> OnUpdate;
    System::Action<System::SharedPtr<Tween>> OnComplete;
    System::Action<System::SharedPtr<Tween>> OnStart;
    bool UseRawDeltaTime;
    
    static System::SharedPtr<Tween> Create(Tween::TweenMode mode, Monocle::Ease::Easer easer = nullptr, float duration = 1.f, bool start = false);
    static System::SharedPtr<Tween> Set(System::SharedPtr<Monocle::Entity> entity, Tween::TweenMode tweenMode, float duration, Monocle::Ease::Easer easer, System::Action<System::SharedPtr<Tween>> onUpdate, System::Action<System::SharedPtr<Tween>> onComplete = nullptr);
    static System::SharedPtr<Tween> Position(System::SharedPtr<Monocle::Entity> entity, Microsoft::Xna::Framework::Vector2 targetPosition, float duration, Monocle::Ease::Easer easer, Tween::TweenMode tweenMode = Monocle::Tween::TweenMode::Oneshot);
    void Removed(System::SharedPtr<Monocle::Entity> entity) override;
    void Update() override;
    void Start();
    void Start(bool reverse);
    void Start(float duration, bool reverse = false);
    void Stop();
    void Reset();
    System::SharedPtr<System::Collections::IEnumerator> Wait();
    
protected:

    virtual ~Tween();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    Tween::TweenMode pr_Mode;
    
    void set_Mode(Tween::TweenMode value);
    
    float pr_Duration;
    
    void set_Duration(float value);
    
    float pr_TimeLeft;
    
    void set_TimeLeft(float value);
    
    float pr_Percent;
    
    void set_Percent(float value);
    
    float pr_Eased;
    
    void set_Eased(float value);
    
    bool pr_Reverse;
    
    void set_Reverse(bool value);
    
    bool startedReversed;
    uint64_t cachedFrame;
    static System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Tween>>> cached;
    
    Tween();
    
    MEMBER_FUNCTION_MAKE_OBJECT_DECLARATION(Tween, CODEPORTING_ARGS());
    void Init(Tween::TweenMode mode, Monocle::Ease::Easer easer, float duration, bool start);
    
};

} // namespace Monocle


