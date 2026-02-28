#include "TrackSpinner.h"

#include <system/scope_guard.h>

#include "PlayerDeadBody.h"
#include "PlayerCollider.h"
#include "Player.h"
#include "Monocle/Scene.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/ColliderList.h"
#include "Monocle/Collider.h"
#include "Monocle/Circle.h"
#include "Monocle/Calc.h"
#include "EntityData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1149559063u, ::Celeste::TrackSpinner, ThisTypeBaseTypesInfo);

System::ArrayPtr<float> TrackSpinner::PauseTimes;
System::ArrayPtr<float> TrackSpinner::MoveTimes;

TrackSpinner::__StaticConstructor__ TrackSpinner::s_constructor__;

Microsoft::Xna::Framework::Vector2 TrackSpinner::get_Start()
{
    return pr_Start;
}

void TrackSpinner::set_Start(Microsoft::Xna::Framework::Vector2 value)
{
    pr_Start = value;
}

Microsoft::Xna::Framework::Vector2 TrackSpinner::get_End()
{
    return pr_End;
}

void TrackSpinner::set_End(Microsoft::Xna::Framework::Vector2 value)
{
    pr_End = value;
}

float TrackSpinner::get_Percent()
{
    return pr_Percent;
}

void TrackSpinner::set_Percent(float value)
{
    pr_Percent = value;
}

TrackSpinner::TrackSpinner(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : pr_Percent(0), Up(true), PauseTimer(0), Speed(((Celeste::TrackSpinner::Speeds)0)), Moving(true), Angle(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Collider(System::MakeObject<ColliderList>(System::MakeArray<System::SharedPtr<Monocle::Collider>>({System::MakeObject<Circle>(6.f, 0.f, 0.f), System::MakeObject<Hitbox>(16.f, 4.f, -8.f, -3.f)})));
    Monocle::Entity::Add(System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&TrackSpinner::OnPlayer, this)), nullptr, nullptr));
    this->set_Start(data->Position + offset);
    this->set_End(data->Nodes[0] + offset);
    this->Speed = data->Enum<TrackSpinner::Speeds>(u"speed", Celeste::TrackSpinner::Speeds::Normal);
    this->Angle = Calc::Angle((this->get_Start() - this->get_End()));
    this->set_Percent((data->Bool(u"startCenter", false) ? 0.5f : 0.f));
    if (this->get_Percent() == 1.f)
    {
        this->Up = false;
    }
    this->UpdatePosition();
}

void TrackSpinner::UpdatePosition()
{
    this->Position = Microsoft::Xna::Framework::Vector2::Lerp(this->get_Start(), this->get_End(), Ease::SineInOut(this->get_Percent()));
}

void TrackSpinner::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Awake(scene);
    this->OnTrackStart();
}

void TrackSpinner::Update()
{
    Monocle::Entity::Update();
    if (this->Moving)
    {
        if (this->PauseTimer > 0.f)
        {
            this->PauseTimer -= Engine::get_DeltaTime();
            if (this->PauseTimer <= 0.f)
            {
                this->OnTrackStart();
                return;
            }
        }
        else
        {
            this->set_Percent(Calc::Approach(this->get_Percent(), (float)(this->Up ? 1 : 0), Engine::get_DeltaTime() / TrackSpinner::MoveTimes[(int32_t)this->Speed]));
            this->UpdatePosition();
            if ((this->Up && this->get_Percent() == 1.f) || (!this->Up && this->get_Percent() == 0.f))
            {
                this->Up = !this->Up;
                this->PauseTimer = TrackSpinner::PauseTimes[(int32_t)this->Speed];
                this->OnTrackEnd();
            }
        }
    }
}

void TrackSpinner::OnPlayer(System::SharedPtr<Player> player)
{
    if (player->Die(Calc::SafeNormalize((player->Position - this->Position)), false, true) != nullptr)
    {
        this->Moving = false;
    }
}

void TrackSpinner::OnTrackStart()
{
}

void TrackSpinner::OnTrackEnd()
{
}

TrackSpinner::__StaticConstructor__::__StaticConstructor__()
{
    PauseTimes = System::MakeArray<float>({0.3f, 0.2f, 0.6f});
    MoveTimes = System::MakeArray<float>({0.9f, 0.4f, 0.3f});
}

TrackSpinner::~TrackSpinner()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void TrackSpinner::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::TrackSpinner::Speed", this->Speed);
    result.Add("Celeste::TrackSpinner::pr_Start", this->pr_Start);
    result.Add("Celeste::TrackSpinner::pr_End", this->pr_End);
}
#endif

} // namespace Celeste
