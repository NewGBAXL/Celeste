#pragma once

#include <system/shared_ptr.h>

#include "RotateSpinner.h"

namespace Celeste
{
class DustGraphic;
class EntityData;
class Player;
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

namespace Celeste {

// Token: 0x0200032B RID: 811
class DustRotateSpinner : public RotateSpinner
{
    typedef DustRotateSpinner ThisType;
    typedef RotateSpinner BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    DustRotateSpinner(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Update() override;
    void OnPlayer(System::SharedPtr<Player> player) override;
    
protected:

    virtual ~DustRotateSpinner();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<DustGraphic> dusty;
    
};

} // namespace Celeste


