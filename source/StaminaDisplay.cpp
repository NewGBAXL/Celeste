#include "StaminaDisplay.h"

#include "Player.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Calc.h"
#include "Level.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2193829500u, ::Celeste::StaminaDisplay, ThisTypeBaseTypesInfo);

StaminaDisplay::StaminaDisplay() : Component(true, false), drawStamina(0), displayTimer(0)
{
}

void StaminaDisplay::Added(System::SharedPtr<Monocle::Entity> entity)
{
    Monocle::Component::Added(entity);
    this->level = Monocle::Component::SceneAs<System::SharedPtr<Level> >();
    this->player = Monocle::Component::EntityAs<System::SharedPtr<Player> >();
    this->drawStamina = this->player->Stamina;
}

void StaminaDisplay::Update()
{
    Monocle::Component::Update();
    this->drawStamina = Calc::Approach(this->drawStamina, this->player->Stamina, 300.f * Engine::get_DeltaTime());
    if (this->drawStamina < 110.f && this->drawStamina > 0.f)
    {
        this->displayTimer = 0.75f;
        return;
    }
    if (this->displayTimer > 0.f)
    {
        this->displayTimer -= Engine::get_DeltaTime();
    }
}

void StaminaDisplay::RenderHUD()
{
    if (this->displayTimer > 0.f)
    {
        Microsoft::Xna::Framework::Vector2 vector = this->level->Camera->CameraToScreen(this->player->Position + Microsoft::Xna::Framework::Vector2(0.f, -18.f)) * 6.f;
        Microsoft::Xna::Framework::Color color;
        if (this->drawStamina < 20.f)
        {
            color = Microsoft::Xna::Framework::Color::get_Red();
        }
        else
        {
            color = Microsoft::Xna::Framework::Color::get_Lime();
        }
        Draw::Rect(vector.X - 48.f - 1.f, vector.Y - 6.f - 1.f, 98.f, 14.f, Microsoft::Xna::Framework::Color::get_Black());
        Draw::Rect(vector.X - 48.f, vector.Y - 6.f, 96.f * (this->drawStamina / 110.f), 12.f, color);
    }
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void StaminaDisplay::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Component::GetSharedMembers(result);
    
    result.Add("Celeste::StaminaDisplay::player", this->player);
    result.Add("Celeste::StaminaDisplay::level", this->level);
}
#endif

} // namespace Celeste
