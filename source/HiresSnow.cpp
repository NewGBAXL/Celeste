#include "HiresSnow.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/nullable.h>
#include <system/math.h>
#include <cstdint>

#include "ScreenWipe.h"
#include "OVR.h"
#include "Monocle/VirtualTexture.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2134709695u, ::Celeste::HiresSnow::Particle, ThisTypeBaseTypesInfo);

void HiresSnow::Particle::Reset(Microsoft::Xna::Framework::Vector2 direction)
{
    float num = Calc::NextFloat(Calc::Random);
    num *= num * num * num;
    (*this).Scale = Calc::Map(num, 0.f, 1.f, 0.05f, 0.8f);
    (*this).Speed = (*this).Scale * (float)Calc::Range(Calc::Random, 2500, 5000);
    if (direction.X < 0.f)
    {
        (*this).Position = Microsoft::Xna::Framework::Vector2((float)(Engine::get_Width() + 128), Calc::NextFloat(Calc::Random, (float)Engine::get_Height()));
    }
    else if (direction.X > 0.f)
    {
        (*this).Position = Microsoft::Xna::Framework::Vector2(-128.f, Calc::NextFloat(Calc::Random, (float)Engine::get_Height()));
    }
    else if (direction.Y > 0.f)
    {
        (*this).Position = Microsoft::Xna::Framework::Vector2(Calc::NextFloat(Calc::Random, (float)Engine::get_Width()), -128.f);
    }
    else if (direction.Y < 0.f)
    {
        (*this).Position = Microsoft::Xna::Framework::Vector2(Calc::NextFloat(Calc::Random, (float)Engine::get_Width()), (float)(Engine::get_Height() + 128));
    }
    (*this).Sin = Calc::NextFloat(Calc::Random, 6.2831855f);
    (*this).Rotation = Calc::NextFloat(Calc::Random, 6.2831855f);
    (*this).Color = Microsoft::Xna::Framework::Color::Lerp(Microsoft::Xna::Framework::Color::get_White(), Microsoft::Xna::Framework::Color::get_Transparent(), num * 0.8f);
}

HiresSnow::Particle::Particle() : Scale(0), Speed(0), Sin(0), Rotation(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void HiresSnow::Particle::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::HiresSnow::Particle::Position", this->Position);
    result.Add("Celeste::HiresSnow::Particle::Color", this->Color);
}
#endif


RTTI_INFO_IMPL_HASH(1613293689u, ::Celeste::HiresSnow, ThisTypeBaseTypesInfo);

HiresSnow::HiresSnow(float overlayAlpha /* = 0.45f*/) : Alpha(1.f), ParticleAlpha(1.f)
    , Direction(Microsoft::Xna::Framework::Vector2(-1.f, 0.f)), timer(0), overlayAlpha(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->overlayAlpha = overlayAlpha;
    this->overlay = OVR::Atlas->idx_get(u"overlay");
    this->snow = OVR::Atlas->idx_get(u"snow")->GetSubtexture(1, 1, 254, 254, nullptr);
    this->particles = System::MakeArray<Celeste::HiresSnow::Particle>(50);
    this->Reset();
}

void HiresSnow::Reset()
{
    for (int32_t i = 0; i < this->particles->get_Length(); i++)
    {
        this->particles[i].Reset(this->Direction);
        this->particles[i].Position.X = Calc::NextFloat(Calc::Random, (float)Engine::get_Width());
        this->particles[i].Position.Y = Calc::NextFloat(Calc::Random, (float)Engine::get_Height());
    }
}

void HiresSnow::Update(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Renderer::Update(scene);
    if (this->AttachAlphaTo != nullptr)
    {
        this->Alpha = this->AttachAlphaTo->Percent;
    }
    for (int32_t i = 0; i < this->particles->get_Length(); i++)
    {
        System::ArrayPtr<HiresSnow::Particle> array = this->particles;
        int32_t num = i;
        array[num].Position = array[num].Position + this->Direction * this->particles[i].Speed * Engine::get_DeltaTime();
        System::ArrayPtr<HiresSnow::Particle> array2 = this->particles;
        int32_t num2 = i;
        array2[num2].Position.Y = array2[num2].Position.Y + (float)System::Math::Sin((double)this->particles[i].Sin) * 100.f * Engine::get_DeltaTime();
        System::ArrayPtr<HiresSnow::Particle> array3 = this->particles;
        int32_t num3 = i;
        array3[num3].Sin = array3[num3].Sin + Engine::get_DeltaTime();
        if (this->particles[i].Position.X < -128.f || this->particles[i].Position.X > (float)(Engine::get_Width() + 128) || this->particles[i].Position.Y < -128.f || this->particles[i].Position.Y > (float)(Engine::get_Height() + 128))
        {
            this->particles[i].Reset(this->Direction);
        }
    }
    this->timer += Engine::get_DeltaTime();
}

void HiresSnow::Render(System::SharedPtr<Monocle::Scene> scene)
{
    float num = Calc::Clamp(this->Direction.Length(), 0.f, 20.f);
    float num2 = 0.f;
    Microsoft::Xna::Framework::Vector2 one = Microsoft::Xna::Framework::Vector2::get_One();
    bool flag = num > 1.f;
    if (flag)
    {
        num2 = Calc::Angle(this->Direction);
        one = Microsoft::Xna::Framework::Vector2(num, 0.2f + (1.f - num / 20.f) * 0.8f);
    }
    Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, Microsoft::Xna::Framework::Graphics::BlendState::Additive, Microsoft::Xna::Framework::Graphics::SamplerState::LinearWrap, nullptr, nullptr, nullptr, Engine::ScreenMatrix);
    float num3 = this->Alpha * this->ParticleAlpha;
    for (int32_t i = 0; i < this->particles->get_Length(); i++)
    {
        Microsoft::Xna::Framework::Color color = this->particles[i].Color;
        float rotation = this->particles[i].Rotation;
        if (num3 < 1.f)
        {
            color *= num3;
        }
        this->snow->DrawCentered(this->particles[i].Position, color, one * this->particles[i].Scale, flag ? num2 : rotation);
    }
    float num4 = System::Math::Modulus(this->timer * 32.f,(float)this->overlay->get_Width());
    float num5 = System::Math::Modulus(this->timer * 20.f,(float)this->overlay->get_Height());
    Microsoft::Xna::Framework::Color color2 = Microsoft::Xna::Framework::Color::get_White() * (this->Alpha * this->overlayAlpha);
    Draw::get_SpriteBatch()->Draw(this->overlay->get_Texture()->Texture, Microsoft::Xna::Framework::Vector2::get_Zero(), System::Nullable<Microsoft::Xna::Framework::Rectangle>(Microsoft::Xna::Framework::Rectangle(-(int32_t)num4, -(int32_t)num5, 1920, 1080)), color2);
    Draw::get_SpriteBatch()->End();
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void HiresSnow::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Renderer::GetSharedMembers(result);
    
    result.Add("Celeste::HiresSnow::Direction", this->Direction);
    result.Add("Celeste::HiresSnow::AttachAlphaTo", this->AttachAlphaTo);
    result.Add("Celeste::HiresSnow::particles", this->particles);
    result.Add("Celeste::HiresSnow::overlay", this->overlay);
    result.Add("Celeste::HiresSnow::snow", this->snow);
}
#endif

} // namespace Celeste
