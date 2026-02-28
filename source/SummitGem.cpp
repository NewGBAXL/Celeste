#include "SummitGem.h"

#include <system/scope_guard.h>
#include <system/collections/ienumerator_ng.h>
#include <functional>

#include "Tags.h"
#include "SoundEmitter.h"
#include "SlashFx.h"
#include "Session.h"
#include "SaveData.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "PlayerCollider.h"
#include "Player.h"
#include "Monocle/Wiggler.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/Image.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Collider.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "Input.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "Celeste.h"
#include "Audio.h"
#include "AbsorbOrb.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3963216498u, ::Celeste::SummitGem::BgFlash, ThisTypeBaseTypesInfo);

SummitGem::BgFlash::BgFlash() : alpha(1.f)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Depth(10100);
    Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::Persistent));
}

void SummitGem::BgFlash::Update()
{
    Monocle::Entity::Update();
    this->alpha = Calc::Approach(this->alpha, 0.f, Engine::get_DeltaTime() * 0.5f);
    if (this->alpha <= 0.f)
    {
        Monocle::Entity::RemoveSelf();
    }
}

void SummitGem::BgFlash::Render()
{
    Microsoft::Xna::Framework::Vector2 position = (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Camera->Position;
    Draw::Rect(position.X - 10.f, position.Y - 10.f, 340.f, 200.f, Microsoft::Xna::Framework::Color::get_Black() * this->alpha);
}

SummitGem::BgFlash::~BgFlash()
{
}


RTTI_INFO_IMPL_HASH(3733691481u, ::Celeste::SummitGem, ThisTypeBaseTypesInfo);

System::SharedPtr<Monocle::ParticleType> SummitGem::P_Shatter;
System::ArrayPtr<Microsoft::Xna::Framework::Color> SummitGem::GemColors;

SummitGem::__StaticConstructor__ SummitGem::s_constructor__;

void SummitGem::_anonymous_method_0(System::SharedPtr<SummitGem> self, float f)
{
    this->sprite->Scale = Microsoft::Xna::Framework::Vector2::get_One() * (1.f + f * 0.3f);
}

SummitGem::SummitGem(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 position, EntityID gid)
    : Entity(data->Position + position), GemID(0), bounceSfxDelay(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->GID = gid;
    this->GemID = data->Int(u"gem", 0);
    Monocle::Entity::set_Collider(System::MakeObject<Hitbox>(12.f, 12.f, -6.f, -6.f));
    Monocle::Entity::Add(this->sprite = System::MakeObject<Sprite>(GFX::Game, System::String(u"collectables/summitgems/") + this->GemID + u"/gem"));
    this->sprite->AddLoop(u"idle", u"", 0.08f);
    this->sprite->Play(u"idle", false, false);
    this->sprite->CenterOrigin();
    if (SaveData::Instance->SummitGems != nullptr && SaveData::Instance->SummitGems[this->GemID])
    {
        this->sprite->Color = Microsoft::Xna::Framework::Color::get_White() * 0.5f;
    }
    Monocle::Entity::Add(this->scaleWiggler = Wiggler::Create(0.5f, 4.f, static_cast<System::Action<float>>(std::bind(&SummitGem::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1)), false, false));
    this->moveWiggler = Wiggler::Create(0.8f, 2.f, static_cast<System::Action<float>>(nullptr), false, false);
    this->moveWiggler->StartZero = true;
    Monocle::Entity::Add(this->moveWiggler);
    Monocle::Entity::Add(System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&SummitGem::OnPlayer, this)), nullptr, nullptr));
}

void SummitGem::OnPlayer(System::SharedPtr<Player> player)
{
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
    if (player->get_DashAttacking())
    {
        Monocle::Entity::Add(System::MakeObject<Coroutine>(this->SmashRoutine(player, level), true));
        return;
    }
    player->PointBounce(Monocle::Entity::get_Center());
    this->moveWiggler->Start();
    this->scaleWiggler->Start();
    this->moveWiggleDir = Calc::SafeNormalize((Monocle::Entity::get_Center() - player->get_Center()), Microsoft::Xna::Framework::Vector2::get_UnitY());
    Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Medium);
    if (this->bounceSfxDelay <= 0.f)
    {
        Audio::Play(u"event:/game/general/crystalheart_bounce", this->Position);
        this->bounceSfxDelay = 0.1f;
    }
}

System::SharedPtr<System::Collections::IEnumerator> SummitGem::SmashRoutine(System::SharedPtr<Player> player, System::SharedPtr<Level> level)
{
    this->Visible = false;
    this->Collidable = false;
    player->Stamina = 110.f;
    SoundEmitter::Play(u"event:/game/07_summit/gem_get", System::MakeSharedPtr(this), nullptr);
    System::SharedPtr<Session> session = (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Session;
    session->DoNotLoad->TryAdd(this->GID);
    session->SummitGems[this->GemID] = true;
    SaveData::Instance->RegisterSummitGem(this->GemID);
    level->Shake(0.3f);
    Celeste::Celeste::Freeze(0.1f);
    SummitGem::P_Shatter->Color = SummitGem::GemColors[this->GemID];
    float num = Calc::Angle(player->Speed);
    level->ParticlesFG->Emit(SummitGem::P_Shatter, 5, this->Position, Microsoft::Xna::Framework::Vector2::get_One() * 4.f, num - 1.5707964f);
    level->ParticlesFG->Emit(SummitGem::P_Shatter, 5, this->Position, Microsoft::Xna::Framework::Vector2::get_One() * 4.f, num + 1.5707964f);
    SlashFx::Burst(this->Position, num);
    for (int32_t i = 0; i < 10; i++)
    {
        Monocle::Entity::get_Scene()->Add(System::MakeObject<AbsorbOrb>(this->Position, player, nullptr));
    }
    level->Flash(Microsoft::Xna::Framework::Color::get_White(), true);
    Monocle::Entity::get_Scene()->Add(System::MakeObject<SummitGem::BgFlash>());
    Engine::TimeRate = 0.5f;
    while (Engine::TimeRate < 1.f)
    {
        Engine::TimeRate += Engine::get_RawDeltaTime() * 0.5f;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    Monocle::Entity::RemoveSelf();
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void SummitGem::Update()
{
    Monocle::Entity::Update();
    this->bounceSfxDelay -= Engine::get_DeltaTime();
    this->sprite->Position = this->moveWiggleDir * this->moveWiggler->get_Value() * -8.f;
}

SummitGem::__StaticConstructor__::__StaticConstructor__()
{
    GemColors = System::MakeArray<Microsoft::Xna::Framework::Color>({Calc::HexToColor(u"9ee9ff"), Calc::HexToColor(u"54baff"), Calc::HexToColor(u"90ff2d"), Calc::HexToColor(u"ffd300"), Calc::HexToColor(u"ff609d"), Calc::HexToColor(u"c5e1ba")});
}

SummitGem::~SummitGem()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void SummitGem::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::SummitGem::GID", this->GID);
    result.Add("Celeste::SummitGem::sprite", this->sprite);
    result.Add("Celeste::SummitGem::scaleWiggler", this->scaleWiggler);
    result.Add("Celeste::SummitGem::moveWiggleDir", this->moveWiggleDir);
    result.Add("Celeste::SummitGem::moveWiggler", this->moveWiggler);
}
#endif

} // namespace Celeste
