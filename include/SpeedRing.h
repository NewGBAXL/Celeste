#pragma once

#include "Monocle/Entity.h"

namespace Celeste
{
class Level;
} // namespace Celeste
namespace Monocle
{
class Entity;
} // namespace Monocle

namespace Celeste {

// Token: 0x020001E0 RID: 480
class SpeedRing : public Monocle::Entity
{
    typedef SpeedRing ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::SharedPtr<SpeedRing> Init(Microsoft::Xna::Framework::Vector2 position, float angle, Microsoft::Xna::Framework::Color color);
    void Update() override;
    void Render() override;
    static void DrawToBuffer(System::SharedPtr<Level> level);
    
    SpeedRing();
    
protected:

    virtual ~SpeedRing();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    int32_t index;
    float angle;
    float lerp;
    Microsoft::Xna::Framework::Color color;
    Microsoft::Xna::Framework::Vector2 normal;
    
    void DrawRing(Microsoft::Xna::Framework::Vector2 position);
    Microsoft::Xna::Framework::Vector2 GetVectorAtAngle(float radians, float maxRadius);
    
};

} // namespace Celeste


