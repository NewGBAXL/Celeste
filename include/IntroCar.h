#pragma once

#include <system/shared_ptr.h>
#include <cstdint>

#include "JumpThru.h"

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
class Entity;
class Image;
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000342 RID: 834
class IntroCar : public JumpThru
{
    typedef IntroCar ThisType;
    typedef JumpThru BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    IntroCar(Microsoft::Xna::Framework::Vector2 position);
    IntroCar(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    int32_t GetLandSoundIndex(System::SharedPtr<Monocle::Entity> entity) override;
    
protected:

    virtual ~IntroCar();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Monocle::Image> bodySprite;
    System::SharedPtr<Monocle::Entity> wheels;
    float startY;
    bool didHaveRider;
    
};

} // namespace Celeste


