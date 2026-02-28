#include "BladeRotateSpinner.h"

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
#include "EntityData.h"
#include "BladeTrackSpinner.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3009889519u, ::Celeste::BladeRotateSpinner, ThisTypeBaseTypesInfo);

BladeRotateSpinner::BladeRotateSpinner(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : RotateSpinner(data, offset)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->Sprite = GFX::SpriteBank->Create(u"templeBlade"));
    this->Sprite->Play(u"idle", false, false);
    Celeste::RotateSpinner::set_Depth(-50);
    Monocle::Entity::Add(System::MakeObject<MirrorReflection>());
}

void BladeRotateSpinner::Update()
{
    Celeste::RotateSpinner::Update();
    if (Celeste::RotateSpinner::get_Scene()->OnInterval(0.04f))
    {
        Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->ParticlesBG->Emit(BladeTrackSpinner::P_Trail, 2, this->Position, Microsoft::Xna::Framework::Vector2::get_One() * 3.f);
    }
    if (Celeste::RotateSpinner::get_Scene()->OnInterval(1.f))
    {
        this->Sprite->Play(u"spin", false, false);
    }
}

BladeRotateSpinner::~BladeRotateSpinner()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void BladeRotateSpinner::GetSharedMembers(System::Object::shared_members_type& result) const
{
    RotateSpinner::GetSharedMembers(result);
    
    result.Add("Celeste::BladeRotateSpinner::Sprite", this->Sprite);
}
#endif

} // namespace Celeste
