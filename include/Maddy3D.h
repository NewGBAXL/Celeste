#pragma once

#include <system/shared_ptr.h>
#include <cstdint>

#include "Monocle/Entity.h"

namespace Celeste
{
class Billboard;
class MountainRenderer;
} // namespace Celeste
namespace Monocle
{
class Entity;
class MTexture;
class Wiggler;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class List;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000246 RID: 582
class Maddy3D : public Monocle::Entity
{
    typedef Maddy3D ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::SharedPtr<MountainRenderer> Renderer;
    System::SharedPtr<Billboard> Image;
    System::SharedPtr<Monocle::Wiggler> Wiggler;
    Microsoft::Xna::Framework::Vector2 Scale;
    Microsoft::Xna::Framework::Vector3 Position;
    bool Show;
    bool Disabled;
    
    void _anonymous_method_0(System::SharedPtr<Maddy3D> self);
    
    Maddy3D(System::SharedPtr<MountainRenderer> renderer);
    
    void Running(bool backpack = true);
    void Falling();
    void Hide(bool down = true);
    void Update() override;
    
protected:

    virtual ~Maddy3D();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::MTexture>>> frames;
    float frame;
    float frameSpeed;
    float alpha;
    int32_t hideDown;
    bool running;
    
    void SetRunAnim();
    
};

} // namespace Celeste


