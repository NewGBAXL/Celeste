#pragma once

#include <system/shared_ptr.h>

#include "Monocle/Scene.h"

namespace Monocle
{
class Coroutine;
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

// Token: 0x02000303 RID: 771
class TestWipes : public Monocle::Scene
{
    typedef TestWipes ThisType;
    typedef Monocle::Scene BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    TestWipes();
    
    void Update() override;
    void Render() override;
    
protected:

    virtual ~TestWipes();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Monocle::Coroutine> coroutine;
    Microsoft::Xna::Framework::Color lastColor;
    
    System::SharedPtr<System::Collections::IEnumerator> routine();
    
};

} // namespace Celeste


