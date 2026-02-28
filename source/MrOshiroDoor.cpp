#include "MrOshiroDoor.h"

#include <system/scope_guard.h>
#include <functional>

#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "Player.h"
#include "Monocle/Wiggler.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/Entity.h"
#include "Level.h"
#include "Input.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "DashCollisionResults.h"
#include "Audio.h"

namespace Celeste
{
using DashCollision = System::MulticastDelegate<Celeste::DashCollisionResults(System::SharedPtr<Celeste::Player>, Microsoft::Xna::Framework::Vector2)>;
} // namespace Celeste


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1125011070u, ::Celeste::MrOshiroDoor, ThisTypeBaseTypesInfo);

void MrOshiroDoor::_anonymous_method_0(System::SharedPtr<MrOshiroDoor> self, float f)
{
    this->sprite->Scale = Microsoft::Xna::Framework::Vector2::get_One() * (1.f - f * 0.2f);
}

MrOshiroDoor::MrOshiroDoor(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Solid(data->Position + offset, 32.f, 32.f, false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->sprite = GFX::SpriteBank->Create(u"ghost_door"));
    this->sprite->Position = Microsoft::Xna::Framework::Vector2(Celeste::Solid::get_Width(), Celeste::Solid::get_Height()) / 2.f;
    this->sprite->Play(u"idle", false, false);
    this->OnDashCollide = System::Delegate<DashCollisionResults(System::SharedPtr<Player>, Microsoft::Xna::Framework::Vector2)>(&MrOshiroDoor::OnDashed, this);
    Monocle::Entity::Add(this->wiggler = Wiggler::Create(0.6f, 3.f, static_cast<System::Action<float>>(std::bind(&MrOshiroDoor::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1)), false, false));
    this->SurfaceSoundIndex = 20;
}

void MrOshiroDoor::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    this->Visible = (this->Collidable = !Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Session->GetFlag(u"oshiro_resort_talked_1"));
}

void MrOshiroDoor::Open()
{
    if (this->Collidable)
    {
        Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Medium);
        Audio::Play(u"event:/game/03_resort/forcefield_vanish", this->Position);
        this->sprite->Play(u"open", false, false);
        this->Collidable = false;
    }
}

void MrOshiroDoor::InstantOpen()
{
    this->Collidable = (this->Visible = false);
}

DashCollisionResults MrOshiroDoor::OnDashed(System::SharedPtr<Player> player, Microsoft::Xna::Framework::Vector2 direction)
{
    Audio::Play(u"event:/game/03_resort/forcefield_bump", this->Position);
    this->wiggler->Start();
    return Celeste::DashCollisionResults::Bounce;
}

MrOshiroDoor::~MrOshiroDoor()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void MrOshiroDoor::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Solid::GetSharedMembers(result);
    
    result.Add("Celeste::MrOshiroDoor::sprite", this->sprite);
    result.Add("Celeste::MrOshiroDoor::wiggler", this->wiggler);
}
#endif

} // namespace Celeste
