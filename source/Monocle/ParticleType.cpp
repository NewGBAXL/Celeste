#include "Monocle/ParticleType.h"

#include <system/collections/list.h>

#include "Monocle/Particle.h"
#include "Monocle/MTexture.h"
#include "Monocle/Entity.h"
#include "Monocle/Draw.h"
#include "Monocle/Chooser.h"
#include "Monocle/Calc.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(1527329561u, ::Monocle::ParticleType, ThisTypeBaseTypesInfo);

System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<ParticleType>>> ParticleType::AllTypes = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<ParticleType>>>();

ParticleType::ParticleType() : ColorMode(((Monocle::ParticleType::ColorModes)0))
    , FadeMode(((Monocle::ParticleType::FadeModes)0)), SpeedMin(0), SpeedMax(0), SpeedMultiplier(0), Friction(0)
    , Direction(0), DirectionRange(0), LifeMin(0), LifeMax(0), Size(0), SizeRange(0), SpinMin(0), SpinMax(0)
    , SpinFlippedChance(false), RotationMode(((Monocle::ParticleType::RotationModes)0)), ScaleOut(false)
    , UseActualDeltaTime(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Color = (this->Color2 = Microsoft::Xna::Framework::Color::get_White());
    this->ColorMode = Monocle::ParticleType::ColorModes::Static;
    this->FadeMode = Monocle::ParticleType::FadeModes::None;
    this->SpeedMin = (this->SpeedMax = 0.f);
    this->SpeedMultiplier = 1.f;
    this->Acceleration = Microsoft::Xna::Framework::Vector2::get_Zero();
    this->Friction = 0.f;
    this->Direction = (this->DirectionRange = 0.f);
    this->LifeMin = (this->LifeMax = 0.f);
    this->Size = 2.f;
    this->SizeRange = 0.f;
    this->SpinMin = (this->SpinMax = 0.f);
    this->SpinFlippedChance = false;
    this->RotationMode = Monocle::ParticleType::RotationModes::None;
    ParticleType::AllTypes->Add(System::MakeSharedPtr(this));
}

ParticleType::ParticleType(System::SharedPtr<ParticleType> copyFrom)
    : ColorMode(((Monocle::ParticleType::ColorModes)0)), FadeMode(((Monocle::ParticleType::FadeModes)0)), SpeedMin(0)
    , SpeedMax(0), SpeedMultiplier(0), Friction(0), Direction(0), DirectionRange(0), LifeMin(0), LifeMax(0), Size(0)
    , SizeRange(0), SpinMin(0), SpinMax(0), SpinFlippedChance(false)
    , RotationMode(((Monocle::ParticleType::RotationModes)0)), ScaleOut(false), UseActualDeltaTime(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Source = copyFrom->Source;
    this->SourceChooser = copyFrom->SourceChooser;
    this->Color = copyFrom->Color;
    this->Color2 = copyFrom->Color2;
    this->ColorMode = copyFrom->ColorMode;
    this->FadeMode = copyFrom->FadeMode;
    this->SpeedMin = copyFrom->SpeedMin;
    this->SpeedMax = copyFrom->SpeedMax;
    this->SpeedMultiplier = copyFrom->SpeedMultiplier;
    this->Acceleration = copyFrom->Acceleration;
    this->Friction = copyFrom->Friction;
    this->Direction = copyFrom->Direction;
    this->DirectionRange = copyFrom->DirectionRange;
    this->LifeMin = copyFrom->LifeMin;
    this->LifeMax = copyFrom->LifeMax;
    this->Size = copyFrom->Size;
    this->SizeRange = copyFrom->SizeRange;
    this->RotationMode = copyFrom->RotationMode;
    this->SpinMin = copyFrom->SpinMin;
    this->SpinMax = copyFrom->SpinMax;
    this->SpinFlippedChance = copyFrom->SpinFlippedChance;
    this->ScaleOut = copyFrom->ScaleOut;
    this->UseActualDeltaTime = copyFrom->UseActualDeltaTime;
    ParticleType::AllTypes->Add(System::MakeSharedPtr(this));
}

Particle ParticleType::Create(Particle& particle, Microsoft::Xna::Framework::Vector2 position)
{
    return this->Create(System::Ref(particle), position, this->Direction);
}

Particle ParticleType::Create(Particle& particle, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color)
{
    return this->Create(System::Ref(particle), nullptr, position, this->Direction, color);
}

Particle ParticleType::Create(Particle& particle, Microsoft::Xna::Framework::Vector2 position, float direction)
{
    return this->Create(System::Ref(particle), nullptr, position, direction, this->Color);
}

Particle ParticleType::Create(Particle& particle, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, float direction)
{
    return this->Create(System::Ref(particle), nullptr, position, direction, color);
}

Particle ParticleType::Create(Particle& particle, System::SharedPtr<Entity> entity, Microsoft::Xna::Framework::Vector2 position, float direction, Microsoft::Xna::Framework::Color color)
{
    particle.Track = entity;
    particle.Type = System::MakeSharedPtr(this);
    particle.Active = true;
    particle.Position = position;
    if (this->SourceChooser != nullptr)
    {
        particle.Source = this->SourceChooser->Choose();
    }
    else if (this->Source != nullptr)
    {
        particle.Source = this->Source;
    }
    else
    {
        particle.Source = Draw::Particle;
    }
    if (this->SizeRange != 0.f)
    {
        particle.StartSize = (particle.Size = this->Size - this->SizeRange * 0.5f + Calc::NextFloat(Calc::Random, this->SizeRange));
    }
    else
    {
        particle.StartSize = (particle.Size = this->Size);
    }
    if (this->ColorMode == Monocle::ParticleType::ColorModes::Choose)
    {
        particle.StartColor = (particle.Color = Calc::Choose(Calc::Random, color, this->Color2));
    }
    else
    {
        particle.Color = color;
        particle.StartColor = color;
    }
    float num = direction - this->DirectionRange / 2.f + Calc::NextFloat(Calc::Random) * this->DirectionRange;
    particle.Speed = Calc::AngleToVector(num, Calc::Range(Calc::Random, this->SpeedMin, this->SpeedMax));
    particle.StartLife = (particle.Life = Calc::Range(Calc::Random, this->LifeMin, this->LifeMax));
    if (this->RotationMode == Monocle::ParticleType::RotationModes::Random)
    {
        particle.Rotation = Calc::NextAngle(Calc::Random);
    }
    else if (this->RotationMode == Monocle::ParticleType::RotationModes::SameAsDirection)
    {
        particle.Rotation = num;
    }
    else
    {
        particle.Rotation = 0.f;
    }
    particle.Spin = Calc::Range(Calc::Random, this->SpinMin, this->SpinMax);
    if (this->SpinFlippedChance)
    {
        particle.Spin *= (float)Calc::Choose(Calc::Random, 1, -1);
    }
    return particle;
}

ParticleType::~ParticleType()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void ParticleType::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Monocle::ParticleType::Source", this->Source);
    result.Add("Monocle::ParticleType::SourceChooser", this->SourceChooser);
    result.Add("Monocle::ParticleType::Color", this->Color);
    result.Add("Monocle::ParticleType::Color2", this->Color2);
    result.Add("Monocle::ParticleType::ColorMode", this->ColorMode);
    result.Add("Monocle::ParticleType::FadeMode", this->FadeMode);
    result.Add("Monocle::ParticleType::Acceleration", this->Acceleration);
    result.Add("Monocle::ParticleType::RotationMode", this->RotationMode);
}
#endif

} // namespace Monocle
