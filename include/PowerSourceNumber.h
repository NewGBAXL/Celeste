#pragma once

#include <system/shared_ptr.h>

#include "Monocle/Entity.h"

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

namespace Celeste {

// Token: 0x0200017F RID: 383
class PowerSourceNumber : public Monocle::Entity
{
    typedef PowerSourceNumber ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    PowerSourceNumber(Microsoft::Xna::Framework::Vector2 position, int32_t index, bool gotCollectables);
    
    void Update() override;
    
protected:

    virtual ~PowerSourceNumber();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Monocle::Image> image;
    System::SharedPtr<Monocle::Image> glow;
    float ease;
    float timer;
    bool gotKey;
    
};

} // namespace Celeste


