#include "AbsorbOrb.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/object_ext.h>
#include <system/math.h>
#include <cstdint>

#include "Tags.h"
#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Monocle/Atlas.h"
#include "GFX.h"
#include "BloomPoint.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1066963305u, ::Celeste::AbsorbOrb, ThisTypeBaseTypesInfo);

AbsorbOrb::AbsorbOrb(Microsoft::Xna::Framework::Vector2 position, System::SharedPtr<Monocle::Entity> into /* = nullptr*/, System::Nullable<Microsoft::Xna::Framework::Vector2> absorbTarget /* = nullptr*/)
    : duration(0), percent(0), consumeDelay(0), burstSpeed(0), alpha(1.f)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->AbsorbInto = into;
    this->AbsorbTarget = absorbTarget;
    this->Position = position;
    Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::FrozenUpdate));
    Monocle::Entity::set_Depth(-2000000);
    this->consumeDelay = 0.7f + Calc::NextFloat(Calc::Random) * 0.3f;
    this->burstSpeed = 80.f + Calc::NextFloat(Calc::Random) * 40.f;
    this->burstDirection = Calc::AngleToVector(Calc::NextFloat(Calc::Random) * 6.2831855f, 1.f);
    Monocle::Entity::Add(this->sprite = System::MakeObject<Image>(GFX::Game->idx_get(u"collectables/heartGem/orb")));
    this->sprite->CenterOrigin();
    Monocle::Entity::Add(this->bloom = System::MakeObject<BloomPoint>(1.f, 16.f));
}

void AbsorbOrb::Update()
{
    Monocle::Entity::Update();
    Microsoft::Xna::Framework::Vector2 vector = Microsoft::Xna::Framework::Vector2::get_Zero();
    bool flag = false;
    if (this->AbsorbInto != nullptr)
    {
        vector = this->AbsorbInto->get_Center();
        flag = (this->AbsorbInto->get_Scene() == nullptr || (System::ObjectExt::Is<Player>(this->AbsorbInto) && (System::AsCast<Celeste::Player>(this->AbsorbInto))->get_Dead()));
    }
    else if (this->AbsorbTarget != nullptr)
    {
        vector = this->AbsorbTarget.get_Value();
    }
    else
    {
        System::SharedPtr<Player> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        if (entity != nullptr)
        {
            vector = entity->get_Center();
        }
        flag = (entity == nullptr || entity->get_Scene() == nullptr || entity->get_Dead());
    }
    if (flag)
    {
        this->Position += this->burstDirection * this->burstSpeed * Engine::get_RawDeltaTime();
        this->burstSpeed = Calc::Approach(this->burstSpeed, 800.f, Engine::get_RawDeltaTime() * 200.f);
        this->sprite->Rotation = Calc::Angle(this->burstDirection);
        this->sprite->Scale = Microsoft::Xna::Framework::Vector2(System::Math::Min(2.f, 0.5f + this->burstSpeed * 0.02f), System::Math::Max(0.05f, 0.5f - this->burstSpeed * 0.004f));
        this->sprite->Color = Microsoft::Xna::Framework::Color::get_White() * (this->alpha = Calc::Approach(this->alpha, 0.f, Engine::get_DeltaTime()));
        return;
    }
    if (this->consumeDelay > 0.f)
    {
        this->Position += this->burstDirection * this->burstSpeed * Engine::get_RawDeltaTime();
        this->burstSpeed = Calc::Approach(this->burstSpeed, 0.f, Engine::get_RawDeltaTime() * 120.f);
        this->sprite->Rotation = Calc::Angle(this->burstDirection);
        this->sprite->Scale = Microsoft::Xna::Framework::Vector2(System::Math::Min(2.f, 0.5f + this->burstSpeed * 0.02f), System::Math::Max(0.05f, 0.5f - this->burstSpeed * 0.004f));
        this->consumeDelay -= Engine::get_RawDeltaTime();
        if (this->consumeDelay <= 0.f)
        {
            Microsoft::Xna::Framework::Vector2 position = this->Position;
            Microsoft::Xna::Framework::Vector2 vector2 = vector;
            Microsoft::Xna::Framework::Vector2 value = (position + vector2) / 2.f;
            Microsoft::Xna::Framework::Vector2 vector3 = Calc::Perpendicular(Calc::SafeNormalize((vector2 - position))) * (position - vector2).Length() * (0.05f + Calc::NextFloat(Calc::Random) * 0.45f);
            float value2 = vector2.X - position.X;
            float value3 = vector2.Y - position.Y;
            if ((System::Math::Abs(value2) > System::Math::Abs(value3) && System::Math::Sign(vector3.X) != System::Math::Sign(value2)) || (System::Math::Abs(value3) > System::Math::Abs(value3) && System::Math::Sign(vector3.Y) != System::Math::Sign(value3)))
            {
                vector3 *= -1.f;
            }
            this->curve = SimpleCurve(position, vector2, value + vector3);
            this->duration = 0.3f + Calc::NextFloat(Calc::Random, 0.25f);
            this->burstScale = this->sprite->Scale;
            return;
        }
    }
    else
    {
        this->curve.End = vector;
        if (this->percent >= 1.f)
        {
            Monocle::Entity::RemoveSelf();
        }
        this->percent = Calc::Approach(this->percent, 1.f, Engine::get_RawDeltaTime() / this->duration);
        float num = Ease::CubeIn(this->percent);
        this->Position = this->curve.GetPoint(num);
        float num2 = Calc::YoYo(num) * this->curve.GetLengthParametric(10);
        this->sprite->Scale = Microsoft::Xna::Framework::Vector2(System::Math::Min(2.f, 0.5f + num2 * 0.02f), System::Math::Max(0.05f, 0.5f - num2 * 0.004f));
        this->sprite->Color = Microsoft::Xna::Framework::Color::get_White() * (1.f - num);
        this->sprite->Rotation = Calc::Angle(this->Position, this->curve.GetPoint(Ease::CubeIn(this->percent + 0.01f)));
    }
}

AbsorbOrb::~AbsorbOrb()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void AbsorbOrb::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::AbsorbOrb::AbsorbInto", this->AbsorbInto);
    result.Add("Celeste::AbsorbOrb::AbsorbTarget", this->AbsorbTarget);
    result.Add("Celeste::AbsorbOrb::curve", this->curve);
    result.Add("Celeste::AbsorbOrb::burstDirection", this->burstDirection);
    result.Add("Celeste::AbsorbOrb::burstScale", this->burstScale);
    result.Add("Celeste::AbsorbOrb::sprite", this->sprite);
    result.Add("Celeste::AbsorbOrb::bloom", this->bloom);
}
#endif

} // namespace Celeste
