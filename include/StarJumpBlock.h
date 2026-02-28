#pragma once

#include "Solid.h"

namespace Celeste
{
class EntityData;
class Level;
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
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x020001C9 RID: 457
class StarJumpBlock : public Solid
{
    typedef StarJumpBlock ThisType;
    typedef Solid BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    StarJumpBlock(Microsoft::Xna::Framework::Vector2 position, float width, float height, bool sinks);
    StarJumpBlock(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void Render() override;
    
protected:

    virtual ~StarJumpBlock();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Level> level;
    bool sinks;
    float startY;
    float yLerp;
    float sinkTimer;
    
    int32_t mod(int32_t x, int32_t m);
    bool Open(float x, float y);
    
};

} // namespace Celeste


