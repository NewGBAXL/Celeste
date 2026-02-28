#pragma once

#include <system/object.h>
#include <system/nullable.h>

namespace Monocle
{
class Entity;
class MTexture;
class ParticleType;
} // namespace Monocle

namespace Monocle {

// Token: 0x02000117 RID: 279
class Particle : public System::Object, public System::Details::BoxableObjectBase
{
    typedef Particle ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::SharedPtr<Entity> Track;
    System::SharedPtr<ParticleType> Type;
    System::SharedPtr<MTexture> Source;
    bool Active;
    Microsoft::Xna::Framework::Color Color;
    Microsoft::Xna::Framework::Color StartColor;
    Microsoft::Xna::Framework::Vector2 Position;
    Microsoft::Xna::Framework::Vector2 Speed;
    float Size;
    float StartSize;
    float Life;
    float StartLife;
    float ColorSwitch;
    float Rotation;
    float Spin;
    
    bool SimulateFor(float duration);
    void Update(System::Nullable<float> delta = nullptr);
    void Render();
    void Render(float alpha);
    
    Particle();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Monocle


