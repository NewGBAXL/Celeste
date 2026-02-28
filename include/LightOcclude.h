#pragma once

#include <system/nullable.h>
#include <cstdint>

#include "Monocle/Component.h"

namespace Monocle
{
class Component;
class Entity;
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x0200033A RID: 826
class LightOcclude : public Monocle::Component
{
    typedef LightOcclude ThisType;
    typedef Monocle::Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    int32_t get_Left();
    int32_t get_Width();
    int32_t get_Top();
    int32_t get_Height();
    int32_t get_Right();
    int32_t get_Bottom();
    
    float Alpha;
    Microsoft::Xna::Framework::Rectangle RenderBounds;
    
    LightOcclude(float alpha = 1.f);
    LightOcclude(Microsoft::Xna::Framework::Rectangle bounds, float alpha = 1.f);
    
    void Update() override;
    void Removed(System::SharedPtr<Monocle::Entity> entity) override;
    void EntityRemoved(System::SharedPtr<Monocle::Scene> scene) override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::Nullable<Microsoft::Xna::Framework::Rectangle> bounds;
    Microsoft::Xna::Framework::Rectangle lastSize;
    bool lastVisible;
    float lastAlpha;
    
    void MakeLightsDirty();
    
};

} // namespace Celeste


