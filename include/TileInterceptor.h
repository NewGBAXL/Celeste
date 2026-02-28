#pragma once

#include <system/shared_ptr.h>
#include <system/details/lambda_capture_holder.h>

#include "Monocle/MTexture.h"
#include "Monocle/Component.h"

namespace Monocle
{
class Component;
class Scene;
class TileGrid;
} // namespace Monocle

namespace Celeste {

// Token: 0x020002BD RID: 701
class TileInterceptor : public Monocle::Component
{
    typedef TileInterceptor ThisType;
    typedef Monocle::Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::Action<System::SharedPtr<Monocle::MTexture>, Microsoft::Xna::Framework::Vector2, Microsoft::Xna::Framework::Point> Intercepter;
    bool HighPriority;
    
    TileInterceptor(System::Action<System::SharedPtr<Monocle::MTexture>, Microsoft::Xna::Framework::Vector2, Microsoft::Xna::Framework::Point> intercepter, bool highPriority);
    TileInterceptor(System::SharedPtr<Monocle::TileGrid> applyToGrid, bool highPriority);
    
    static bool TileCheck(System::SharedPtr<Monocle::Scene> scene, System::SharedPtr<Monocle::MTexture> tile, Microsoft::Xna::Framework::Vector2 at);
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Celeste


