#pragma once

#include "Monocle/Entity.h"

namespace Monocle
{
class Entity;
class Scene;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000217 RID: 535
class Overlay : public Monocle::Entity
{
    typedef Overlay ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    float Fade;
    bool XboxOverlay;
    
    Overlay();
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Removed(System::SharedPtr<Monocle::Scene> scene) override;
    System::SharedPtr<System::Collections::IEnumerator> FadeIn();
    System::SharedPtr<System::Collections::IEnumerator> FadeOut();
    void RenderFade();
    
protected:

    virtual ~Overlay();
    
};

} // namespace Celeste


