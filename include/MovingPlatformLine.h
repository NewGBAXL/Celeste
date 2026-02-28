#pragma once

#include "Monocle/Entity.h"

namespace Monocle
{
class Entity;
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000325 RID: 805
class MovingPlatformLine : public Monocle::Entity
{
    typedef MovingPlatformLine ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    MovingPlatformLine(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 end);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Render() override;
    
protected:

    virtual ~MovingPlatformLine();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    Microsoft::Xna::Framework::Color lineEdgeColor;
    Microsoft::Xna::Framework::Color lineInnerColor;
    Microsoft::Xna::Framework::Vector2 end;
    
};

} // namespace Celeste


