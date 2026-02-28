#pragma once

#include <system/action.h>

#include "Monocle/Component.h"

namespace Monocle
{
class Component;
} // namespace Monocle

namespace Celeste {

// Token: 0x0200018F RID: 399
class MirrorSurface : public Monocle::Component
{
    typedef MirrorSurface ThisType;
    typedef Monocle::Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    Microsoft::Xna::Framework::Vector2 get_ReflectionOffset();
    void set_ReflectionOffset(Microsoft::Xna::Framework::Vector2 value);
    Microsoft::Xna::Framework::Color get_ReflectionColor();
    
    System::Action<> OnRender;
    
    MirrorSurface(System::Action<> onRender = nullptr);
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    Microsoft::Xna::Framework::Color pr_ReflectionColor;
    
    void set_ReflectionColor(Microsoft::Xna::Framework::Color value);
    
    Microsoft::Xna::Framework::Vector2 reflectionOffset;
    
};

} // namespace Celeste


