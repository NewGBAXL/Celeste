#pragma once

#include "Monocle/Entity.h"
#include "DisplacementRenderer.h"

namespace Celeste
{
class BloomPoint;
class VertexLight;
} // namespace Celeste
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
class Sprite;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000151 RID: 337
class StrawberryPoints : public Monocle::Entity
{
    typedef StrawberryPoints ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    StrawberryPoints(Microsoft::Xna::Framework::Vector2 position, bool ghostberry, int32_t index, bool moonberry);
    
    void _anonymous_method_0(System::SharedPtr<StrawberryPoints> self, System::String a);
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    
protected:

    virtual ~StrawberryPoints();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Monocle::Sprite> sprite;
    bool ghostberry;
    bool moonberry;
    System::SharedPtr<VertexLight> light;
    System::SharedPtr<BloomPoint> bloom;
    int32_t index;
    System::SharedPtr<DisplacementRenderer::Burst> burst;
    
};

} // namespace Celeste


