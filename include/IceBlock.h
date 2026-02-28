#pragma once

#include <system/shared_ptr.h>

#include "Session.h"
#include "Monocle/Entity.h"

namespace Celeste
{
class EntityData;
class LavaRect;
class Player;
class Session;
class Solid;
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
class ParticleType;
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x0200014E RID: 334
class IceBlock : public Monocle::Entity
{
    typedef IceBlock ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static System::SharedPtr<Monocle::ParticleType> P_Deactivate;
    
    IceBlock(Microsoft::Xna::Framework::Vector2 position, float width, float height);
    IceBlock(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Render() override;
    
protected:

    virtual ~IceBlock();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<LavaRect> lava;
    System::SharedPtr<Solid> solid;
    
    void OnChangeMode(Session::CoreModes mode);
    void OnPlayer(System::SharedPtr<Player> player);
    
};

} // namespace Celeste


