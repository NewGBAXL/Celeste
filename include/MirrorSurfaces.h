#pragma once

#include <system/shared_ptr.h>
#include <cstdint>

#include "Monocle/Entity.h"

namespace Microsoft
{
namespace Xna
{
namespace Framework
{
class Vector2;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Entity;
class Scene;
class VirtualRenderTarget;
} // namespace Monocle

namespace Celeste {

// Token: 0x0200022F RID: 559
class MirrorSurfaces : public Monocle::Entity
{
    typedef MirrorSurfaces ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static const int32_t MaxMirrorOffset;
    
    MirrorSurfaces();
    
    void BeforeRender();
    void Render() override;
    void Removed(System::SharedPtr<Monocle::Scene> scene) override;
    void SceneEnd(System::SharedPtr<Monocle::Scene> scene) override;
    void Dispose();
    
protected:

    virtual ~MirrorSurfaces();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool hasReflections;
    System::SharedPtr<Monocle::VirtualRenderTarget> target;
    
    Microsoft::Xna::Framework::Vector2 FlooredCamera();
    
};

} // namespace Celeste


