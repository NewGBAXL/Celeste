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
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x0200014A RID: 330
class CrumbleWallOnRumble : public Solid
{
    typedef CrumbleWallOnRumble ThisType;
    typedef Solid BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    CrumbleWallOnRumble(Microsoft::Xna::Framework::Vector2 position, char16_t tileType, float width, float height, bool blendIn, bool persistent, EntityID id);
    CrumbleWallOnRumble(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset, EntityID id);
    
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    void Break();
    
protected:

    virtual ~CrumbleWallOnRumble();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool permanent;
    EntityID id;
    char16_t tileType;
    bool blendIn;
    
};

} // namespace Celeste


