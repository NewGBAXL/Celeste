#include "DustTrackSpinner.h"

#include <system/scope_guard.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator.h>

#include "Solid.h"
#include "Player.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/Entity.h"
#include "Monocle/Calc.h"
#include "Level.h"
#include "EntityData.h"
#include "DustStaticSpinner.h"
#include "DustGraphic.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(34441097u, ::Celeste::DustTrackSpinner, ThisTypeBaseTypesInfo);

DustTrackSpinner::DustTrackSpinner(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : TrackSpinner(data, offset)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->dusty = System::MakeObject<DustGraphic>(true, false, false));
    this->dusty->EyeDirection = (this->dusty->EyeTargetDirection = Calc::SafeNormalize((Celeste::TrackSpinner::get_End() - Celeste::TrackSpinner::get_Start())));
    this->dusty->OnEstablish = System::Delegate<void()>(&DustTrackSpinner::Establish, this);
    Celeste::TrackSpinner::set_Depth(-50);
}

void DustTrackSpinner::Establish()
{
    Microsoft::Xna::Framework::Vector2 vector = Calc::SafeNormalize((Celeste::TrackSpinner::get_End() - Celeste::TrackSpinner::get_Start()));
    Microsoft::Xna::Framework::Vector2 vector2(-vector.Y, vector.X);
    bool flag = Celeste::TrackSpinner::get_Scene()->CollideCheck<System::SharedPtr<Solid> >(Microsoft::Xna::Framework::Rectangle((int32_t)(Celeste::TrackSpinner::get_X() + vector2.X * 4.f) - 2, (int32_t)(Celeste::TrackSpinner::get_Y() + vector2.Y * 4.f) - 2, 4, 4));
    if (!flag)
    {
        vector2 = -vector2;
        flag = Celeste::TrackSpinner::get_Scene()->CollideCheck<System::SharedPtr<Solid> >(Microsoft::Xna::Framework::Rectangle((int32_t)(Celeste::TrackSpinner::get_X() + vector2.X * 4.f) - 2, (int32_t)(Celeste::TrackSpinner::get_Y() + vector2.Y * 4.f) - 2, 4, 4));
    }
    if (flag)
    {
        float num = (Celeste::TrackSpinner::get_End() - Celeste::TrackSpinner::get_Start()).Length();
        int32_t num2 = 8;
        while ((float)num2 < num && flag)
        {
            flag = (flag && Celeste::TrackSpinner::get_Scene()->CollideCheck<System::SharedPtr<Solid> >(Microsoft::Xna::Framework::Rectangle((int32_t)(Celeste::TrackSpinner::get_X() + vector2.X * 4.f + vector.X * (float)num2) - 2, (int32_t)(Celeste::TrackSpinner::get_Y() + vector2.Y * 4.f + vector.Y * (float)num2) - 2, 4, 4)));
            num2 += 8;
        }
        if (flag)
        {
            System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<DustGraphic::Node>>> list;
            if (vector2.X < 0.f)
            {
                list = this->dusty->LeftNodes;
            }
            else if (vector2.X > 0.f)
            {
                list = this->dusty->RightNodes;
            }
            else if (vector2.Y < 0.f)
            {
                list = this->dusty->TopNodes;
            }
            else if (vector2.Y > 0.f)
            {
                list = this->dusty->BottomNodes;
            }
            if (list != nullptr)
            {
                auto node_enumerator = (list)->GetEnumerator();
                while (node_enumerator->MoveNext())
                {
                    auto&& node = node_enumerator->get_Current();
                    
                    node->Enabled = false;
                }
            }
            this->outwards = -vector2;
            this->dusty->Position -= vector2;
            this->dusty->EyeDirection = (this->dusty->EyeTargetDirection = Calc::AngleToVector(Calc::AngleLerp(Calc::Angle(this->outwards), this->Up ? (this->Angle + 3.1415927f) : this->Angle, 0.3f), 1.f));
        }
    }
}

void DustTrackSpinner::Update()
{
    Celeste::TrackSpinner::Update();
    if (this->Moving && this->PauseTimer < 0.f && Celeste::TrackSpinner::get_Scene()->OnInterval(0.02f))
    {
        Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->ParticlesBG->Emit(DustStaticSpinner::P_Move, 1, this->Position, Microsoft::Xna::Framework::Vector2::get_One() * 4.f);
    }
}

void DustTrackSpinner::OnPlayer(System::SharedPtr<Player> player)
{
    Celeste::TrackSpinner::OnPlayer(player);
    this->dusty->OnHitPlayer();
}

void DustTrackSpinner::OnTrackEnd()
{
    if (this->outwards != Microsoft::Xna::Framework::Vector2::get_Zero())
    {
        this->dusty->EyeTargetDirection = Calc::AngleToVector(Calc::AngleLerp(Calc::Angle(this->outwards), this->Up ? (this->Angle + 3.1415927f) : this->Angle, 0.3f), 1.f);
        return;
    }
    this->dusty->EyeTargetDirection = Calc::AngleToVector(this->Up ? (this->Angle + 3.1415927f) : this->Angle, 1.f);
    this->dusty->EyeFlip = -this->dusty->EyeFlip;
}

DustTrackSpinner::~DustTrackSpinner()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void DustTrackSpinner::GetSharedMembers(System::Object::shared_members_type& result) const
{
    TrackSpinner::GetSharedMembers(result);
    
    result.Add("Celeste::DustTrackSpinner::dusty", this->dusty);
    result.Add("Celeste::DustTrackSpinner::outwards", this->outwards);
}
#endif

} // namespace Celeste
