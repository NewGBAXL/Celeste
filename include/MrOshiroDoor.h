#pragma once

#include <system/shared_ptr.h>

#include "Solid.h"

namespace Celeste
{
enum class DashCollisionResults;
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
class Scene;
class Sprite;
class Wiggler;
} // namespace Monocle

namespace Celeste {

// Token: 0x020002C7 RID: 711
class MrOshiroDoor : public Solid
{
    typedef MrOshiroDoor ThisType;
    typedef Solid BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    void _anonymous_method_0(System::SharedPtr<MrOshiroDoor> self, float f);
    
    MrOshiroDoor(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Open();
    void InstantOpen();
    
protected:

    virtual ~MrOshiroDoor();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Monocle::Sprite> sprite;
    System::SharedPtr<Monocle::Wiggler> wiggler;
    
    DashCollisionResults OnDashed(System::SharedPtr<Player> player, Microsoft::Xna::Framework::Vector2 direction);
    
};

} // namespace Celeste


