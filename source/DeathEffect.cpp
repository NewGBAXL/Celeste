#include "DeathEffect.h"

#include <system/shared_ptr.h>
#include <system/math.h>
#include <cstdint>

#include "Monocle/MTexture.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "GFX.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(981461788u, ::Celeste::DeathEffect, ThisTypeBaseTypesInfo);

DeathEffect::DeathEffect(Microsoft::Xna::Framework::Color color, System::Nullable<Microsoft::Xna::Framework::Vector2> offset /* = nullptr*/)
    : Component(true, true), Percent(0), Duration(0.834f)
{
    this->Color = color;
    this->Position = ((offset != nullptr) ? offset.get_Value() : Microsoft::Xna::Framework::Vector2::get_Zero());
    this->Percent = 0.f;
}

void DeathEffect::Update()
{
    Monocle::Component::Update();
    if (this->Percent > 1.f)
    {
        Monocle::Component::RemoveSelf();
        if (this->OnEnd != nullptr)
        {
            this->OnEnd();
        }
    }
    this->Percent = Calc::Approach(this->Percent, 1.f, Engine::get_DeltaTime() / this->Duration);
    if (this->OnUpdate != nullptr)
    {
        this->OnUpdate(this->Percent);
    }
}

void DeathEffect::Render()
{
    DeathEffect::Draw(Monocle::Component::get_Entity()->Position + this->Position, this->Color, this->Percent);
}

void DeathEffect::Draw(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, float ease)
{
    Microsoft::Xna::Framework::Color color2 = (System::Math::Modulus(System::Math::Floor((double)(ease * 10.f)),2.0) == 0.0) ? color : Microsoft::Xna::Framework::Color::get_White();
    System::SharedPtr<MTexture> mtexture = GFX::Game->idx_get(u"characters/player/hair00");
    float num = (ease < 0.5f) ? (0.5f + ease) : Ease::CubeOut(1.f - (ease - 0.5f) * 2.f);
    for (int32_t i = 0; i < 8; i++)
    {
        Microsoft::Xna::Framework::Vector2 value = Calc::AngleToVector(((float)i / 8.f + ease * 0.25f) * 6.2831855f, Ease::CubeOut(ease) * 24.f);
        mtexture->DrawCentered(position + value + Microsoft::Xna::Framework::Vector2(-1.f, 0.f), Microsoft::Xna::Framework::Color::get_Black(), Microsoft::Xna::Framework::Vector2(num, num));
        mtexture->DrawCentered(position + value + Microsoft::Xna::Framework::Vector2(1.f, 0.f), Microsoft::Xna::Framework::Color::get_Black(), Microsoft::Xna::Framework::Vector2(num, num));
        mtexture->DrawCentered(position + value + Microsoft::Xna::Framework::Vector2(0.f, -1.f), Microsoft::Xna::Framework::Color::get_Black(), Microsoft::Xna::Framework::Vector2(num, num));
        mtexture->DrawCentered(position + value + Microsoft::Xna::Framework::Vector2(0.f, 1.f), Microsoft::Xna::Framework::Color::get_Black(), Microsoft::Xna::Framework::Vector2(num, num));
    }
    for (int32_t j = 0; j < 8; j++)
    {
        Microsoft::Xna::Framework::Vector2 value2 = Calc::AngleToVector(((float)j / 8.f + ease * 0.25f) * 6.2831855f, Ease::CubeOut(ease) * 24.f);
        mtexture->DrawCentered(position + value2, color2, Microsoft::Xna::Framework::Vector2(num, num));
    }
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void DeathEffect::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Component::GetSharedMembers(result);
    
    result.Add("Celeste::DeathEffect::Position", this->Position);
    result.Add("Celeste::DeathEffect::Color", this->Color);
    result.Add("Celeste::DeathEffect::OnUpdate", this->OnUpdate);
    result.Add("Celeste::DeathEffect::OnEnd", this->OnEnd);
}
#endif

} // namespace Celeste
