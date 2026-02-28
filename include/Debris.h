#pragma once

#include <system/shared_ptr.h>

#include "CollisionData.h"
#include "Collision.h"
#include "Actor.h"

namespace Monocle
{
class Image;
class Scene;
class SineWave;
} // namespace Monocle

namespace Celeste {

// Token: 0x020002CB RID: 715
class Debris : public Actor
{
    typedef Debris ThisType;
    typedef Actor BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    Debris();
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    System::SharedPtr<Debris> Init(Microsoft::Xna::Framework::Vector2 pos, char16_t tileset, bool playSound = true);
    System::SharedPtr<Debris> BlastFrom(Microsoft::Xna::Framework::Vector2 from);
    void Update() override;
    
protected:

    virtual ~Debris();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Monocle::Image> image;
    float lifeTimer;
    float alpha;
    Microsoft::Xna::Framework::Vector2 speed;
    Collision collideH;
    Collision collideV;
    int32_t rotateSign;
    float fadeLerp;
    bool playSound;
    bool dreaming;
    System::SharedPtr<Monocle::SineWave> dreamSine;
    bool hasHitGround;
    char16_t tileset;
    
    void OnCollideH(CollisionData data);
    void OnCollideV(CollisionData data);
    void ImpactSfx(float spd);
    
};

} // namespace Celeste


