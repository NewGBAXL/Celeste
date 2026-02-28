#include "BladeTrackSpinner.h"

#include <system/string.h>
#include <system/scope_guard.h>
#include <cstdint>

#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/Entity.h"
#include "MirrorReflection.h"
#include "Level.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3436766077u, ::Celeste::BladeTrackSpinner, ThisTypeBaseTypesInfo);

System::SharedPtr<Monocle::ParticleType> BladeTrackSpinner::P_Trail;

BladeTrackSpinner::BladeTrackSpinner(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : TrackSpinner(data, offset), hasStarted(false), trail(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->Sprite = GFX::SpriteBank->Create(u"templeBlade"));
    this->Sprite->Play(u"idle", false, false);
    Celeste::TrackSpinner::set_Depth(-50);
    Monocle::Entity::Add(System::MakeObject<MirrorReflection>());
}

void BladeTrackSpinner::Update()
{
    Celeste::TrackSpinner::Update();
    if (this->trail && Celeste::TrackSpinner::get_Scene()->OnInterval(0.04f))
    {
        Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->ParticlesBG->Emit(BladeTrackSpinner::P_Trail, 2, this->Position, Microsoft::Xna::Framework::Vector2::get_One() * 3.f);
    }
}

void BladeTrackSpinner::OnTrackStart()
{
    this->Sprite->Play(u"spin", false, false);
    if (this->hasStarted)
    {
        Audio::Play(u"event:/game/05_mirror_temple/bladespinner_spin", this->Position);
    }
    this->hasStarted = true;
    this->trail = true;
}

void BladeTrackSpinner::OnTrackEnd()
{
    this->trail = false;
}

BladeTrackSpinner::~BladeTrackSpinner()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void BladeTrackSpinner::GetSharedMembers(System::Object::shared_members_type& result) const
{
    TrackSpinner::GetSharedMembers(result);
    
    result.Add("Celeste::BladeTrackSpinner::Sprite", this->Sprite);
}
#endif

} // namespace Celeste
