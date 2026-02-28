#pragma once

#include "Monocle/Entity.h"

namespace Celeste
{
class EntityData;
} // namespace Celeste
namespace Monocle
{
class Entity;
} // namespace Monocle

namespace Celeste {

// Token: 0x020002CD RID: 717
class ForegroundDebris : public Monocle::Entity
{
    typedef ForegroundDebris ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    ForegroundDebris(Microsoft::Xna::Framework::Vector2 position);
    ForegroundDebris(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Render() override;
    
protected:

    virtual ~ForegroundDebris();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    Microsoft::Xna::Framework::Vector2 start;
    float parallax;
    
};

} // namespace Celeste


