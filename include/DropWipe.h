#pragma once

#include <system/array.h>
#include <system/action.h>
#include <cstdint>

#include "ScreenWipe.h"

namespace Monocle
{
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x0200023E RID: 574
class DropWipe : public ScreenWipe
{
    typedef DropWipe ThisType;
    typedef ScreenWipe BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    DropWipe(System::SharedPtr<Monocle::Scene> scene, bool wipeIn, System::Action<> onComplete = nullptr);
    
    void Render(System::SharedPtr<Monocle::Scene> scene) override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const int32_t columns;
    System::ArrayPtr<float> meetings;
    Microsoft::Xna::Framework::Color color;
    
};

} // namespace Celeste


