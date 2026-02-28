#pragma once

#include "Trigger.h"

namespace Celeste
{
class EntityData;
class Player;
} // namespace Celeste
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

// Token: 0x020001E8 RID: 488
class MoonGlitchBackgroundTrigger : public Trigger
{
    typedef MoonGlitchBackgroundTrigger ThisType;
    typedef Trigger BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    enum class Duration
    {
        Short,
        Medium,
        Long
    };
    
    
public:

    MoonGlitchBackgroundTrigger(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void OnEnter(System::SharedPtr<Player> player) override;
    void Invoke();
    static System::SharedPtr<System::Collections::IEnumerator> GlitchRoutine(float duration, bool stayOn);
    void Removed(System::SharedPtr<Monocle::Scene> scene) override;
    
protected:

    virtual ~MoonGlitchBackgroundTrigger();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    MoonGlitchBackgroundTrigger::Duration duration;
    bool triggered;
    bool stayOn;
    bool running;
    bool doGlitch;
    
    System::SharedPtr<System::Collections::IEnumerator> InternalGlitchRoutine();
    static void Toggle(bool on);
    static void Fade(float alpha, bool max = false);
    
};

} // namespace Celeste


