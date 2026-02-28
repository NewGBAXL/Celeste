#pragma once

#include <system/shared_ptr.h>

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
class Image;
} // namespace Monocle

namespace Celeste {

// Token: 0x020001B7 RID: 439
class SummitCloud : public Monocle::Entity
{
    typedef SummitCloud ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    void _anonymous_method_0(System::SharedPtr<SummitCloud> self, float f);
    
    SummitCloud(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Render() override;
    
protected:

    virtual ~SummitCloud();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    Microsoft::Xna::Framework::Vector2 get_RenderPosition();
    
    System::SharedPtr<Monocle::Image> image;
    float diff;
    
};

} // namespace Celeste


