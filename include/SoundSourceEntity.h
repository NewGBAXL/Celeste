#pragma once

#include "Monocle/Entity.h"

namespace Celeste
{
class EntityData;
class SoundSource;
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
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x020001B6 RID: 438
class SoundSourceEntity : public Monocle::Entity
{
    typedef SoundSourceEntity ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    SoundSourceEntity(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    
protected:

    virtual ~SoundSourceEntity();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::String eventName;
    System::SharedPtr<SoundSource> sfx;
    
};

} // namespace Celeste


