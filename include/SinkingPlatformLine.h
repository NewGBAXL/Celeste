#pragma once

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
} // namespace Monocle

namespace Celeste {

// Token: 0x02000334 RID: 820
class SinkingPlatformLine : public Monocle::Entity
{
    typedef SinkingPlatformLine ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    SinkingPlatformLine(Microsoft::Xna::Framework::Vector2 position);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Render() override;
    
protected:

    virtual ~SinkingPlatformLine();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    Microsoft::Xna::Framework::Color lineEdgeColor;
    Microsoft::Xna::Framework::Color lineInnerColor;
    float height;
    
};

} // namespace Celeste


