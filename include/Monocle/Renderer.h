#pragma once

#include <system/object.h>

namespace Monocle
{
class Scene;
} // namespace Monocle

namespace Monocle {

// Token: 0x0200011B RID: 283
class Renderer : public virtual System::Object
{
    typedef Renderer ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    bool Visible;
    
    virtual void Update(System::SharedPtr<Scene> scene);
    virtual void BeforeRender(System::SharedPtr<Scene> scene);
    virtual void Render(System::SharedPtr<Scene> scene);
    virtual void AfterRender(System::SharedPtr<Scene> scene);
    
    Renderer();
    
};

} // namespace Monocle


