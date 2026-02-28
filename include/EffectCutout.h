#pragma once

#include <cstdint>

#include "Monocle/Component.h"

namespace Monocle
{
class Component;
class Entity;
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000337 RID: 823
class EffectCutout : public Monocle::Component
{
    typedef EffectCutout ThisType;
    typedef Monocle::Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    int32_t get_Left();
    int32_t get_Right();
    int32_t get_Top();
    int32_t get_Bottom();
    Microsoft::Xna::Framework::Rectangle get_Bounds();
    
    float Alpha;
    
    EffectCutout();
    
    void Update() override;
    void Removed(System::SharedPtr<Monocle::Entity> entity) override;
    void EntityRemoved(System::SharedPtr<Monocle::Scene> scene) override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    Microsoft::Xna::Framework::Rectangle lastSize;
    bool lastVisible;
    float lastAlpha;
    
    void MakeLightsDirty();
    
};

} // namespace Celeste


