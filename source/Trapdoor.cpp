#include "Trapdoor.h"

#include <system/scope_guard.h>
#include <system/collections/ienumerator_ng.h>

#include "PlayerCollider.h"
#include "Player.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Collider.h"
#include "LightOcclude.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2391000580u, ::Celeste::Trapdoor, ThisTypeBaseTypesInfo);

Trapdoor::Trapdoor(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Position = data->Position + offset;
    Monocle::Entity::set_Depth(8999);
    Monocle::Entity::Add(this->sprite = GFX::SpriteBank->Create(u"trapdoor"));
    this->sprite->Play(u"idle", false, false);
    this->sprite->set_Y(6.f);
    Monocle::Entity::set_Collider(System::MakeObject<Hitbox>(24.f, 4.f, 0.f, 6.f));
    Monocle::Entity::Add(this->playerCollider = System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&Trapdoor::Open, this)), nullptr, nullptr));
    Monocle::Entity::Add(this->occluder = System::MakeObject<LightOcclude>(Microsoft::Xna::Framework::Rectangle(0, 6, 24, 2), 1.f));
}

void Trapdoor::Open(System::SharedPtr<Player> player)
{
    this->Collidable = false;
    this->occluder->Visible = false;
    if (player->Speed.Y >= 0.f)
    {
        Audio::Play(u"event:/game/03_resort/trapdoor_fromtop", this->Position);
        this->sprite->Play(u"open", false, false);
        return;
    }
    Audio::Play(u"event:/game/03_resort/trapdoor_frombottom", this->Position);
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->OpenFromBottom(), true));
}

System::SharedPtr<System::Collections::IEnumerator> Trapdoor::OpenFromBottom()
{
    this->sprite->Scale.Y = -1.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.sprite.PlayRoutine ("open_partial", false);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    this->sprite->Rate = -1.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.sprite.PlayRoutine ("open_partial", true);
    
    this->sprite->Scale.Y = 1.f;
    this->sprite->Rate = 1.f;
    this->sprite->Play(u"open", true, false);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

Trapdoor::~Trapdoor()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Trapdoor::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::Trapdoor::sprite", this->sprite);
    result.Add("Celeste::Trapdoor::playerCollider", this->playerCollider);
    result.Add("Celeste::Trapdoor::occluder", this->occluder);
}
#endif

} // namespace Celeste
