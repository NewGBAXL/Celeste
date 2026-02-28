#pragma once

#include <system/shared_ptr.h>

#include "Monocle/Renderer.h"

namespace Monocle
{
class Camera;
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000311 RID: 785
class GameplayRenderer : public Monocle::Renderer
{
    typedef GameplayRenderer ThisType;
    typedef Monocle::Renderer BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::SharedPtr<Monocle::Camera> Camera;
    
    GameplayRenderer();
    
    static void Begin();
    void Render(System::SharedPtr<Monocle::Scene> scene) override;
    static void End();
    
protected:

    virtual ~GameplayRenderer();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static System::SharedPtr<GameplayRenderer> instance;
    
};

} // namespace Celeste


