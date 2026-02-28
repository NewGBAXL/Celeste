#pragma once

#include "JumpThru.h"

namespace Celeste
{
class EntityData;
class Player;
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

// Token: 0x0200022B RID: 555
class WhiteBlock : public JumpThru
{
    typedef WhiteBlock ThisType;
    typedef JumpThru BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    WhiteBlock(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    
protected:

    virtual ~WhiteBlock();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const float duckDuration;
    float playerDuckTimer;
    bool enabled;
    bool activated;
    System::SharedPtr<Monocle::Image> sprite;
    System::SharedPtr<Monocle::Entity> bgSolidTiles;
    
    void Disable();
    void Activate(System::SharedPtr<Player> player);
    
};

} // namespace Celeste


