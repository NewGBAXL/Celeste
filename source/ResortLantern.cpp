#include "ResortLantern.h"

#include <system/setters_wrap.h>
#include <system/scope_guard.h>
#include <system/random.h>
#include <functional>

#include "VertexLight.h"
#include "SoundSource.h"
#include "Solid.h"
#include "PlayerCollider.h"
#include "Player.h"
#include "Monocle/Wiggler.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Hitbox.h"
#include "Monocle/GraphicsComponent.h"
#include "Monocle/Engine.h"
#include "Monocle/Collider.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "GFX.h"
#include "EntityData.h"
#include "BloomPoint.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(333164908u, ::Celeste::ResortLantern, ThisTypeBaseTypesInfo);

void ResortLantern::_anonymous_method_0(System::SharedPtr<ResortLantern> self, float v)
{
    this->lantern->Rotation = v * (float)this->mult * 0.017453292f * 30.f;
}

ResortLantern::ResortLantern(Microsoft::Xna::Framework::Vector2 position) : Entity(position), collideTimer(0), mult(0)
    , alphaTimer(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Collider(System::MakeObject<Hitbox>(8.f, 8.f, -4.f, -4.f));
    Monocle::Entity::set_Depth(2000);
    Monocle::Entity::Add(System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&ResortLantern::OnPlayer, this)), nullptr, nullptr));
    this->holder = System::MakeObject<Image>(GFX::Game->idx_get(u"objects/resortLantern/holder"));
    this->holder->CenterOrigin();
    Monocle::Entity::Add(this->holder);
    this->lantern = System::MakeObject<Sprite>(GFX::Game, u"objects/resortLantern/");
    this->lantern->AddLoop(u"light", u"lantern", 0.3f, System::MakeArray<int32_t>({0, 0, 1, 2, 1}));
    this->lantern->Play(u"light", false, false);
    this->lantern->Origin = Microsoft::Xna::Framework::Vector2(7.f, 7.f);
    this->lantern->Position = Microsoft::Xna::Framework::Vector2(-1.f, -5.f);
    Monocle::Entity::Add(this->lantern);
    this->wiggler = Wiggler::Create(2.5f, 1.2f, static_cast<System::Action<float>>(std::bind(&ResortLantern::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1)), false, false);
    this->wiggler->StartZero = true;
    Monocle::Entity::Add(this->wiggler);
    Monocle::Entity::Add(this->light = System::MakeObject<VertexLight>(Microsoft::Xna::Framework::Color::get_White(), 0.95f, 32, 64));
    Monocle::Entity::Add(this->bloom = System::MakeObject<BloomPoint>(0.8f, 8.f));
    Monocle::Entity::Add(this->sfx = System::MakeObject<SoundSource>());
}

ResortLantern::ResortLantern(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : ResortLantern(data->Position + offset)
{
}

void ResortLantern::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Awake(scene);
    if (Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX() * 8.f))
    {
        this->holder->Scale.X = -1.f;
        this->lantern->Scale.X = -1.f;
        System::setter_add_wrap(this->lantern.GetPointer(), &GraphicsComponent::get_X, &GraphicsComponent::set_X, 2.f);
    }
}

void ResortLantern::Update()
{
    Monocle::Entity::Update();
    if (this->collideTimer > 0.f)
    {
        this->collideTimer -= Engine::get_DeltaTime();
    }
    this->alphaTimer += Engine::get_DeltaTime();
    this->bloom->Alpha = (this->light->Alpha = 0.95f + (float)System::Math::Sin((double)(this->alphaTimer * 1.f)) * 0.05f);
}

void ResortLantern::OnPlayer(System::SharedPtr<Player> player)
{
    if (this->collideTimer <= 0.f)
    {
        if (player->Speed != Microsoft::Xna::Framework::Vector2::get_Zero())
        {
            this->sfx->Play(u"event:/game/03_resort/lantern_bump", nullptr, 0.f);
            this->collideTimer = 0.5f;
            this->mult = Calc::Choose(Calc::Random, 1, -1);
            this->wiggler->Start();
            return;
        }
    }
    else
    {
        this->collideTimer = 0.5f;
    }
}

ResortLantern::~ResortLantern()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void ResortLantern::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::ResortLantern::holder", this->holder);
    result.Add("Celeste::ResortLantern::lantern", this->lantern);
    result.Add("Celeste::ResortLantern::wiggler", this->wiggler);
    result.Add("Celeste::ResortLantern::light", this->light);
    result.Add("Celeste::ResortLantern::bloom", this->bloom);
    result.Add("Celeste::ResortLantern::sfx", this->sfx);
}
#endif

} // namespace Celeste
