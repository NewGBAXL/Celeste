#include "LockBlock.h"

#include <system/setters_wrap.h>
#include <system/scope_guard.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator_ng.h>
#include <system/action.h>
#include <functional>

#include "Tags.h"
#include "SoundSource.h"
#include "SoundEmitter.h"
#include "SFX.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "PlayerCollider.h"
#include "Player.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/Entity.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Collider.h"
#include "Monocle/Circle.h"
#include "Monocle/BitTag.h"
#include "Monocle/Alarm.h"
#include "Level.h"
#include "Leader.h"
#include "Key.h"
#include "Input.h"
#include "GFX.h"
#include "Follower.h"
#include "EntityData.h"
#include "AudioTrackState.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(48142553u, ::Celeste::LockBlock, ThisTypeBaseTypesInfo);

System::SharedPtr<Monocle::ParticleType> LockBlock::P_Appear;

LockBlock::LockBlock(Microsoft::Xna::Framework::Vector2 position, EntityID id, bool stepMusicProgress, System::String spriteName, System::String unlock_sfx)
    : Solid(position, 32.f, 32.f, false), UnlockingRegistered(false), opening(false), stepMusicProgress(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->ID = id;
    this->DisableLightsInside = false;
    this->stepMusicProgress = stepMusicProgress;
    Monocle::Entity::Add(System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&LockBlock::OnPlayer, this)), System::MakeObject<Circle>(60.f, 16.f, 16.f), nullptr));
    Monocle::Entity::Add(this->sprite = GFX::SpriteBank->Create(System::String(u"lockdoor_") + spriteName));
    this->sprite->Play(u"idle", false, false);
    this->sprite->Position = Microsoft::Xna::Framework::Vector2(Celeste::Solid::get_Width() / 2.f, Celeste::Solid::get_Height() / 2.f);
    if (System::String::IsNullOrWhiteSpace(unlock_sfx))
    {
        this->unlockSfxName = u"event:/game/03_resort/key_unlock";
        if (spriteName == u"temple_a")
        {
            this->unlockSfxName = u"event:/game/05_mirror_temple/key_unlock_light";
            return;
        }
        if (spriteName == u"temple_b")
        {
            this->unlockSfxName = u"event:/game/05_mirror_temple/key_unlock_dark";
            return;
        }
    }
    else
    {
        this->unlockSfxName = SFX::EventnameByHandle(unlock_sfx);
    }
}

LockBlock::LockBlock(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset, EntityID id)
    : LockBlock(data->Position + offset, id, data->Bool(u"stepMusicProgress", false), data->Attr(u"sprite", u"wood"), data->Attr(u"unlock_sfx", nullptr))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
}

void LockBlock::_anonymous_method_0(System::SharedPtr<LockBlock> self)
{
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Celeste::Solid::get_Scene());
    if (!Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >(this->Position - Microsoft::Xna::Framework::Vector2::get_UnitX()))
    {
        level->Particles->Emit(LockBlock::P_Appear, 16, this->Position + Microsoft::Xna::Framework::Vector2(3.f, 16.f), Microsoft::Xna::Framework::Vector2(2.f, 10.f), 3.1415927f);
        level->Particles->Emit(LockBlock::P_Appear, 16, this->Position + Microsoft::Xna::Framework::Vector2(29.f, 16.f), Microsoft::Xna::Framework::Vector2(2.f, 10.f), 0.f);
    }
    level->Shake(0.3f);
}

void LockBlock::Appear()
{
    this->Visible = true;
    this->sprite->Play(u"appear", false, false);
    Monocle::Entity::Add(Alarm::Create(Monocle::Alarm::AlarmMode::Oneshot, static_cast<System::Action<>>(std::bind(&LockBlock::_anonymous_method_0, this, System::MakeSharedPtr(this))), 0.25f, true));
}

void LockBlock::OnPlayer(System::SharedPtr<Player> player)
{
    if (!this->opening)
    {
        auto follower_enumerator = (player->Leader->Followers)->GetEnumerator();
        while (follower_enumerator->MoveNext())
        {
            auto&& follower = follower_enumerator->get_Current();
            
            if (System::ObjectExt::Is<Key>(follower->get_Entity()) && !(System::AsCast<Celeste::Key>(follower->get_Entity()))->StartedUsing)
            {
                this->TryOpen(player, follower);
                break;
            }
        }
    }
}

void LockBlock::TryOpen(System::SharedPtr<Player> player, System::SharedPtr<Follower> fol)
{
    this->Collidable = false;
    if (!Celeste::Solid::get_Scene()->CollideCheck<System::SharedPtr<Solid> >(player->get_Center(), Celeste::Solid::get_Center()))
    {
        this->opening = true;
        (System::AsCast<Celeste::Key>(fol->get_Entity()))->StartedUsing = true;
        Monocle::Entity::Add(System::MakeObject<Coroutine>(this->UnlockRoutine(fol), true));
    }
    this->Collidable = true;
}

System::SharedPtr<System::Collections::IEnumerator> LockBlock::UnlockRoutine(System::SharedPtr<Follower> fol)
{
    System::SharedPtr<SoundEmitter> emitter = SoundEmitter::Play(this->unlockSfxName, System::MakeSharedPtr(this), nullptr);
    emitter->get_Source()->DisposeOnTransition = true;
    System::SharedPtr<Level> level = Monocle::Entity::SceneAs<System::SharedPtr<Level> >();
    System::SharedPtr<Key> key = System::AsCast<Celeste::Key>(fol->get_Entity());
    Monocle::Entity::Add(System::MakeObject<Coroutine>(key->UseRoutine(Celeste::Solid::get_Center() + Microsoft::Xna::Framework::Vector2(0.f, 2.f)), true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1.2f;
    
    this->UnlockingRegistered = true;
    if (this->stepMusicProgress)
    {
        System::SharedPtr<AudioTrackState> music = level->Session->Audio->Music;
        int32_t progress = music->get_Progress();
        music->set_Progress(progress + 1);
        level->Session->Audio->Apply(false);
    }
    level->Session->DoNotLoad->Add(this->ID);
    key->RegisterUsed();
    while (key->get_Turning())
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    System::setter_or_wrap(this, &Solid::get_Tag, &Solid::set_Tag, Tags::TransitionUpdate);
    this->Collidable = false;
    emitter->get_Source()->DisposeOnTransition = false;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.sprite.PlayRoutine ("open", false);
    
    level->Shake(0.3f);
    Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Medium);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.sprite.PlayRoutine ("burst", false);
    
    Monocle::Entity::RemoveSelf();
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

LockBlock::~LockBlock()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void LockBlock::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Solid::GetSharedMembers(result);
    
    result.Add("Celeste::LockBlock::ID", this->ID);
    result.Add("Celeste::LockBlock::sprite", this->sprite);
}
#endif

} // namespace Celeste
