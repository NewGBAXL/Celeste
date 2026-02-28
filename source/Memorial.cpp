#include "Memorial.h"

#include <system/scope_guard.h>
#include <cstdint>

#include "Tags.h"
#include "SoundSource.h"
#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Collider.h"
#include "Monocle/BitTag.h"
#include "Monocle/Atlas.h"
#include "MemorialText.h"
#include "Level.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "Audio.h"
#include "AreaMode.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2271151909u, ::Celeste::Memorial, ThisTypeBaseTypesInfo);

Memorial::Memorial(Microsoft::Xna::Framework::Vector2 position) : Entity(position), wasShowing(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::PauseUpdate));
    Monocle::Entity::Add(this->sprite = System::MakeObject<Image>(GFX::Game->idx_get(u"scenery/memorial/memorial")));
    this->sprite->Origin = Microsoft::Xna::Framework::Vector2(this->sprite->get_Width() / 2.f, this->sprite->get_Height());
    Monocle::Entity::set_Depth(100);
    Monocle::Entity::set_Collider(System::MakeObject<Hitbox>(60.f, 80.f, -30.f, -60.f));
    Monocle::Entity::Add(this->loopingSfx = System::MakeObject<SoundSource>());
}

Memorial::Memorial(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Memorial(data->Position + offset)
{
}

void Memorial::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(scene);
    level->Add(this->text = System::MakeObject<MemorialText>(System::MakeSharedPtr(this), level->Session->Dreaming));
    if (level->Session->Dreaming)
    {
        Monocle::Entity::Add(this->dreamyText = System::MakeObject<Sprite>(GFX::Game, u"scenery/memorial/floatytext"));
        this->dreamyText->AddLoop(u"dreamy", u"", 0.1f);
        this->dreamyText->Play(u"dreamy", false, false);
        this->dreamyText->Position = Microsoft::Xna::Framework::Vector2(-this->dreamyText->get_Width() / 2.f, -33.f);
    }
    if (level->Session->Area->ID == 1 && static_cast<AreaMode>(level->Session->Area->Mode) == Celeste::AreaMode::Normal)
    {
        Audio::SetMusicParam(u"end", 1.f);
    }
}

void Memorial::Update()
{
    Monocle::Entity::Update();
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
    if (level->Paused)
    {
        this->loopingSfx->Pause();
        return;
    }
    System::SharedPtr<Player> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    bool dreaming = level->Session->Dreaming;
    this->wasShowing = this->text->Show;
    this->text->Show = (entity != nullptr && Monocle::Entity::CollideCheck(entity));
    if (this->text->Show && !this->wasShowing)
    {
        Audio::Play(dreaming ? System::String(u"event:/ui/game/memorial_dream_text_in") : System::String(u"event:/ui/game/memorial_text_in"));
        if (dreaming)
        {
            this->loopingSfx->Play(u"event:/ui/game/memorial_dream_loop", nullptr, 0.f);
            this->loopingSfx->Param(u"end", 0.f);
        }
    }
    else if (!this->text->Show && this->wasShowing)
    {
        Audio::Play(dreaming ? System::String(u"event:/ui/game/memorial_dream_text_out") : System::String(u"event:/ui/game/memorial_text_out"));
        this->loopingSfx->Param(u"end", 1.f);
        this->loopingSfx->Stop(true);
    }
    this->loopingSfx->Resume();
}

Memorial::~Memorial()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Memorial::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::Memorial::sprite", this->sprite);
    result.Add("Celeste::Memorial::text", this->text);
    result.Add("Celeste::Memorial::dreamyText", this->dreamyText);
    result.Add("Celeste::Memorial::loopingSfx", this->loopingSfx);
}
#endif

} // namespace Celeste
