#pragma once

#include "Solid.h"
#include "EntityID.h"

namespace Celeste
{
class EntityData;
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
class MTexture;
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x0200025F RID: 607
class TempleCrackedBlock : public Solid
{
    typedef TempleCrackedBlock ThisType;
    typedef Solid BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    TempleCrackedBlock(EntityID eid, Microsoft::Xna::Framework::Vector2 position, float width, float height, bool persistent);
    TempleCrackedBlock(EntityID eid, System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void Render() override;
    void Break(Microsoft::Xna::Framework::Vector2 from);
    
protected:

    virtual ~TempleCrackedBlock();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    EntityID eid;
    bool persistent;
    System::ArrayPtr<std::vector<std::vector<System::SharedPtr<Monocle::MTexture>>>> tiles;
    float frame;
    bool broken;
    int32_t frames;
    
};

} // namespace Celeste


