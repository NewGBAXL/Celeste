#include "StarRotateSpinner.h"

#include <system/scope_guard.h>
#include <system/random.h>

#include "StarTrackSpinner.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/Entity.h"
#include "Monocle/Calc.h"
#include "MirrorReflection.h"
#include "Level.h"
#include "GFX.h"
#include "EntityData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(4076407971u, ::Celeste::StarRotateSpinner, ThisTypeBaseTypesInfo);

StarRotateSpinner::StarRotateSpinner(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : RotateSpinner(data, offset), colorID(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->Sprite = GFX::SpriteBank->Create(u"moonBlade"));
    this->colorID = Calc::Choose(Calc::Random, 0, 1, 2);
    this->Sprite->Play(System::String(u"idle") + this->colorID, false, false);
    Celeste::RotateSpinner::set_Depth(-50);
    Monocle::Entity::Add(System::MakeObject<MirrorReflection>());
}

void StarRotateSpinner::Update()
{
    Celeste::RotateSpinner::Update();
    if (this->Moving && Celeste::RotateSpinner::get_Scene()->OnInterval(0.03f))
    {
        Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->ParticlesBG->Emit(StarTrackSpinner::P_Trail[this->colorID], 1, this->Position, Microsoft::Xna::Framework::Vector2::get_One() * 3.f);
    }
    if (Celeste::RotateSpinner::get_Scene()->OnInterval(0.8f))
    {
        this->colorID++;
        this->colorID %= 3;
        this->Sprite->Play(System::String(u"spin") + this->colorID, false, false);
    }
}

StarRotateSpinner::~StarRotateSpinner()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void StarRotateSpinner::GetSharedMembers(System::Object::shared_members_type& result) const
{
    RotateSpinner::GetSharedMembers(result);
    
    result.Add("Celeste::StarRotateSpinner::Sprite", this->Sprite);
}
#endif

} // namespace Celeste
