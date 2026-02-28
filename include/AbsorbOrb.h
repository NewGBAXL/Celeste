#pragma once

#include <system/object.h>
#include <system/nullable.h>

#include "Monocle/SimpleCurve.h"
#include "Monocle/Entity.h"

namespace Celeste
{
class BloomPoint;
} // namespace Celeste
namespace Monocle
{
class Entity;
class Image;
} // namespace Monocle

namespace Celeste {

// Token: 0x020001B0 RID: 432
class AbsorbOrb : public Monocle::Entity
{
    typedef AbsorbOrb ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::SharedPtr<Monocle::Entity> AbsorbInto;
    System::Nullable<Microsoft::Xna::Framework::Vector2> AbsorbTarget;
    
    AbsorbOrb(Microsoft::Xna::Framework::Vector2 position, System::SharedPtr<Monocle::Entity> into = nullptr, System::Nullable<Microsoft::Xna::Framework::Vector2> absorbTarget = nullptr);
    
    void Update() override;
    
protected:

    virtual ~AbsorbOrb();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    Monocle::SimpleCurve curve;
    float duration;
    float percent;
    float consumeDelay;
    float burstSpeed;
    Microsoft::Xna::Framework::Vector2 burstDirection;
    Microsoft::Xna::Framework::Vector2 burstScale;
    float alpha;
    System::SharedPtr<Monocle::Image> sprite;
    System::SharedPtr<BloomPoint> bloom;
    
};

} // namespace Celeste


