#pragma once

#include <system/object.h>

namespace Monocle
{
template <typename> class Chooser;
class Entity;
class MTexture;
class Particle;
class ParticleType;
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

namespace Monocle {

// Token: 0x02000119 RID: 281
class ParticleType : public System::Object
{
    typedef ParticleType ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    enum class ColorModes
    {
        Static,
        Choose,
        Blink,
        Fade
    };
    
    enum class FadeModes
    {
        None,
        Linear,
        Late,
        InAndOut
    };
    
    enum class RotationModes
    {
        None,
        Random,
        SameAsDirection
    };
    
    
public:

    System::SharedPtr<MTexture> Source;
    System::SharedPtr<Chooser<System::SharedPtr<MTexture>>> SourceChooser;
    Microsoft::Xna::Framework::Color Color;
    Microsoft::Xna::Framework::Color Color2;
    ParticleType::ColorModes ColorMode;
    ParticleType::FadeModes FadeMode;
    float SpeedMin;
    float SpeedMax;
    float SpeedMultiplier;
    Microsoft::Xna::Framework::Vector2 Acceleration;
    float Friction;
    float Direction;
    float DirectionRange;
    float LifeMin;
    float LifeMax;
    float Size;
    float SizeRange;
    float SpinMin;
    float SpinMax;
    bool SpinFlippedChance;
    ParticleType::RotationModes RotationMode;
    bool ScaleOut;
    bool UseActualDeltaTime;
    
    ParticleType();
    ParticleType(System::SharedPtr<ParticleType> copyFrom);
    
    Particle Create(Particle& particle, Microsoft::Xna::Framework::Vector2 position);
    Particle Create(Particle& particle, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color);
    Particle Create(Particle& particle, Microsoft::Xna::Framework::Vector2 position, float direction);
    Particle Create(Particle& particle, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, float direction);
    Particle Create(Particle& particle, System::SharedPtr<Entity> entity, Microsoft::Xna::Framework::Vector2 position, float direction, Microsoft::Xna::Framework::Color color);
    
protected:

    virtual ~ParticleType();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<ParticleType>>> AllTypes;
    
};

} // namespace Monocle


