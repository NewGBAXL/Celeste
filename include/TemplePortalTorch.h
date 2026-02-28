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
class Sprite;
} // namespace Monocle

namespace Celeste {

// Token: 0x020001B9 RID: 441
class TemplePortalTorch : public Monocle::Entity
{
    typedef TemplePortalTorch ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    TemplePortalTorch(Microsoft::Xna::Framework::Vector2 pos);
    
    void Light(int32_t count = 0);
    void Update() override;
    
protected:

    virtual ~TemplePortalTorch();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Monocle::Sprite> sprite;
    System::SharedPtr<VertexLight> light;
    System::SharedPtr<BloomPoint> bloom;
    System::SharedPtr<SoundSource> loopSfx;
    
};

} // namespace Celeste


