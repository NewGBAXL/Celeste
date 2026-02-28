#include "NPC10_Gravestone.h"

#include <system/scope_guard.h>

#include "TalkComponent.h"
#include "Player.h"
#include "Monocle/Scene.h"
#include "Monocle/Entity.h"
#include "Level.h"
#include "EntityData.h"
#include "CS10_Gravestone.h"
#include "BadelineBoost.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2023987240u, ::Celeste::NPC10_Gravestone, ThisTypeBaseTypesInfo);

const System::String NPC10_Gravestone::Flag = u"gravestone";

NPC10_Gravestone::NPC10_Gravestone(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : NPC(data->Position + offset)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->boostTarget = (data->FirstNodeNullable(System::Nullable<Microsoft::Xna::Framework::Vector2>(offset)) != nullptr ? data->FirstNodeNullable(System::Nullable<Microsoft::Xna::Framework::Vector2>(offset)).get_Value() : Microsoft::Xna::Framework::Vector2::get_Zero());
    Monocle::Entity::Add(this->talk = System::MakeObject<TalkComponent>(Microsoft::Xna::Framework::Rectangle(-24, -8, 32, 8), Microsoft::Xna::Framework::Vector2(-0.5f, -20.f), static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&NPC10_Gravestone::Interact, this)), nullptr));
    this->talk->PlayerMustBeFacing = false;
}

void NPC10_Gravestone::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::NPC::Added(scene);
    if (this->Level->Session->GetFlag(u"gravestone"))
    {
        this->Level->Add(System::MakeObject<BadelineBoost>(System::MakeArray<Microsoft::Xna::Framework::Vector2>({this->boostTarget}), false, false, false, false, false));
        this->talk->RemoveSelf();
    }
}

void NPC10_Gravestone::Interact(System::SharedPtr<Player> player)
{
    this->Level->Session->SetFlag(u"gravestone", true);
    Celeste::NPC::get_Scene()->Add(System::MakeObject<CS10_Gravestone>(player, System::MakeSharedPtr(this), this->boostTarget));
    this->talk->Enabled = false;
}

NPC10_Gravestone::~NPC10_Gravestone()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void NPC10_Gravestone::GetSharedMembers(System::Object::shared_members_type& result) const
{
    NPC::GetSharedMembers(result);
    
    result.Add("Celeste::NPC10_Gravestone::player", this->player);
    result.Add("Celeste::NPC10_Gravestone::boostTarget", this->boostTarget);
    result.Add("Celeste::NPC10_Gravestone::talk", this->talk);
}
#endif

} // namespace Celeste
