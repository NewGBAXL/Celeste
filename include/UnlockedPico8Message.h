#pragma once

#include "Monocle/Entity.h"

namespace Monocle
{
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

// Token: 0x020001FF RID: 511
class UnlockedPico8Message : public Monocle::Entity
{
    typedef UnlockedPico8Message ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    UnlockedPico8Message(System::Action<> callback = nullptr);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void Render() override;
    
protected:

    virtual ~UnlockedPico8Message();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    float alpha;
    System::String text;
    bool waitForKeyPress;
    float timer;
    System::Action<> callback;
    
    System::SharedPtr<System::Collections::IEnumerator> Routine();
    
};

} // namespace Celeste


