#pragma once

#include <system/shared_ptr.h>

#include "Monocle/Entity.h"

namespace Celeste
{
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
} // namespace Monocle

namespace Celeste {

// Token: 0x020001CD RID: 461
class TheoPhone : public Monocle::Entity
{
    typedef TheoPhone ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    TheoPhone(Microsoft::Xna::Framework::Vector2 position);
    
    void Update() override;
    
protected:

    virtual ~TheoPhone();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<VertexLight> light;
    
};

} // namespace Celeste


