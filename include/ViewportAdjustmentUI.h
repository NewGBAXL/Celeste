#pragma once

#include "Monocle/Entity.h"

namespace Monocle
{
class Entity;
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000238 RID: 568
class ViewportAdjustmentUI : public Monocle::Entity
{
    typedef ViewportAdjustmentUI ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    float get_Alpha();
    bool get_Open();
    
    System::Action<> OnClose;
    
    ViewportAdjustmentUI();
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Removed(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void Render() override;
    
protected:

    virtual ~ViewportAdjustmentUI();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    float pr_Alpha;
    
    void set_Alpha(float value);
    
    bool pr_Open;
    
    void set_Open(bool value);
    
    static const float minPadding;
    static const float maxPadding;
    float originalPadding;
    float viewPadding;
    float inputDelay;
    bool closing;
    bool canceling;
    float leftAlpha;
    float rightAlpha;
    
};

} // namespace Celeste


