#pragma once

#include <system/shared_ptr.h>

#include "Monocle/Entity.h"

namespace Celeste
{
class Level;
} // namespace Celeste
namespace Monocle
{
class Coroutine;
class Entity;
class Scene;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x020002E2 RID: 738
class WindController : public Monocle::Entity
{
    typedef WindController ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    enum class Patterns
    {
        None,
        Left,
        Right,
        LeftStrong,
        RightStrong,
        LeftOnOff,
        RightOnOff,
        LeftOnOffFast,
        RightOnOffFast,
        Alternating,
        LeftGemsOnly,
        RightCrazy,
        Down,
        Up,
        Space
    };
    
    
public:

    WindController(WindController::Patterns pattern);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void SetStartPattern();
    void SetPattern(WindController::Patterns pattern);
    void SnapWind();
    void Update() override;
    
protected:

    virtual ~WindController();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const float Weak;
    static const float Strong;
    static const float Crazy;
    static const float Accel;
    static const float Down;
    static const float Up;
    static const float Space;
    System::SharedPtr<Level> level;
    WindController::Patterns pattern;
    Microsoft::Xna::Framework::Vector2 targetSpeed;
    System::SharedPtr<Monocle::Coroutine> coroutine;
    WindController::Patterns startPattern;
    bool everSetPattern;
    
    void SetAmbienceStrength(bool strong);
    System::SharedPtr<System::Collections::IEnumerator> AlternatingSequence();
    System::SharedPtr<System::Collections::IEnumerator> RightOnOffSequence();
    System::SharedPtr<System::Collections::IEnumerator> LeftOnOffSequence();
    System::SharedPtr<System::Collections::IEnumerator> RightOnOffFastSequence();
    System::SharedPtr<System::Collections::IEnumerator> LeftOnOffFastSequence();
    
};

} // namespace Celeste


