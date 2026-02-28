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
class SoundSource;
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

// Token: 0x02000177 RID: 375
class FireBarrier : public Monocle::Entity
{
    typedef FireBarrier ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static System::SharedPtr<Monocle::ParticleType> P_Deactivate;
    
    FireBarrier(Microsoft::Xna::Framework::Vector2 position, float width, float height);
    FireBarrier(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void Render() override;
    
protected:

    virtual ~FireBarrier();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<LavaRect> Lava;
    System::SharedPtr<Solid> solid;
    System::SharedPtr<SoundSource> idleSfx;
    
    void OnChangeMode(Session::CoreModes mode);
    void OnPlayer(System::SharedPtr<Player> player);
    
};

} // namespace Celeste


