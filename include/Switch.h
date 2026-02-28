#pragma once

#include "Monocle/Component.h"

namespace Celeste
{
class Level;
} // namespace Celeste
namespace Monocle
{
class Component;
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x0200033C RID: 828
class Switch : public Monocle::Component
{
    typedef Switch ThisType;
    typedef Monocle::Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    bool get_Activated();
    bool get_Finished();
    
    bool GroundReset;
    System::Action<> OnActivate;
    System::Action<> OnDeactivate;
    System::Action<> OnFinish;
    System::Action<> OnStartFinished;
    
    Switch(bool groundReset);
    
    void EntityAdded(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    bool Activate();
    void Deactivate();
    void Finish();
    void StartFinished();
    static bool Check(System::SharedPtr<Monocle::Scene> scene);
    static bool CheckLevelFlag(System::SharedPtr<Level> level);
    static void SetLevelFlag(System::SharedPtr<Level> level);
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool pr_Activated;
    
    void set_Activated(bool value);
    
    bool pr_Finished;
    
    void set_Finished(bool value);
    
    static bool FinishedCheck(System::SharedPtr<Level> level);
    
};

} // namespace Celeste


