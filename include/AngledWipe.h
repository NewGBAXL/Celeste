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

// Token: 0x0200023D RID: 573
class AngledWipe : public ScreenWipe
{
    typedef AngledWipe ThisType;
    typedef ScreenWipe BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    AngledWipe(System::SharedPtr<Monocle::Scene> scene, bool wipeIn, System::Action<> onComplete = nullptr);
    
    void Render(System::SharedPtr<Monocle::Scene> scene) override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const int32_t rows;
    static const float angleSize;
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> vertexBuffer;
    
};

} // namespace Celeste


