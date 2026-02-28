#include "TheoCrystalPedestal.h"

#include <system/scope_guard.h>
#include <functional>

#include "TheoCrystal.h"
#include "Tags.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/EntityList.h"
#include "Monocle/Entity.h"
#include "Monocle/Collider.h"
#include "Monocle/BitTag.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "Input.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "DashCollisionResults.h"
#include "Celeste.h"
#include "Audio.h"

namespace Celeste
{
using DashCollision = System::MulticastDelegate<Celeste::DashCollisionResults(System::SharedPtr<Celeste::Player>, Microsoft::Xna::Framework::Vector2)>;
} // namespace Celeste


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(915872401u, ::Celeste::TheoCrystalPedestal, ThisTypeBaseTypesInfo);

DashCollisionResults TheoCrystalPedestal::_anonymous_method_0(System::SharedPtr<TheoCrystalPedestal> self, System::SharedPtr<Player> player, Microsoft::Xna::Framework::Vector2 direction)
{
    System::SharedPtr<TheoCrystal> entity = Celeste::Solid::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<TheoCrystal> >();
    entity->OnPedestal = false;
    entity->Speed = Microsoft::Xna::Framework::Vector2(0.f, -300.f);
    this->DroppedTheo = true;
    this->Collidable = false;
    (System::AsCast<Celeste::Level>(Celeste::Solid::get_Scene()))->Flash(Microsoft::Xna::Framework::Color::get_White(), false);
    Celeste::Celeste::Freeze(0.1f);
    Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Short);
    Audio::Play(u"event:/game/05_mirror_temple/crystaltheo_break_free", entity->Position);
    return Celeste::DashCollisionResults::Rebound;
}

TheoCrystalPedestal::TheoCrystalPedestal(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Solid(data->Position + offset, 32.f, 32.f, false), DroppedTheo(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->sprite = System::MakeObject<Image>(GFX::Game->idx_get(u"characters/theoCrystal/pedestal")));
    this->EnableAssistModeChecks = false;
    this->sprite->JustifyOrigin(0.5f, 1.f);
    Celeste::Solid::set_Depth(8998);
    Celeste::Solid::get_Collider()->Position = Microsoft::Xna::Framework::Vector2(-16.f, -64.f);
    this->Collidable = false;
    this->OnDashCollide = std::bind(&TheoCrystalPedestal::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1, std::placeholders::_2);
    Celeste::Solid::set_Tag(BitTag::to_Int32(Tags::TransitionUpdate));
}

void TheoCrystalPedestal::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::Solid::Awake(scene);
    if ((System::AsCast<Celeste::Level>(scene))->Session->GetFlag(u"foundTheoInCrystal"))
    {
        this->DroppedTheo = true;
        return;
    }
    System::SharedPtr<TheoCrystal> theoCrystal = Celeste::Solid::get_Scene()->get_Entities()->FindFirst<System::SharedPtr<TheoCrystal> >();
    if (theoCrystal != nullptr)
    {
        theoCrystal->set_Depth(Celeste::Solid::get_Depth() + 1);
    }
}

void TheoCrystalPedestal::Update()
{
    System::SharedPtr<TheoCrystal> entity = Celeste::Solid::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<TheoCrystal> >();
    if (entity != nullptr && !this->DroppedTheo)
    {
        entity->Position = this->Position + Microsoft::Xna::Framework::Vector2(0.f, -32.f);
        entity->OnPedestal = true;
    }
    Celeste::Solid::Update();
}

TheoCrystalPedestal::~TheoCrystalPedestal()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void TheoCrystalPedestal::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Solid::GetSharedMembers(result);
    
    result.Add("Celeste::TheoCrystalPedestal::sprite", this->sprite);
}
#endif

} // namespace Celeste
