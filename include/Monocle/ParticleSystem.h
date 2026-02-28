#pragma once

#include <system/action.h>

#include "Monocle/Particle.h"
#include "Monocle/Entity.h"

namespace Microsoft
{
namespace Xna
{
namespace Framework
{
class Color;
class Rectangle;
class Vector2;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Entity;
class ParticleType;
} // namespace Monocle

namespace Monocle {

// Token: 0x02000118 RID: 280
class ParticleSystem : public Entity
{
    typedef ParticleSystem ThisType;
    typedef Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    ParticleSystem(int32_t depth, int32_t maxParticles);
    
    void Clear();
    void ClearRect(Microsoft::Xna::Framework::Rectangle rect, bool inside);
    void Update() override;
    void Render() override;
    void Render(float alpha);
    void Simulate(float duration, float interval, System::Action<System::SharedPtr<ParticleSystem>> emitter);
    void Add(Particle particle);
    void Emit(System::SharedPtr<ParticleType> type, Microsoft::Xna::Framework::Vector2 position);
    void Emit(System::SharedPtr<ParticleType> type, Microsoft::Xna::Framework::Vector2 position, float direction);
    void Emit(System::SharedPtr<ParticleType> type, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color);
    void Emit(System::SharedPtr<ParticleType> type, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, float direction);
    void Emit(System::SharedPtr<ParticleType> type, int32_t amount, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 positionRange);
    void Emit(System::SharedPtr<ParticleType> type, int32_t amount, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 positionRange, float direction);
    void Emit(System::SharedPtr<ParticleType> type, int32_t amount, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 positionRange, Microsoft::Xna::Framework::Color color);
    void Emit(System::SharedPtr<ParticleType> type, int32_t amount, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 positionRange, Microsoft::Xna::Framework::Color color, float direction);
    void Emit(System::SharedPtr<ParticleType> type, System::SharedPtr<Entity> track, int32_t amount, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 positionRange, float direction);
    
protected:

    virtual ~ParticleSystem();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::ArrayPtr<Particle> particles;
    int32_t nextSlot;
    
};

} // namespace Monocle


