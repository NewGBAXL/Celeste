#include "RotateSpinner.h"

#include <system/scope_guard.h>
#include <system/func.h>
#include <functional>

#include "StaticMover.h"
#include "Solid.h"
#include "PlayerDeadBody.h"
#include "PlayerCollider.h"
#include "Player.h"
#include "Monocle/Scene.h"
#include "Monocle/Engine.h"
#include "Monocle/Collider.h"
#include "Monocle/Circle.h"
#include "Monocle/Calc.h"
#include "Level.h"
#include "JumpThru.h"
#include "EntityData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(609529301u, ::Celeste::RotateSpinner, ThisTypeBaseTypesInfo);

const float RotateSpinner::RotationTime = 1.8f;

float RotateSpinner::get_Angle()
{
    return Microsoft::Xna::Framework::MathHelper::Lerp(4.712389f, -1.5707964f, this->Easer(this->rotationPercent));
}

bool RotateSpinner::get_Clockwise()
{
    return pr_Clockwise;
}

void RotateSpinner::set_Clockwise(bool value)
{
    pr_Clockwise = value;
}

void RotateSpinner::_anonymous_method_0(System::SharedPtr<RotateSpinner> self, Microsoft::Xna::Framework::Vector2 v)
{
    this->center += v;
    this->Position += v;
}

void RotateSpinner::_anonymous_method_1(System::SharedPtr<RotateSpinner> self)
{
    this->fallOutOfScreen = true;
}

RotateSpinner::RotateSpinner(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Entity(data->Position + offset), pr_Clockwise(false), Moving(true), rotationPercent(0), length(0)
    , fallOutOfScreen(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Depth(-50);
    this->center = data->Nodes[0] + offset;
    this->set_Clockwise(data->Bool(u"clockwise", false));
    Monocle::Entity::set_Collider(System::MakeObject<Circle>(6.f, 0.f, 0.f));
    Monocle::Entity::Add(System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&RotateSpinner::OnPlayer, this)), nullptr, nullptr));
    auto self = System::SharedPtr<RotateSpinner>(this);
    Monocle::Entity::Add([&]{ auto tmp_0 = System::MakeObject<StaticMover>(); tmp_0->SolidChecker = (static_cast<std::function<bool(System::SharedPtr<Solid> s)>>([self](System::SharedPtr<Solid> s) -> bool
    {
        return s->CollidePoint(self->center);
    })); tmp_0->JumpThruChecker = (static_cast<std::function<bool(System::SharedPtr<JumpThru> jt)>>([self](System::SharedPtr<JumpThru> jt) -> bool
    {
        return jt->CollidePoint(self->center);
    })); tmp_0->OnMove = std::bind(&RotateSpinner::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1); tmp_0->OnDestroy = std::bind(&RotateSpinner::_anonymous_method_1, this, System::MakeSharedPtr(this)); return tmp_0; }());
    float num = Calc::Angle(this->center, this->Position);
    num = Calc::WrapAngle(num);
    this->rotationPercent = this->EaserInverse(Calc::Percent(num, -1.5707964f, 4.712389f));
    this->length = (this->Position - this->center).Length();
    this->Position = this->center + Calc::AngleToVector(this->get_Angle(), this->length);
}

float RotateSpinner::Easer(float v)
{
    return v;
}

float RotateSpinner::EaserInverse(float v)
{
    return v;
}

void RotateSpinner::Update()
{
    Monocle::Entity::Update();
    if (this->Moving)
    {
        if (this->get_Clockwise())
        {
            this->rotationPercent -= Engine::get_DeltaTime() / 1.8f;
            this->rotationPercent += 1.f;
        }
        else
        {
            this->rotationPercent += Engine::get_DeltaTime() / 1.8f;
        }
        this->rotationPercent = System::Math::Modulus(this->rotationPercent,1.f);
        this->Position = this->center + Calc::AngleToVector(this->get_Angle(), this->length);
    }
    if (this->fallOutOfScreen)
    {
        this->center.Y = this->center.Y + 160.f * Engine::get_DeltaTime();
        if (Monocle::Entity::get_Y() > (float)((System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->get_Bounds().get_Bottom() + 32))
        {
            Monocle::Entity::RemoveSelf();
        }
    }
}

void RotateSpinner::OnPlayer(System::SharedPtr<Player> player)
{
    if (player->Die(Calc::SafeNormalize((player->Position - this->Position)), false, true) != nullptr)
    {
        this->Moving = false;
    }
}

RotateSpinner::~RotateSpinner()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void RotateSpinner::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::RotateSpinner::center", this->center);
}
#endif

} // namespace Celeste
