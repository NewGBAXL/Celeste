#include "Trigger.h"

#include <system/scope_guard.h>

#include "Player.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Collider.h"
#include "Monocle/Calc.h"
#include "EntityData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(4218258255u, ::Celeste::Trigger, ThisTypeBaseTypesInfo);

bool Trigger::get_PlayerIsInside()
{
    return pr_PlayerIsInside;
}

void Trigger::set_PlayerIsInside(bool value)
{
    pr_PlayerIsInside = value;
}

Trigger::Trigger(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Entity(data->Position + offset), pr_PlayerIsInside(false), Triggered(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Collider(System::MakeObject<Hitbox>((float)data->Width, (float)data->Height, 0.f, 0.f));
    this->Visible = false;
}

void Trigger::OnEnter(System::SharedPtr<Player> player)
{
    this->set_PlayerIsInside(true);
}

void Trigger::OnStay(System::SharedPtr<Player> player)
{
}

void Trigger::OnLeave(System::SharedPtr<Player> player)
{
    this->set_PlayerIsInside(false);
}

float Trigger::GetPositionLerp(System::SharedPtr<Player> player, Trigger::PositionModes mode)
{
    switch (mode)
    {
        default: 
            return 1.f;
        
        case Celeste::Trigger::PositionModes::HorizontalCenter:
            return System::Math::Min(Calc::ClampedMap(player->get_CenterX(), Monocle::Entity::get_Left(), Monocle::Entity::get_CenterX(), 0.f, 1.f), Calc::ClampedMap(player->get_CenterX(), Monocle::Entity::get_Right(), Monocle::Entity::get_CenterX(), 0.f, 1.f));
        
        case Celeste::Trigger::PositionModes::VerticalCenter:
            return System::Math::Min(Calc::ClampedMap(player->get_CenterY(), Monocle::Entity::get_Top(), Monocle::Entity::get_CenterY(), 0.f, 1.f), Calc::ClampedMap(player->get_CenterY(), Monocle::Entity::get_Bottom(), Monocle::Entity::get_CenterY(), 0.f, 1.f));
        
        case Celeste::Trigger::PositionModes::TopToBottom:
            return Calc::ClampedMap(player->get_CenterY(), Monocle::Entity::get_Top(), Monocle::Entity::get_Bottom(), 0.f, 1.f);
        
        case Celeste::Trigger::PositionModes::BottomToTop:
            return Calc::ClampedMap(player->get_CenterY(), Monocle::Entity::get_Bottom(), Monocle::Entity::get_Top(), 0.f, 1.f);
        
        case Celeste::Trigger::PositionModes::LeftToRight:
            return Calc::ClampedMap(player->get_CenterX(), Monocle::Entity::get_Left(), Monocle::Entity::get_Right(), 0.f, 1.f);
        
        case Celeste::Trigger::PositionModes::RightToLeft:
            return Calc::ClampedMap(player->get_CenterX(), Monocle::Entity::get_Right(), Monocle::Entity::get_Left(), 0.f, 1.f);
        
    }
}

Trigger::~Trigger()
{
}

} // namespace Celeste
