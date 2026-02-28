#pragma once

#include <system/object.h>

#include "Solid.h"
#include "Player.h"

namespace Celeste
{
enum class DashCollisionResults;
class EntityData;
} // namespace Celeste
namespace Monocle
{
class Image;
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000208 RID: 520
class TheoCrystalPedestal : public Solid
{
    typedef TheoCrystalPedestal ThisType;
    typedef Solid BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::SharedPtr<Monocle::Image> sprite;
    bool DroppedTheo;
    
    DashCollisionResults _anonymous_method_0(System::SharedPtr<TheoCrystalPedestal> self, System::SharedPtr<Player> player, Microsoft::Xna::Framework::Vector2 direction);
    
    TheoCrystalPedestal(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    
protected:

    virtual ~TheoCrystalPedestal();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Celeste


