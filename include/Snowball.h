#pragma once

#include <system/shared_ptr.h>

#include "Monocle/Entity.h"

namespace Celeste
{
class Level;
class Player;
class SoundSource;
} // namespace Celeste
namespace Monocle
{
class Collider;
class Entity;
class Scene;
class SineWave;
class Sprite;
} // namespace Monocle

namespace Celeste {

// Token: 0x020002C3 RID: 707
class Snowball : public Monocle::Entity
{
    typedef Snowball ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    Snowball();
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void Render() override;
    
protected:

    virtual ~Snowball();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const float ResetTime;
    System::SharedPtr<Monocle::Sprite> sprite;
    float resetTimer;
    System::SharedPtr<Level> level;
    System::SharedPtr<Monocle::SineWave> sine;
    float atY;
    System::SharedPtr<SoundSource> spawnSfx;
    System::SharedPtr<Monocle::Collider> bounceCollider;
    
    void ResetPosition();
    void Destroy();
    void OnPlayer(System::SharedPtr<Player> player);
    void OnPlayerBounce(System::SharedPtr<Player> player);
    
};

} // namespace Celeste


