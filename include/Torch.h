#pragma once

#include <system/object.h>

#include "Monocle/Tween.h"
#include "Monocle/Entity.h"
#include "EntityID.h"

namespace Celeste
{
class BloomPoint;
class EntityData;
class Player;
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
class ParticleType;
class Scene;
class Sprite;
} // namespace Monocle
namespace System
{
class String;
} // namespace System

namespace Celeste {

// Token: 0x020002DB RID: 731
class Torch : public Monocle::Entity
{
    typedef Torch ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static System::SharedPtr<Monocle::ParticleType> P_OnLight;
    static const float BloomAlpha;
    static const int32_t StartRadius;
    static const int32_t EndRadius;
    static Microsoft::Xna::Framework::Color Color;
    static Microsoft::Xna::Framework::Color StartLitColor;
    
    Torch(EntityID id, Microsoft::Xna::Framework::Vector2 position, bool startLit);
    Torch(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset, EntityID id);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void _anonymous_method_0(System::SharedPtr<Torch> self, System::SharedPtr<Monocle::Tween> t);
    
protected:

    virtual ~Torch();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::String get_FlagName();
    
    EntityID id;
    bool lit;
    System::SharedPtr<VertexLight> light;
    System::SharedPtr<BloomPoint> bloom;
    bool startLit;
    System::SharedPtr<Monocle::Sprite> sprite;
    
    void OnPlayer(System::SharedPtr<Player> player);
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
};

} // namespace Celeste


