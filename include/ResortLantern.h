#pragma once

#include <system/shared_ptr.h>

#include "Monocle/Entity.h"

namespace Celeste
{
class BloomPoint;
class EntityData;
class Player;
class SoundSource;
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
class Image;
class Scene;
class Sprite;
class Wiggler;
} // namespace Monocle

namespace Celeste {

// Token: 0x020002C6 RID: 710
class ResortLantern : public Monocle::Entity
{
    typedef ResortLantern ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    void _anonymous_method_0(System::SharedPtr<ResortLantern> self, float v);
    
    ResortLantern(Microsoft::Xna::Framework::Vector2 position);
    ResortLantern(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    
protected:

    virtual ~ResortLantern();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Monocle::Image> holder;
    System::SharedPtr<Monocle::Sprite> lantern;
    float collideTimer;
    int32_t mult;
    System::SharedPtr<Monocle::Wiggler> wiggler;
    System::SharedPtr<VertexLight> light;
    System::SharedPtr<BloomPoint> bloom;
    float alphaTimer;
    System::SharedPtr<SoundSource> sfx;
    
    void OnPlayer(System::SharedPtr<Player> player);
    
};

} // namespace Celeste


