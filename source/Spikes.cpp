#include "Spikes.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/details/dispose_guard.h>
#include <system/convert.h>

#include "StaticMover.h"
#include "Solid.h"
#include "PlayerDeadBody.h"
#include "PlayerCollider.h"
#include "Player.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Hitbox.h"
#include "Monocle/ComponentList.h"
#include "Monocle/Component.h"
#include "Monocle/Collider.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "LedgeBlocker.h"
#include "JumpThru.h"
#include "GFX.h"
#include "EntityData.h"
#include "AreaData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(723784758u, ::Celeste::Spikes, ThisTypeBaseTypesInfo);

const System::String Spikes::TentacleType = u"tentacles";

Spikes::Spikes(Microsoft::Xna::Framework::Vector2 position, int32_t size, Spikes::Directions direction, System::String type)
    : Entity(position), Direction(((Celeste::Spikes::Directions)0))
    , EnabledColor(Microsoft::Xna::Framework::Color::get_White())
    , DisabledColor(Microsoft::Xna::Framework::Color::get_White()), VisibleWhenDisabled(false), size(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Depth(-1);
    this->Direction = direction;
    this->size = size;
    this->overrideType = type;
    switch (direction)
    {
        case Celeste::Spikes::Directions::Up:
            Monocle::Entity::set_Collider(System::MakeObject<Hitbox>((float)size, 3.f, 0.f, -3.f));
            Monocle::Entity::Add(System::MakeObject<LedgeBlocker>(static_cast<System::Func<System::SharedPtr<Player>, bool>>(nullptr)));
            break;
        
        case Celeste::Spikes::Directions::Down:
            Monocle::Entity::set_Collider(System::MakeObject<Hitbox>((float)size, 3.f, 0.f, 0.f));
            break;
        
        case Celeste::Spikes::Directions::Left:
            Monocle::Entity::set_Collider(System::MakeObject<Hitbox>(3.f, (float)size, -3.f, 0.f));
            Monocle::Entity::Add(System::MakeObject<LedgeBlocker>(static_cast<System::Func<System::SharedPtr<Player>, bool>>(nullptr)));
            break;
        
        case Celeste::Spikes::Directions::Right:
            Monocle::Entity::set_Collider(System::MakeObject<Hitbox>(3.f, (float)size, 0.f, 0.f));
            Monocle::Entity::Add(System::MakeObject<LedgeBlocker>(static_cast<System::Func<System::SharedPtr<Player>, bool>>(nullptr)));
            break;
        
    }
    Monocle::Entity::Add(this->pc = System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&Spikes::OnCollide, this)), nullptr, nullptr));
    Monocle::Entity::Add([&]{ auto tmp_0 = System::MakeObject<StaticMover>(); tmp_0->OnShake = System::Delegate<void(Microsoft::Xna::Framework::Vector2)>(&Spikes::OnShake, this); tmp_0->SolidChecker = System::Delegate<bool(System::SharedPtr<Solid>)>(static_cast<bool(Spikes::*)(System::SharedPtr<Solid>)>(&Spikes::IsRiding), this); tmp_0->JumpThruChecker = System::Delegate<bool(System::SharedPtr<JumpThru>)>(static_cast<bool(Spikes::*)(System::SharedPtr<JumpThru>)>(&Spikes::IsRiding), this); tmp_0->OnEnable = System::Delegate<void()>(&Spikes::OnEnable, this); tmp_0->OnDisable = System::Delegate<void()>(&Spikes::OnDisable, this); return tmp_0; }());
}

Spikes::Spikes(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset, Spikes::Directions dir)
    : Spikes(data->Position + offset, Spikes::GetSize(data, dir), dir, data->Attr(u"type", u"default"))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
}

void Spikes::SetSpikeColor(Microsoft::Xna::Framework::Color color)
{
    auto component_enumerator = (Monocle::Entity::get_Components())->GetEnumerator();
    while (component_enumerator->MoveNext())
    {
        auto&& component = component_enumerator->get_Current();
        
        System::SharedPtr<Image> image = System::AsCast<Monocle::Image>(component);
        if (image != nullptr)
        {
            image->Color = color;
        }
    }
}

void Spikes::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    System::SharedPtr<AreaData> areaData = AreaData::Get(scene);
    this->spikeType = areaData->Spike;
    if (!System::String::IsNullOrEmpty(this->overrideType) && !System::ObjectExt::Equals(this->overrideType, u"default"))
    {
        this->spikeType = this->overrideType;
    }
    System::String str = System::ObjectExt::ToString(this->Direction).ToLower();
    if (this->spikeType == u"tentacles")
    {
        for (int32_t i = 0; i < this->size / 16; i++)
        {
            this->AddTentacle((float)i);
        }
        if (this->size / 8 % 2 == 1)
        {
            this->AddTentacle((float)(this->size / 16) - 0.5f);
            return;
        }
    }
    else
    {
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<MTexture>>> atlasSubtextures = GFX::Game->GetAtlasSubtextures(System::String(u"danger/spikes/") + this->spikeType + u"_" + str);
        for (int32_t j = 0; j < this->size / 8; j++)
        {
            System::SharedPtr<Image> image = System::MakeObject<Image>(Calc::Choose(Calc::Random, atlasSubtextures));
            switch (this->Direction)
            {
                case Celeste::Spikes::Directions::Up:
                    image->JustifyOrigin(0.5f, 1.f);
                    image->Position = Microsoft::Xna::Framework::Vector2::get_UnitX() * ((float)j + 0.5f) * 8.f + Microsoft::Xna::Framework::Vector2::get_UnitY();
                    break;
                
                case Celeste::Spikes::Directions::Down:
                    image->JustifyOrigin(0.5f, 0.f);
                    image->Position = Microsoft::Xna::Framework::Vector2::get_UnitX() * ((float)j + 0.5f) * 8.f - Microsoft::Xna::Framework::Vector2::get_UnitY();
                    break;
                
                case Celeste::Spikes::Directions::Left:
                    image->JustifyOrigin(1.f, 0.5f);
                    image->Position = Microsoft::Xna::Framework::Vector2::get_UnitY() * ((float)j + 0.5f) * 8.f + Microsoft::Xna::Framework::Vector2::get_UnitX();
                    break;
                
                case Celeste::Spikes::Directions::Right:
                    image->JustifyOrigin(0.f, 0.5f);
                    image->Position = Microsoft::Xna::Framework::Vector2::get_UnitY() * ((float)j + 0.5f) * 8.f - Microsoft::Xna::Framework::Vector2::get_UnitX();
                    break;
                
            }
            Monocle::Entity::Add(image);
        }
    }
}

void Spikes::AddTentacle(float i)
{
    System::SharedPtr<Sprite> sprite = GFX::SpriteBank->Create(u"tentacles");
    sprite->Play(System::Convert::ToString(Calc::Random->Next(3)), true, true);
    sprite->Position = ((this->Direction == Celeste::Spikes::Directions::Up || this->Direction == Celeste::Spikes::Directions::Down) ? Microsoft::Xna::Framework::Vector2::get_UnitX() : Microsoft::Xna::Framework::Vector2::get_UnitY()) * (i + 0.5f) * 16.f;
    sprite->Scale.X = (float)Calc::Choose(Calc::Random, -1, 1);
    sprite->SetAnimationFrame(Calc::Random->Next(sprite->get_CurrentAnimationTotalFrames()));
    if (this->Direction == Celeste::Spikes::Directions::Up)
    {
        sprite->Rotation = -1.5707964f;
        System::SharedPtr<Sprite> sprite2 = sprite;
        float num = sprite2->get_Y();
        sprite2->set_Y(num + 1.f);
    }
    else if (this->Direction == Celeste::Spikes::Directions::Right)
    {
        sprite->Rotation = 0.f;
        System::SharedPtr<Sprite> sprite3 = sprite;
        float num = sprite3->get_X();
        sprite3->set_X(num - 1.f);
    }
    else if (this->Direction == Celeste::Spikes::Directions::Left)
    {
        sprite->Rotation = 3.1415927f;
        System::SharedPtr<Sprite> sprite4 = sprite;
        float num = sprite4->get_X();
        sprite4->set_X(num + 1.f);
    }
    else if (this->Direction == Celeste::Spikes::Directions::Down)
    {
        sprite->Rotation = 1.5707964f;
        System::SharedPtr<Sprite> sprite5 = sprite;
        float num = sprite5->get_Y();
        sprite5->set_Y(num - 1.f);
    }
    sprite->Rotation += 1.5707964f;
    Monocle::Entity::Add(sprite);
}

void Spikes::OnEnable()
{
    this->Active = (this->Visible = (this->Collidable = true));
    this->SetSpikeColor(this->EnabledColor);
}

// Using statement is translated using System::Details::DisposeGuard class which may store exception and then throw from destructor.
// We block the warnings related as these are false alarms (the exception, if caught, will be re-thrown from the destructor).
#if defined(__MSVC__)
#pragma warning( push )
#pragma warning(disable : 4715)
#pragma warning(disable : 4700)
#pragma warning(disable : 4701)
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wreturn-type"
#endif
void Spikes::OnDisable()
{
    this->Active = (this->Collidable = false);
    if (this->VisibleWhenDisabled)
    {
        {
            System::SharedPtr<System::Collections::Generic::IEnumerator<System::SharedPtr<Component>>> enumerator = Monocle::Entity::get_Components()->GetEnumerator();
            // Clearing resources under 'using' statement
            System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator});
            // ------------------------------------------
            
            try
            {
                while (enumerator->MoveNext())
                {
                    System::SharedPtr<Component> component = enumerator->get_Current();
                    System::SharedPtr<Image> image = System::AsCast<Monocle::Image>(component);
                    if (image != nullptr)
                    {
                        image->Color = this->DisabledColor;
                    }
                }
                return;
            }
            catch(...)
            {
                __dispose_guard_0.SetCurrentException(std::current_exception());
            }
        }
    }
    this->Visible = false;
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

void Spikes::OnShake(Microsoft::Xna::Framework::Vector2 amount)
{
    this->imageOffset += amount;
}

void Spikes::Render()
{
    Microsoft::Xna::Framework::Vector2 position = this->Position;
    this->Position += this->imageOffset;
    Monocle::Entity::Render();
    this->Position = position;
}

void Spikes::SetOrigins(Microsoft::Xna::Framework::Vector2 origin)
{
    auto component_enumerator = (Monocle::Entity::get_Components())->GetEnumerator();
    while (component_enumerator->MoveNext())
    {
        auto&& component = component_enumerator->get_Current();
        
        System::SharedPtr<Image> image = System::AsCast<Monocle::Image>(component);
        if (image != nullptr)
        {
            Microsoft::Xna::Framework::Vector2 vector = origin - this->Position;
            image->Origin = image->Origin + vector - image->Position;
            image->Position = vector;
        }
    }
}

void Spikes::OnCollide(System::SharedPtr<Player> player)
{
    switch (this->Direction)
    {
        case Celeste::Spikes::Directions::Up:
            if (player->Speed.Y >= 0.f && player->get_Bottom() <= Monocle::Entity::get_Bottom())
            {
                player->Die(Microsoft::Xna::Framework::Vector2(0.f, -1.f), false, true);
                return;
            }
            break;
        
        case Celeste::Spikes::Directions::Down:
            if (player->Speed.Y <= 0.f)
            {
                player->Die(Microsoft::Xna::Framework::Vector2(0.f, 1.f), false, true);
                return;
            }
            break;
        
        case Celeste::Spikes::Directions::Left:
            if (player->Speed.X >= 0.f)
            {
                player->Die(Microsoft::Xna::Framework::Vector2(-1.f, 0.f), false, true);
                return;
            }
            break;
        
        case Celeste::Spikes::Directions::Right:
            if (player->Speed.X <= 0.f)
            {
                player->Die(Microsoft::Xna::Framework::Vector2(1.f, 0.f), false, true);
            }
            break;
        
        default: 
            return;
        
    }
}

int32_t Spikes::GetSize(System::SharedPtr<EntityData> data, Spikes::Directions dir)
{
    if (dir > Celeste::Spikes::Directions::Down)
    {
        int32_t num = dir - Celeste::Spikes::Directions::Left;
        return data->Height;
    }
    return data->Width;
}

bool Spikes::IsRiding(System::SharedPtr<Solid> solid)
{
    switch (this->Direction)
    {
        case Celeste::Spikes::Directions::Up:
            return Monocle::Entity::CollideCheckOutside(solid, this->Position + Microsoft::Xna::Framework::Vector2::get_UnitY());
        
        case Celeste::Spikes::Directions::Down:
            return Monocle::Entity::CollideCheckOutside(solid, this->Position - Microsoft::Xna::Framework::Vector2::get_UnitY());
        
        case Celeste::Spikes::Directions::Left:
            return Monocle::Entity::CollideCheckOutside(solid, this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX());
        
        case Celeste::Spikes::Directions::Right:
            return Monocle::Entity::CollideCheckOutside(solid, this->Position - Microsoft::Xna::Framework::Vector2::get_UnitX());
        
        default: 
            return false;
        
    }
}

bool Spikes::IsRiding(System::SharedPtr<JumpThru> jumpThru)
{
    Spikes::Directions direction = this->Direction;
    return direction == Celeste::Spikes::Directions::Up && Monocle::Entity::CollideCheck(jumpThru, this->Position + Microsoft::Xna::Framework::Vector2::get_UnitY());
}

Spikes::~Spikes()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Spikes::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::Spikes::Direction", this->Direction);
    result.Add("Celeste::Spikes::EnabledColor", this->EnabledColor);
    result.Add("Celeste::Spikes::DisabledColor", this->DisabledColor);
    result.Add("Celeste::Spikes::pc", this->pc);
    result.Add("Celeste::Spikes::imageOffset", this->imageOffset);
}
#endif

} // namespace Celeste
