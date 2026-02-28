#pragma once

#include <system/shared_ptr.h>

#include "Monocle/Entity.h"

namespace Celeste
{
class BloomPoint;
class SoundSource;
class VertexLight;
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
class ParticleType;
class Sprite;
} // namespace Monocle

namespace Celeste {

// Token: 0x020002D6 RID: 726
class Payphone : public Monocle::Entity
{
    typedef Payphone ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static System::SharedPtr<Monocle::ParticleType> P_Snow;
    static System::SharedPtr<Monocle::ParticleType> P_SnowB;
    bool Broken;
    System::SharedPtr<Monocle::Sprite> Sprite;
    System::SharedPtr<Monocle::Image> Blink;
    
    Payphone(Microsoft::Xna::Framework::Vector2 pos);
    
    void Update() override;
    
protected:

    virtual ~Payphone();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<VertexLight> light;
    System::SharedPtr<BloomPoint> bloom;
    float lightFlickerTimer;
    float lightFlickerFor;
    int32_t lastFrame;
    System::SharedPtr<SoundSource> buzzSfx;
    
};

} // namespace Celeste


