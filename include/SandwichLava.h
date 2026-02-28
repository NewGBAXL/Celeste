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

// Token: 0x0200017B RID: 379
class SandwichLava : public Monocle::Entity
{
    typedef SandwichLava ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    bool Waiting;
    
    void _anonymous_method_0(System::SharedPtr<SandwichLava> self);
    void _anonymous_method_1(System::SharedPtr<SandwichLava> self, float f);
    
    SandwichLava(float startX);
    SandwichLava(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    void _anonymous_method_2(System::SharedPtr<SandwichLava> self);
    void Leave();
    void Update() override;
    
protected:

    virtual ~SandwichLava();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    float get_centerY();
    
    static const float TopOffset;
    static const float Speed;
    bool iceMode;
    float startX;
    float lerp;
    float transitionStartY;
    bool leaving;
    float delay;
    System::SharedPtr<LavaRect> bottomRect;
    System::SharedPtr<LavaRect> topRect;
    bool persistent;
    System::SharedPtr<SoundSource> loopSfx;
    
    void OnChangeMode(Session::CoreModes mode);
    void OnPlayer(System::SharedPtr<Player> player);
    
};

} // namespace Celeste


