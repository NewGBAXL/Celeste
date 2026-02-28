#include "Torch.h"

#include <system/scope_guard.h>
#include <functional>

#include "VertexLight.h"
#include "PlayerCollider.h"
#include "Player.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Ease.h"
#include "Monocle/Collider.h"
#include "Level.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "BloomPoint.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2367152979u, ::Celeste::Torch, ThisTypeBaseTypesInfo);

System::SharedPtr<Monocle::ParticleType> Torch::P_OnLight;
const float Torch::BloomAlpha = 0.5f;
const int32_t Torch::StartRadius = 48;
const int32_t Torch::EndRadius = 64;
Microsoft::Xna::Framework::Color Torch::Color;
Microsoft::Xna::Framework::Color Torch::StartLitColor;

Torch::__StaticConstructor__ Torch::s_constructor__;

System::String Torch::get_FlagName()
{
    return System::String(u"torch_") + this->id.get_Key();
}

Torch::Torch(EntityID id, Microsoft::Xna::Framework::Vector2 position, bool startLit) : Entity(position), lit(false)
    , startLit(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->id = id;
    this->startLit = startLit;
    Monocle::Entity::set_Collider(System::MakeObject<Hitbox>(32.f, 32.f, -16.f, -16.f));
    Monocle::Entity::Add(System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&Torch::OnPlayer, this)), nullptr, nullptr));
    Monocle::Entity::Add(this->light = System::MakeObject<VertexLight>(Torch::Color, 1.f, 48, 64));
    Monocle::Entity::Add(this->bloom = System::MakeObject<BloomPoint>(0.5f, 8.f));
    this->bloom->Visible = false;
    this->light->Visible = false;
    Monocle::Entity::set_Depth(2000);
    if (startLit)
    {
        this->light->Color = Torch::StartLitColor;
        Monocle::Entity::Add(this->sprite = GFX::SpriteBank->Create(u"litTorch"));
        return;
    }
    Monocle::Entity::Add(this->sprite = GFX::SpriteBank->Create(u"torch"));
}

Torch::Torch(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset, EntityID id)
    : Torch(id, data->Position + offset, data->Bool(u"startLit", false))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
}

void Torch::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    if (this->startLit || Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Session->GetFlag(this->get_FlagName()))
    {
        this->bloom->Visible = (this->light->Visible = true);
        this->lit = true;
        this->Collidable = false;
        this->sprite->Play(u"on", false, false);
    }
}

void Torch::_anonymous_method_0(System::SharedPtr<Torch> self, System::SharedPtr<Monocle::Tween> t)
{
    this->light->Color = Microsoft::Xna::Framework::Color::Lerp(Microsoft::Xna::Framework::Color::get_White(), Torch::Color, t->get_Eased());
    this->light->set_StartRadius(48.f + (1.f - t->get_Eased()) * 32.f);
    this->light->set_EndRadius(64.f + (1.f - t->get_Eased()) * 32.f);
    this->bloom->Alpha = 0.5f + 0.5f * (1.f - t->get_Eased());
}

void Torch::OnPlayer(System::SharedPtr<Player> player)
{
    if (!this->lit)
    {
        Audio::Play(u"event:/game/05_mirror_temple/torch_activate", this->Position);
        this->lit = true;
        this->bloom->Visible = true;
        this->light->Visible = true;
        this->Collidable = false;
        this->sprite->Play(u"turnOn", false, false);
        System::SharedPtr<Tween> tween = Tween::Create(Monocle::Tween::TweenMode::Oneshot, Ease::BackOut, 1.f, true);
        tween->OnUpdate = std::bind(&Torch::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1);
        Monocle::Entity::Add(tween);
        Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Session->SetFlag(this->get_FlagName(), true);
        Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->ParticlesFG->Emit(Torch::P_OnLight, 12, this->Position, Microsoft::Xna::Framework::Vector2(3.f, 3.f));
    }
}

Torch::__StaticConstructor__::__StaticConstructor__()
{
    Color = Microsoft::Xna::Framework::Color::Lerp(Microsoft::Xna::Framework::Color::get_White(), Microsoft::Xna::Framework::Color::get_Cyan(), 0.5f);
    StartLitColor = Microsoft::Xna::Framework::Color::Lerp(Microsoft::Xna::Framework::Color::get_White(), Microsoft::Xna::Framework::Color::get_Orange(), 0.5f);
}

Torch::~Torch()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Torch::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::Torch::id", this->id);
    result.Add("Celeste::Torch::light", this->light);
    result.Add("Celeste::Torch::bloom", this->bloom);
    result.Add("Celeste::Torch::sprite", this->sprite);
}
#endif

} // namespace Celeste
