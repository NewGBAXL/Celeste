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
class Sprite;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000290 RID: 656
class ClutterCabinet : public Monocle::Entity
{
    typedef ClutterCabinet ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    bool get_Opened();
    
    ClutterCabinet(Microsoft::Xna::Framework::Vector2 position);
    ClutterCabinet(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Open();
    void Close();
    
protected:

    virtual ~ClutterCabinet();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool pr_Opened;
    
    void set_Opened(bool value);
    
    System::SharedPtr<Monocle::Sprite> sprite;
    
};

} // namespace Celeste


