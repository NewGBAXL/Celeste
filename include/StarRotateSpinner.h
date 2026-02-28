#pragma once

#include <system/shared_ptr.h>

#include "RotateSpinner.h"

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
class Sprite;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000148 RID: 328
class StarRotateSpinner : public RotateSpinner
{
    typedef StarRotateSpinner ThisType;
    typedef RotateSpinner BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::SharedPtr<Monocle::Sprite> Sprite;
    
    StarRotateSpinner(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Update() override;
    
protected:

    virtual ~StarRotateSpinner();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    int32_t colorID;
    
};

} // namespace Celeste


