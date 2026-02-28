#include "Monocle/Particle.h"

#include "Monocle/VirtualTexture.h"
#include "Monocle/ParticleType.h"
#include "Monocle/MTexture.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Calc.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(3196527487u, ::Monocle::Particle, ThisTypeBaseTypesInfo);

bool Particle::SimulateFor(float duration)
{
    if (duration > (*this).Life)
    {
        (*this).Life = 0.f;
        (*this).Active = false;
        return false;
    }
    float num = Engine::TimeRate * ((float)Engine::get_Instance()->get_TargetElapsedTime().get_Milliseconds() / 1000.f);
    if (num > 0.f)
    {
        for (float num2 = 0.f; num2 < duration; num2 += num)
        {
            (*this).Update(System::Nullable<float>(num));
        }
    }
    return true;
}

void Particle::Update(System::Nullable<float> delta /* = nullptr*/)
{
    float num;
    if (delta != nullptr)
    {
        num = delta.get_Value();
    }
    else
    {
        num = ((*this).Type->UseActualDeltaTime ? Engine::get_RawDeltaTime() : Engine::get_DeltaTime());
    }
    float num2 = (*this).Life / (*this).StartLife;
    (*this).Life -= num;
    if ((*this).Life <= 0.f)
    {
        (*this).Active = false;
        return;
    }
    if ((*this).Type->RotationMode == Monocle::ParticleType::RotationModes::SameAsDirection)
    {
        if ((*this).Speed != Microsoft::Xna::Framework::Vector2::get_Zero())
        {
            (*this).Rotation = Calc::Angle((*this).Speed);
        }
    }
    else
    {
        (*this).Rotation += (*this).Spin * num;
    }
    float num3;
    if ((*this).Type->FadeMode == Monocle::ParticleType::FadeModes::Linear)
    {
        num3 = num2;
    }
    else if ((*this).Type->FadeMode == Monocle::ParticleType::FadeModes::Late)
    {
        num3 = System::Math::Min(1.f, num2 / 0.25f);
    }
    else if ((*this).Type->FadeMode == Monocle::ParticleType::FadeModes::InAndOut)
    {
        if (num2 > 0.75f)
        {
            num3 = 1.f - (num2 - 0.75f) / 0.25f;
        }
        else if (num2 < 0.25f)
        {
            num3 = num2 / 0.25f;
        }
        else
        {
            num3 = 1.f;
        }
    }
    else
    {
        num3 = 1.f;
    }
    if (num3 == 0.f)
    {
        (*this).Color = Microsoft::Xna::Framework::Color::get_Transparent();
    }
    else
    {
        if ((*this).Type->ColorMode == Monocle::ParticleType::ColorModes::Static)
        {
            (*this).Color = (*this).StartColor;
        }
        else if ((*this).Type->ColorMode == Monocle::ParticleType::ColorModes::Fade)
        {
            (*this).Color = Microsoft::Xna::Framework::Color::Lerp((*this).Type->Color2, (*this).StartColor, num2);
        }
        else if ((*this).Type->ColorMode == Monocle::ParticleType::ColorModes::Blink)
        {
            (*this).Color = (Calc::BetweenInterval((*this).Life, 0.1f) ? (*this).StartColor : (*this).Type->Color2);
        }
        else if ((*this).Type->ColorMode == Monocle::ParticleType::ColorModes::Choose)
        {
            (*this).Color = (*this).StartColor;
        }
        if (num3 < 1.f)
        {
            (*this).Color *= num3;
        }
    }
    (*this).Position += (*this).Speed * num;
    (*this).Speed += (*this).Type->Acceleration * num;
    (*this).Speed = Calc::Approach((*this).Speed, Microsoft::Xna::Framework::Vector2::get_Zero(), (*this).Type->Friction * num);
    if ((*this).Type->SpeedMultiplier != 1.f)
    {
        (*this).Speed *= (float)System::Math::Pow((double)(*this).Type->SpeedMultiplier, (double)num);
    }
    if ((*this).Type->ScaleOut)
    {
        (*this).Size = (*this).StartSize * Ease::CubeOut(num2);
    }
}

void Particle::Render()
{
    Microsoft::Xna::Framework::Vector2 vector((float)((int32_t)(*this).Position.X), (float)((int32_t)(*this).Position.Y));
    if ((*this).Track != nullptr)
    {
        vector += (*this).Track->Position;
    }
    Draw::get_SpriteBatch()->Draw((*this).Source->get_Texture()->Texture, vector, System::Nullable<Microsoft::Xna::Framework::Rectangle>((*this).Source->get_ClipRect()), (*this).Color, (*this).Rotation, (*this).Source->get_Center(), (*this).Size, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void Particle::Render(float alpha)
{
    Microsoft::Xna::Framework::Vector2 vector((float)((int32_t)(*this).Position.X), (float)((int32_t)(*this).Position.Y));
    if ((*this).Track != nullptr)
    {
        vector += (*this).Track->Position;
    }
    Draw::get_SpriteBatch()->Draw((*this).Source->get_Texture()->Texture, vector, System::Nullable<Microsoft::Xna::Framework::Rectangle>((*this).Source->get_ClipRect()), (*this).Color * alpha, (*this).Rotation, (*this).Source->get_Center(), (*this).Size, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

Particle::Particle() : Active(false), Size(0), StartSize(0), Life(0), StartLife(0), ColorSwitch(0), Rotation(0)
    , Spin(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Particle::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Monocle::Particle::Track", this->Track);
    result.Add("Monocle::Particle::Type", this->Type);
    result.Add("Monocle::Particle::Source", this->Source);
    result.Add("Monocle::Particle::Color", this->Color);
    result.Add("Monocle::Particle::StartColor", this->StartColor);
    result.Add("Monocle::Particle::Position", this->Position);
    result.Add("Monocle::Particle::Speed", this->Speed);
}
#endif

} // namespace Monocle
