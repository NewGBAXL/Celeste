#include "NPC00_Granny.h"

#include <system/scope_guard.h>

#include "Session.h"
#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/Entity.h"
#include "Level.h"
#include "Hahaha.h"
#include "GrannyLaughSfx.h"
#include "GFX.h"
#include "Facings.h"
#include "CS00_Granny.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1838934890u, ::Celeste::NPC00_Granny, ThisTypeBaseTypesInfo);

NPC00_Granny::NPC00_Granny(Microsoft::Xna::Framework::Vector2 position) : NPC(position), talking(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->Sprite = GFX::SpriteBank->Create(u"granny"));
    this->Sprite->Play(u"idle", false, false);
    Monocle::Entity::Add(this->LaughSfx = System::MakeObject<GrannyLaughSfx>(this->Sprite));
}

void NPC00_Granny::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::NPC::Added(scene);
    if ((System::AsCast<Celeste::Level>(scene))->Session->GetFlag(u"granny"))
    {
        this->Sprite->Play(u"laugh", false, false);
    }
    scene->Add(this->Hahaha = System::MakeObject<Celeste::Hahaha>(this->Position + Microsoft::Xna::Framework::Vector2(8.f, -4.f), u"", false, nullptr));
    this->Hahaha->set_Enabled(false);
}

void NPC00_Granny::Update()
{
    System::SharedPtr<Player> entity = this->Level->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (entity != nullptr && !Celeste::NPC::get_Session()->GetFlag(u"granny") && !this->talking)
    {
        int32_t num = this->Level->get_Bounds().get_Left() + 96;
        if (entity->OnGround(1) && entity->get_X() >= (float)num && entity->get_X() <= Celeste::NPC::get_X() + 16.f && System::Math::Abs(entity->get_Y() - Celeste::NPC::get_Y()) < 4.f && entity->Facing == (Facings)System::Math::Sign(Celeste::NPC::get_X() - entity->get_X()))
        {
            this->talking = true;
            Celeste::NPC::get_Scene()->Add(System::MakeObject<CS00_Granny>(System::MakeSharedPtr(this), entity));
        }
    }
    this->Hahaha->set_Enabled((this->Sprite->get_CurrentAnimationID() == u"laugh"));
    Celeste::NPC::Update();
}

NPC00_Granny::~NPC00_Granny()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void NPC00_Granny::GetSharedMembers(System::Object::shared_members_type& result) const
{
    NPC::GetSharedMembers(result);
    
    result.Add("Celeste::NPC00_Granny::Hahaha", this->Hahaha);
    result.Add("Celeste::NPC00_Granny::LaughSfx", this->LaughSfx);
}
#endif

} // namespace Celeste
