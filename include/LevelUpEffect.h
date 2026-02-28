#pragma once

#include <system/string.h>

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
class Sprite;
} // namespace Monocle

namespace Celeste {

// Token: 0x020001C4 RID: 452
class LevelUpEffect : public Monocle::Entity
{
    typedef LevelUpEffect ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    void _anonymous_method_0(System::SharedPtr<LevelUpEffect> self, System::String anim);
    void _anonymous_method_1(System::SharedPtr<LevelUpEffect> self, System::String anim);
    
    LevelUpEffect(Microsoft::Xna::Framework::Vector2 position);
    
protected:

    virtual ~LevelUpEffect();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Monocle::Sprite> sprite;
    
};

} // namespace Celeste


