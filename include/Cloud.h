#pragma once

#include <system/string.h>

#include "JumpThru.h"

namespace Celeste
{
class EntityData;
class SoundSource;
} // namespace Celeste
namespace Monocle
{
class ParticleType;
class Scene;
class Sprite;
class Wiggler;
} // namespace Monocle

namespace Celeste {

// Token: 0x020002B1 RID: 689
class Cloud : public JumpThru
{
    typedef Cloud ThisType;
    typedef JumpThru BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static System::SharedPtr<Monocle::ParticleType> P_Cloud;
    static System::SharedPtr<Monocle::ParticleType> P_FragileCloud;
    
    Cloud(Microsoft::Xna::Framework::Vector2 position, bool fragile);
    Cloud(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void _anonymous_method_0(System::SharedPtr<Cloud> self, System::String s);
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void Render() override;
    
protected:

    virtual ~Cloud();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Monocle::Sprite> sprite;
    System::SharedPtr<Monocle::Wiggler> wiggler;
    System::SharedPtr<Monocle::ParticleType> particleType;
    System::SharedPtr<SoundSource> sfx;
    bool waiting;
    float speed;
    float startY;
    float respawnTimer;
    bool returning;
    bool fragile;
    float timer;
    Microsoft::Xna::Framework::Vector2 scale;
    bool canRumble;
    
};

} // namespace Celeste


