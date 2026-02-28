#pragma once

#include <system/array.h>
#include <system/action.h>

#include "ScreenWipe.h"

namespace Monocle
{
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x020002F3 RID: 755
class CurtainWipe : public ScreenWipe
{
    typedef CurtainWipe ThisType;
    typedef ScreenWipe BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    CurtainWipe(System::SharedPtr<Monocle::Scene> scene, bool wipeIn, System::Action<> onComplete = nullptr);
    
    void Render(System::SharedPtr<Monocle::Scene> scene) override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> vertexBufferLeft;
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> vertexBufferRight;
    
};

} // namespace Celeste


