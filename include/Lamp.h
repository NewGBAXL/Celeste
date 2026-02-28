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

// Token: 0x02000346 RID: 838
class Lamp : public Monocle::Entity
{
    typedef Lamp ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    Lamp(Microsoft::Xna::Framework::Vector2 position, bool broken);
    
protected:

    virtual ~Lamp();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Monocle::Image> sprite;
    
};

} // namespace Celeste


