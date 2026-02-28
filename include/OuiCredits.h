#pragma once

#include <system/shared_ptr.h>

#include "Oui.h"

namespace Celeste
{
class Credits;
class Oui;
} // namespace Celeste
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

// Token: 0x020002A2 RID: 674
class OuiCredits : public Oui
{
    typedef OuiCredits ThisType;
    typedef Oui BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    System::SharedPtr<System::Collections::IEnumerator> Enter(System::SharedPtr<Oui> from) override;
    System::SharedPtr<System::Collections::IEnumerator> Leave(System::SharedPtr<Oui> next) override;
    void Update() override;
    void Render() override;
    
    OuiCredits();
    
protected:

    virtual ~OuiCredits();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    Microsoft::Xna::Framework::Vector2 onScreen;
    Microsoft::Xna::Framework::Vector2 offScreen;
    System::SharedPtr<Credits> credits;
    float vignetteAlpha;
    
};

} // namespace Celeste


