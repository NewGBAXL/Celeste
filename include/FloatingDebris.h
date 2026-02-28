#pragma once

#include <system/shared_ptr.h>

#include "Monocle/Entity.h"

namespace Celeste
{
class EntityData;
class Player;
} // namespace Celeste
namespace Monocle
{
class Entity;
class Image;
class SineWave;
} // namespace Monocle

namespace Celeste {

// Token: 0x020002CC RID: 716
class FloatingDebris : public Monocle::Entity
{
    typedef FloatingDebris ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    FloatingDebris(Microsoft::Xna::Framework::Vector2 position);
    FloatingDebris(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Update() override;
    void OnExplode(Microsoft::Xna::Framework::Vector2 from);
    
protected:

    virtual ~FloatingDebris();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    Microsoft::Xna::Framework::Vector2 start;
    System::SharedPtr<Monocle::Image> image;
    System::SharedPtr<Monocle::SineWave> sine;
    float rotateSpeed;
    Microsoft::Xna::Framework::Vector2 pushOut;
    float accelMult;
    
    void OnPlayer(System::SharedPtr<Player> player);
    
};

} // namespace Celeste


