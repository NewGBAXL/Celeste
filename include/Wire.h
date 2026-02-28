#pragma once

#include "Monocle/SimpleCurve.h"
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
} // namespace Monocle

namespace Celeste {

// Token: 0x02000349 RID: 841
class Wire : public Monocle::Entity
{
    typedef Wire ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    Microsoft::Xna::Framework::Color Color;
    Monocle::SimpleCurve Curve;
    
    Wire(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to, bool above);
    Wire(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Render() override;
    
protected:

    virtual ~Wire();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    float sineX;
    float sineY;
    
};

} // namespace Celeste


