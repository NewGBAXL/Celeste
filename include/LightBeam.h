#pragma once

#include <system/string.h>
#include <cstdint>

#include "Monocle/Entity.h"

namespace Celeste
{
class EntityData;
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
class MTexture;
class ParticleType;
} // namespace Monocle

namespace Celeste {

// Token: 0x020002E9 RID: 745
class LightBeam : public Monocle::Entity
{
    typedef LightBeam ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static System::SharedPtr<Monocle::ParticleType> P_Glow;
    int32_t LightWidth;
    int32_t LightLength;
    float Rotation;
    System::String Flag;
    
    LightBeam(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Update() override;
    void Render() override;
    
protected:

    virtual ~LightBeam();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Monocle::MTexture> texture;
    Microsoft::Xna::Framework::Color color;
    float alpha;
    float timer;
    
    void DrawTexture(float offset, float width, float length, float a);
    
};

} // namespace Celeste


