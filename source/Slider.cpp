#include "Slider.h"

#include <system/scope_guard.h>
#include <system/exceptions.h>

#include "StaticMover.h"
#include "Solid.h"
#include "PlayerDeadBody.h"
#include "PlayerCollider.h"
#include "Player.h"
#include "Monocle/Scene.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Collider.h"
#include "Monocle/Circle.h"
#include "Monocle/Calc.h"
#include "EntityData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(402664362u, ::Celeste::Slider, ThisTypeBaseTypesInfo);

const float Slider::MaxSpeed = 80.f;
const float Slider::Accel = 400.f;

Slider::Slider(Microsoft::Xna::Framework::Vector2 position, bool clockwise, Slider::Surfaces surface)
    : Entity(position), foundSurfaceAfterCorner(false), gotOutOfWall(false), speed(0), moving(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Collider(System::MakeObject<Circle>(10.f, 0.f, 0.f));
    Monocle::Entity::Add(System::MakeObject<StaticMover>());
    switch (surface)
    {
        default: 
            this->dir = Microsoft::Xna::Framework::Vector2::get_UnitX();
            this->surface = Microsoft::Xna::Framework::Vector2::get_UnitY();
            break;
        
        case Celeste::Slider::Surfaces::Ceiling:
            this->dir = -Microsoft::Xna::Framework::Vector2::get_UnitX();
            this->surface = -Microsoft::Xna::Framework::Vector2::get_UnitY();
            break;
        
        case Celeste::Slider::Surfaces::LeftWall:
            this->dir = -Microsoft::Xna::Framework::Vector2::get_UnitY();
            this->surface = -Microsoft::Xna::Framework::Vector2::get_UnitX();
            break;
        
        case Celeste::Slider::Surfaces::RightWall:
            this->dir = Microsoft::Xna::Framework::Vector2::get_UnitY();
            this->surface = Microsoft::Xna::Framework::Vector2::get_UnitX();
            break;
        
    }
    if (!clockwise)
    {
        this->dir *= -1.f;
    }
    this->moving = true;
    this->foundSurfaceAfterCorner = (this->gotOutOfWall = true);
    this->speed = 80.f;
    Monocle::Entity::Add(System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&Slider::OnPlayer, this)), nullptr, nullptr));
}

Slider::Slider(System::SharedPtr<EntityData> e, Microsoft::Xna::Framework::Vector2 offset)
    : Slider(e->Position + offset, e->Bool(u"clockwise", true), e->Enum<Slider::Surfaces>(u"surface", Celeste::Slider::Surfaces::Floor))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
}

void Slider::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Awake(scene);
    int32_t num = 0;
    while (!Monocle::Entity::get_Scene()->CollideCheck<System::SharedPtr<Solid> >(this->Position))
    {
        this->Position += this->surface;
        if (num >= 100)
        {
            throw System::Exception(u"Couldn't find surface");
        }
    }
}

void Slider::OnPlayer(System::SharedPtr<Player> Player)
{
    Player->Die(Calc::SafeNormalize((Player->get_Center() - Monocle::Entity::get_Center()), -Microsoft::Xna::Framework::Vector2::get_UnitY()), false, true);
    this->moving = false;
}

void Slider::Update()
{
    Monocle::Entity::Update();
    if (this->moving)
    {
        this->speed = Calc::Approach(this->speed, 80.f, 400.f * Engine::get_DeltaTime());
        this->Position += this->dir * this->speed * Engine::get_DeltaTime();
        if (!this->OnSurfaceCheck())
        {
            if (this->foundSurfaceAfterCorner)
            {
                this->Position = Calc::Round(this->Position);
                int32_t num = 0;
                while (!this->OnSurfaceCheck())
                {
                    this->Position -= this->dir;
                    num++;
                    if (num >= 100)
                    {
                        throw System::Exception(u"Couldn't get back onto corner!");
                    }
                }
                this->foundSurfaceAfterCorner = false;
                Microsoft::Xna::Framework::Vector2 value = this->dir;
                this->dir = this->surface;
                this->surface = -value;
                return;
            }
        }
        else
        {
            this->foundSurfaceAfterCorner = true;
            if (this->InWallCheck())
            {
                if (this->gotOutOfWall)
                {
                    this->Position = Calc::Round(this->Position);
                    int32_t num2 = 0;
                    while (this->InWallCheck())
                    {
                        this->Position -= this->dir;
                        num2++;
                        if (num2 >= 100)
                        {
                            throw System::Exception(u"Couldn't get out of wall!");
                        }
                    }
                    this->Position += this->dir - this->surface;
                    this->gotOutOfWall = false;
                    Microsoft::Xna::Framework::Vector2 value2 = this->surface;
                    this->surface = this->dir;
                    this->dir = -value2;
                    return;
                }
            }
            else
            {
                this->gotOutOfWall = true;
            }
        }
    }
}

bool Slider::OnSurfaceCheck()
{
    return Monocle::Entity::get_Scene()->CollideCheck<System::SharedPtr<Solid> >(Calc::Round(this->Position) + this->surface);
}

bool Slider::InWallCheck()
{
    return Monocle::Entity::get_Scene()->CollideCheck<System::SharedPtr<Solid> >(Calc::Round(this->Position) - this->surface);
}

void Slider::Render()
{
    Draw::Circle(this->Position, 12.f, Microsoft::Xna::Framework::Color::get_Red(), 8);
}

Slider::~Slider()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Slider::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::Slider::dir", this->dir);
    result.Add("Celeste::Slider::surface", this->surface);
}
#endif

} // namespace Celeste
