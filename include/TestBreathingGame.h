#pragma once

#include <system/shared_ptr.h>

#include "Monocle/Scene.h"

namespace Celeste
{
class BreathingMinigame;
} // namespace Celeste
namespace Monocle
{
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000258 RID: 600
class TestBreathingGame : public Monocle::Scene
{
    typedef TestBreathingGame ThisType;
    typedef Monocle::Scene BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    TestBreathingGame();
    
    void BeforeRender() override;
    void Render() override;
    
protected:

    virtual ~TestBreathingGame();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<BreathingMinigame> game;
    
};

} // namespace Celeste


