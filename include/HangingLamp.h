#pragma once

#include <system/shared_ptr.h>
#include <cstdint>

#include "Monocle/Entity.h"

namespace Celeste
{
class BloomPoint;
class EntityData;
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
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class List;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000327 RID: 807
class HangingLamp : public Monocle::Entity
{
    typedef HangingLamp ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    int32_t Length;
    
    HangingLamp(Microsoft::Xna::Framework::Vector2 position, int32_t length);
    HangingLamp(System::SharedPtr<EntityData> e, Microsoft::Xna::Framework::Vector2 position);
    
    void Update() override;
    void Render() override;
    
protected:

    virtual ~HangingLamp();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::Image>>> images;
    System::SharedPtr<BloomPoint> bloom;
    System::SharedPtr<VertexLight> light;
    float speed;
    float rotation;
    float soundDelay;
    System::SharedPtr<SoundSource> sfx;
    
};

} // namespace Celeste


