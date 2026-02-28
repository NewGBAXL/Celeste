#pragma once

#include <system/shared_ptr.h>
#include <system/nullable.h>

#include "Monocle/Component.h"

namespace Monocle
{
class Component;
class Entity;
class ParticleSystem;
class ParticleType;
} // namespace Monocle

namespace Monocle {

// Token: 0x020000E8 RID: 232
class ParticleEmitter : public Component
{
    typedef ParticleEmitter ThisType;
    typedef Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::SharedPtr<ParticleSystem> System;
    System::SharedPtr<ParticleType> Type;
    System::SharedPtr<Monocle::Entity> Track;
    float Interval;
    Microsoft::Xna::Framework::Vector2 Position;
    Microsoft::Xna::Framework::Vector2 Range;
    int32_t Amount;
    System::Nullable<float> Direction;
    
    ParticleEmitter(System::SharedPtr<ParticleSystem> system, System::SharedPtr<ParticleType> type, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 range, int32_t amount, float interval);
    ParticleEmitter(System::SharedPtr<ParticleSystem> system, System::SharedPtr<ParticleType> type, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 range, float direction, int32_t amount, float interval);
    ParticleEmitter(System::SharedPtr<ParticleSystem> system, System::SharedPtr<ParticleType> type, System::SharedPtr<Monocle::Entity> track, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 range, float direction, int32_t amount, float interval);
    
    void SimulateCycle();
    void Simulate(float duration);
    void Emit();
    void Update() override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    float timer;
    
};

} // namespace Monocle


