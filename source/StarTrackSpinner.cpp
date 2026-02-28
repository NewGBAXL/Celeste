#include "StarTrackSpinner.h"

#include <system/scope_guard.h>
#include <system/random.h>

#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/Entity.h"
#include "Monocle/Calc.h"
#include "MirrorReflection.h"
#include "Level.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1473638089u, ::Celeste::StarTrackSpinner, ThisTypeBaseTypesInfo);

System::ArrayPtr<System::SharedPtr<Monocle::ParticleType>> StarTrackSpinner::P_Trail;

StarTrackSpinner::StarTrackSpinner(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : TrackSpinner(data, offset), hasStarted(false), colorID(0), trail(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->Sprite = GFX::SpriteBank->Create(u"moonBlade"));
    this->colorID = Calc::Choose(Calc::Random, 0, 1, 2);
    this->Sprite->Play(System::String(u"idle") + this->colorID, false, false);
    Celeste::TrackSpinner::set_Depth(-50);
    Monocle::Entity::Add(System::MakeObject<MirrorReflection>());
}

void StarTrackSpinner::Update()
{
    Celeste::TrackSpinner::Update();
    if (this->trail && Celeste::TrackSpinner::get_Scene()->OnInterval(0.03f))
    {
        Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->ParticlesBG->Emit(StarTrackSpinner::P_Trail[this->colorID], 1, this->Position, Microsoft::Xna::Framework::Vector2::get_One() * 3.f);
    }
}

void StarTrackSpinner::OnTrackStart()
{
    this->colorID++;
    this->colorID %= 3;
    this->Sprite->Play(System::String(u"spin") + this->colorID, false, false);
    if (this->hasStarted)
    {
        Audio::Play(u"event:/game/05_mirror_temple/bladespinner_spin", this->Position);
    }
    this->hasStarted = true;
    this->trail = true;
}

void StarTrackSpinner::OnTrackEnd()
{
    this->trail = false;
}

StarTrackSpinner::~StarTrackSpinner()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void StarTrackSpinner::GetSharedMembers(System::Object::shared_members_type& result) const
{
    TrackSpinner::GetSharedMembers(result);
    
    result.Add("Celeste::StarTrackSpinner::Sprite", this->Sprite);
}
#endif

} // namespace Celeste
