#pragma once

#include <system/shared_ptr.h>

#include "Monocle/Entity.h"

namespace Celeste
{
class EntityData;
class Solid;
class SoundSource;
class Water;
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
} // namespace Monocle

namespace Celeste {

// Token: 0x02000293 RID: 659
class WaterFall : public Monocle::Entity
{
    typedef WaterFall ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    WaterFall(Microsoft::Xna::Framework::Vector2 position);
    WaterFall(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void RenderDisplacement();
    void Render() override;
    
protected:

    virtual ~WaterFall();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    float height;
    System::SharedPtr<Water> water;
    System::SharedPtr<Solid> solid;
    System::SharedPtr<SoundSource> loopingSfx;
    System::SharedPtr<SoundSource> enteringSfx;
    
};

} // namespace Celeste


