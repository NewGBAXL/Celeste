#pragma once

#include <system/shared_ptr.h>

#include "Solid.h"

namespace Celeste
{
class EntityData;
class LightOcclude;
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
class Image;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000203 RID: 515
class Plateau : public Solid
{
    typedef Plateau ThisType;
    typedef Solid BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::SharedPtr<LightOcclude> Occluder;
    
    Plateau(System::SharedPtr<EntityData> e, Microsoft::Xna::Framework::Vector2 offset);
    
protected:

    virtual ~Plateau();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Monocle::Image> sprite;
    
};

} // namespace Celeste


