#pragma once

#include <system/shared_ptr.h>

#include "CollisionData.h"
#include "Collision.h"
#include "Actor.h"

namespace Monocle
{
class Image;
class ParticleType;
} // namespace Monocle

namespace Celeste {

// Token: 0x020001B3 RID: 435
class CrystalDebris : public Actor
{
    typedef CrystalDebris ThisType;
    typedef Actor BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static System::SharedPtr<Monocle::ParticleType> P_Dust;
    
    CrystalDebris();
    
    void Update() override;
    void Render() override;
    static void Burst(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, bool boss, int32_t count = 1);
    
protected:

    virtual ~CrystalDebris();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Monocle::Image> image;
    float percent;
    float duration;
    Microsoft::Xna::Framework::Vector2 speed;
    Collision collideH;
    Collision collideV;
    Microsoft::Xna::Framework::Color color;
    bool bossShatter;
    
    void Init(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, bool boss);
    void OnCollideH(CollisionData hit);
    void OnCollideV(CollisionData hit);
    
};

} // namespace Celeste


