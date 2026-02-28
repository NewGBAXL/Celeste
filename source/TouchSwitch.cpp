#include "TouchSwitch.h"

#include <system/scope_guard.h>
#include <functional>

#include "VertexLight.h"
#include "Switch.h"
#include "SoundSource.h"
#include "SoundEmitter.h"
#include "SeekerCollider.h"
#include "Seeker.h"
#include "PlayerCollider.h"
#include "Player.h"
#include "Monocle/Wiggler.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Engine.h"
#include "Monocle/Collider.h"
#include "Monocle/Chooser.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "HoldableCollider.h"
#include "Holdable.h"
#include "GFX.h"
#include "EntityData.h"
#include "BloomPoint.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2271043402u, ::Celeste::TouchSwitch, ThisTypeBaseTypesInfo);

System::SharedPtr<Monocle::ParticleType> TouchSwitch::P_Fire;
System::SharedPtr<Monocle::ParticleType> TouchSwitch::P_FireWhite;

System::SharedPtr<Level> TouchSwitch::get_level()
{
    return System::ExplicitCast<Celeste::Level>(Monocle::Entity::get_Scene());
}

void TouchSwitch::_anonymous_method_0(System::SharedPtr<TouchSwitch> self)
{
    this->wiggler->Start();
    for (int32_t i = 0; i < 32; i++)
    {
        float num = Calc::NextFloat(Calc::Random, 6.2831855f);
        this->get_level()->Particles->Emit(TouchSwitch::P_FireWhite, this->Position + Calc::AngleToVector(num, 6.f), num);
    }
    this->icon->Rate = 4.f;
}

void TouchSwitch::_anonymous_method_1(System::SharedPtr<TouchSwitch> self)
{
    this->ease = 0.f;
}

void TouchSwitch::_anonymous_method_2(System::SharedPtr<TouchSwitch> self)
{
    this->icon->Rate = 0.1f;
    this->icon->Play(u"idle", false, false);
    this->icon->Color = this->finishColor;
    this->ease = 1.f;
}

void TouchSwitch::_anonymous_method_3(System::SharedPtr<TouchSwitch> self, float v)
{
    this->pulse = Microsoft::Xna::Framework::Vector2::get_One() * (1.f + v * 0.25f);
}

TouchSwitch::TouchSwitch(Microsoft::Xna::Framework::Vector2 position) : Entity(position)
    , border(GFX::Game->idx_get(u"objects/touchswitch/container"))
    , icon(System::MakeObject<Sprite>(GFX::Game, u"objects/touchswitch/icon"))
    , activeColor(Microsoft::Xna::Framework::Color::get_White()), ease(0)
    , pulse(Microsoft::Xna::Framework::Vector2::get_One()), timer(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->inactiveColor = Calc::HexToColor(u"5fcde4");
    this->finishColor = Calc::HexToColor(u"f141df");
    
    Monocle::Entity::set_Depth(2000);
    Monocle::Entity::Add(this->Switch = System::MakeObject<Celeste::Switch>(false));
    Monocle::Entity::Add(System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&TouchSwitch::OnPlayer, this)), nullptr, System::MakeObject<Hitbox>(30.f, 30.f, -15.f, -15.f)));
    Monocle::Entity::Add(this->icon);
    Monocle::Entity::Add(this->bloom = System::MakeObject<BloomPoint>(0.f, 16.f));
    this->bloom->Alpha = 0.f;
    this->icon->Add(u"idle", u"", 0.f, System::MakeArray<int32_t>(1, 0));
    this->icon->Add(u"spin", u"", 0.1f, System::MakeObject<Chooser<System::String>>(u"spin", 1.f), System::MakeArray<int32_t>({0, 1, 2, 3, 4, 5}));
    this->icon->Play(u"spin", false, false);
    this->icon->Color = this->inactiveColor;
    this->icon->CenterOrigin();
    Monocle::Entity::set_Collider(System::MakeObject<Hitbox>(16.f, 16.f, -8.f, -8.f));
    Monocle::Entity::Add(System::MakeObject<HoldableCollider>(static_cast<System::Action<System::SharedPtr<Holdable>>>(System::Delegate<void(System::SharedPtr<Holdable>)>(&TouchSwitch::OnHoldable, this)), System::MakeObject<Hitbox>(20.f, 20.f, -10.f, -10.f)));
    Monocle::Entity::Add(System::MakeObject<SeekerCollider>(static_cast<System::Action<System::SharedPtr<Seeker>>>(System::Delegate<void(System::SharedPtr<Seeker>)>(&TouchSwitch::OnSeeker, this)), System::MakeObject<Hitbox>(24.f, 24.f, -12.f, -12.f)));
    this->Switch->OnActivate = std::bind(&TouchSwitch::_anonymous_method_0, this, System::MakeSharedPtr(this));
    this->Switch->OnFinish = std::bind(&TouchSwitch::_anonymous_method_1, this, System::MakeSharedPtr(this));
    this->Switch->OnStartFinished = std::bind(&TouchSwitch::_anonymous_method_2, this, System::MakeSharedPtr(this));
    Monocle::Entity::Add(this->wiggler = Wiggler::Create(0.5f, 4.f, static_cast<System::Action<float>>(std::bind(&TouchSwitch::_anonymous_method_3, this, System::MakeSharedPtr(this), std::placeholders::_1)), false, false));
    Monocle::Entity::Add(System::MakeObject<VertexLight>(Microsoft::Xna::Framework::Color::get_White(), 0.8f, 16, 32));
    Monocle::Entity::Add(this->touchSfx = System::MakeObject<SoundSource>());
}

TouchSwitch::TouchSwitch(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : TouchSwitch(data->Position + offset)
{
}

void TouchSwitch::TurnOn()
{
    if (!this->Switch->get_Activated())
    {
        this->touchSfx->Play(u"event:/game/general/touchswitch_any", nullptr, 0.f);
        if (this->Switch->Activate())
        {
            SoundEmitter::Play(u"event:/game/general/touchswitch_last_oneshot");
            Monocle::Entity::Add(System::MakeObject<SoundSource>(u"event:/game/general/touchswitch_last_cutoff"));
        }
    }
}

void TouchSwitch::OnPlayer(System::SharedPtr<Player> player)
{
    this->TurnOn();
}

void TouchSwitch::OnHoldable(System::SharedPtr<Holdable> h)
{
    this->TurnOn();
}

void TouchSwitch::OnSeeker(System::SharedPtr<Seeker> seeker)
{
    if (Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->InsideCamera(this->Position, 10.f))
    {
        this->TurnOn();
    }
}

void TouchSwitch::Update()
{
    this->timer += Engine::get_DeltaTime() * 8.f;
    this->ease = Calc::Approach(this->ease, (this->Switch->get_Finished() || this->Switch->get_Activated()) ? 1.f : 0.f, Engine::get_DeltaTime() * 2.f);
    this->icon->Color = Microsoft::Xna::Framework::Color::Lerp(this->inactiveColor, this->Switch->get_Finished() ? this->finishColor : this->activeColor, this->ease);
    this->icon->Color *= 0.5f + ((float)System::Math::Sin((double)this->timer) + 1.f) / 2.f * (1.f - this->ease) * 0.5f + 0.5f * this->ease;
    this->bloom->Alpha = this->ease;
    if (this->Switch->get_Finished())
    {
        if (this->icon->Rate > 0.1f)
        {
            this->icon->Rate -= 2.f * Engine::get_DeltaTime();
            if (this->icon->Rate <= 0.1f)
            {
                this->icon->Rate = 0.1f;
                this->wiggler->Start();
                this->icon->Play(u"idle", false, false);
                this->get_level()->Displacement->AddBurst(this->Position, 0.6f, 4.f, 28.f, 0.2f, nullptr, nullptr);
            }
        }
        else if (Monocle::Entity::get_Scene()->OnInterval(0.03f))
        {
            Microsoft::Xna::Framework::Vector2 position = this->Position + Microsoft::Xna::Framework::Vector2(0.f, 1.f) + Calc::AngleToVector(Calc::NextAngle(Calc::Random), 5.f);
            this->get_level()->ParticlesBG->Emit(TouchSwitch::P_Fire, position);
        }
    }
    Monocle::Entity::Update();
}

void TouchSwitch::Render()
{
    this->border->DrawCentered(this->Position + Microsoft::Xna::Framework::Vector2(0.f, -1.f), Microsoft::Xna::Framework::Color::get_Black());
    this->border->DrawCentered(this->Position, this->icon->Color, this->pulse);
    Monocle::Entity::Render();
}

TouchSwitch::~TouchSwitch()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void TouchSwitch::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::TouchSwitch::Switch", this->Switch);
    result.Add("Celeste::TouchSwitch::touchSfx", this->touchSfx);
    result.Add("Celeste::TouchSwitch::border", this->border);
    result.Add("Celeste::TouchSwitch::icon", this->icon);
    result.Add("Celeste::TouchSwitch::inactiveColor", this->inactiveColor);
    result.Add("Celeste::TouchSwitch::activeColor", this->activeColor);
    result.Add("Celeste::TouchSwitch::finishColor", this->finishColor);
    result.Add("Celeste::TouchSwitch::wiggler", this->wiggler);
    result.Add("Celeste::TouchSwitch::pulse", this->pulse);
    result.Add("Celeste::TouchSwitch::bloom", this->bloom);
}
#endif

} // namespace Celeste
