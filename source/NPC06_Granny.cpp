#include "NPC06_Granny.h"

#include <system/scope_guard.h>

#include "TalkComponent.h"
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
#include "EntityData.h"
#include "CS06_Granny.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1074140644u, ::Celeste::NPC06_Granny, ThisTypeBaseTypesInfo);

NPC06_Granny::NPC06_Granny(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 position)
    : NPC(data->Position + position), cutsceneIndex(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->Sprite = GFX::SpriteBank->Create(u"granny"));
    this->Sprite->Scale.X = -1.f;
    this->Sprite->Play(u"idle", false, false);
    Monocle::Entity::Add(System::MakeObject<GrannyLaughSfx>(this->Sprite));
}

void NPC06_Granny::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::NPC::Added(scene);
    scene->Add(this->Hahaha = System::MakeObject<Celeste::Hahaha>(this->Position + Microsoft::Xna::Framework::Vector2(8.f, -4.f), u"", false, nullptr));
    this->Hahaha->set_Enabled(false);
    while (Celeste::NPC::get_Session()->GetFlag(System::String(u"granny_") + this->cutsceneIndex))
    {
        this->cutsceneIndex++;
    }
    Monocle::Entity::Add(this->Talker = System::MakeObject<TalkComponent>(Microsoft::Xna::Framework::Rectangle(-20, -8, 30, 8), Microsoft::Xna::Framework::Vector2(0.f, -24.f), static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&NPC06_Granny::OnTalk, this)), nullptr));
    this->Talker->Enabled = (this->cutsceneIndex > 0 && this->cutsceneIndex < 3);
}

void NPC06_Granny::Update()
{
    if (this->cutsceneIndex == 0)
    {
        System::SharedPtr<Player> entity = this->Level->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        if (entity != nullptr && entity->get_X() > Celeste::NPC::get_X() - 60.f)
        {
            this->OnTalk(entity);
        }
    }
    this->Hahaha->set_Enabled((this->Sprite->get_CurrentAnimationID() == u"laugh"));
    Celeste::NPC::Update();
}

void NPC06_Granny::OnTalk(System::SharedPtr<Player> player)
{
    Celeste::NPC::get_Scene()->Add(System::MakeObject<CS06_Granny>(System::MakeSharedPtr(this), player, this->cutsceneIndex));
    this->cutsceneIndex++;
    this->Talker->Enabled = (this->cutsceneIndex > 0 && this->cutsceneIndex < 3);
}

NPC06_Granny::~NPC06_Granny()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void NPC06_Granny::GetSharedMembers(System::Object::shared_members_type& result) const
{
    NPC::GetSharedMembers(result);
    
    result.Add("Celeste::NPC06_Granny::Hahaha", this->Hahaha);
}
#endif

} // namespace Celeste
