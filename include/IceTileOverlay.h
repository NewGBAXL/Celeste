#pragma once

#include <system/shared_ptr.h>

#include "Monocle/Entity.h"

namespace Monocle
{
class Entity;
class MTexture;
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

// Token: 0x02000391 RID: 913
class IceTileOverlay : public Monocle::Entity
{
    typedef IceTileOverlay ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    IceTileOverlay();
    
    void Update() override;
    void Render() override;
    
protected:

    virtual ~IceTileOverlay();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::MTexture>>> surfaces;
    float alpha;
    
};

} // namespace Celeste


