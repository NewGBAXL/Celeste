#pragma once

#include <system/shared_ptr.h>
#include <system/nullable.h>
#include <system/action.h>

#include "Monocle/Component.h"

namespace Monocle
{
class Component;
class MTexture;
} // namespace Monocle

namespace Celeste {

// Token: 0x020002F7 RID: 759
class Billboard : public Monocle::Component
{
    typedef Billboard ThisType;
    typedef Monocle::Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::SharedPtr<Monocle::MTexture> Texture;
    Microsoft::Xna::Framework::Vector3 Position;
    Microsoft::Xna::Framework::Color Color;
    Microsoft::Xna::Framework::Vector2 Size;
    Microsoft::Xna::Framework::Vector2 Scale;
    System::Action<> BeforeRender;
    
    Billboard(System::SharedPtr<Monocle::MTexture> texture, Microsoft::Xna::Framework::Vector3 position, System::Nullable<Microsoft::Xna::Framework::Vector2> size = nullptr, System::Nullable<Microsoft::Xna::Framework::Color> color = nullptr, System::Nullable<Microsoft::Xna::Framework::Vector2> scale = nullptr);
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Celeste


