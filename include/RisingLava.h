#pragma once

#include "Session.h"
#include "Monocle/Entity.h"

namespace Celeste
{
class EntityData;
class LavaRect;
class Player;
class Session;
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
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x0200017A RID: 378
class RisingLava : public Monocle::Entity
{
    typedef RisingLava ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static System::ArrayPtr<Microsoft::Xna::Framework::Color> Hot;
    static System::ArrayPtr<Microsoft::Xna::Framework::Color> Cold;
    
    RisingLava(bool intro);
    RisingLava(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    
protected:

    virtual ~RisingLava();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const float Speed;
    bool intro;
    bool iceMode;
    bool waiting;
    float lerp;
    System::SharedPtr<LavaRect> bottomRect;
    float delay;
    System::SharedPtr<SoundSource> loopSfx;
    
    void OnChangeMode(Session::CoreModes mode);
    void OnPlayer(System::SharedPtr<Player> player);
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
};

} // namespace Celeste


