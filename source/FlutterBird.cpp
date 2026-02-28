#include "FlutterBird.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/math.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator_ng.h>
#include <system/collections/ienumerator.h>

#include "SoundSource.h"
#include "Player.h"
#include "ParticleTypes.h"
#include "Monocle/Tracker.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/SimpleCurve.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "Level.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3569966764u, ::Celeste::FlutterBird, ThisTypeBaseTypesInfo);

System::ArrayPtr<Microsoft::Xna::Framework::Color> FlutterBird::colors;

FlutterBird::__StaticConstructor__ FlutterBird::s_constructor__;

FlutterBird::FlutterBird(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Entity(data->Position + offset), flyingAway(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Depth(-9999);
    this->start = this->Position;
    Monocle::Entity::Add(this->sprite = GFX::SpriteBank->Create(u"flutterbird"));
    this->sprite->Color = Calc::Choose(Calc::Random, FlutterBird::colors);
    Monocle::Entity::Add(this->routine = System::MakeObject<Coroutine>(this->IdleRoutine(), true));
    Monocle::Entity::Add(this->flyawaySfx = System::MakeObject<SoundSource>());
    Monocle::Entity::Add(this->tweetingSfx = System::MakeObject<SoundSource>());
    this->tweetingSfx->Play(u"event:/game/general/birdbaby_tweet_loop", nullptr, 0.f);
}

void FlutterBird::Update()
{
    this->sprite->Scale.X = Calc::Approach(this->sprite->Scale.X, (float)System::Math::Sign(this->sprite->Scale.X), 4.f * Engine::get_DeltaTime());
    this->sprite->Scale.Y = Calc::Approach(this->sprite->Scale.Y, 1.f, 4.f * Engine::get_DeltaTime());
    Monocle::Entity::Update();
}

System::SharedPtr<System::Collections::IEnumerator> FlutterBird::IdleRoutine()
{
    for (; ; )
    {
        System::SharedPtr<Player> player = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        float delay = 0.25f + Calc::NextFloat(Calc::Random, 1.f);
        for (float p = 0.f; p < delay; p += Engine::get_DeltaTime())
        {
            if (player != nullptr && System::Math::Abs(player->get_X() - Monocle::Entity::get_X()) < 48.f && player->get_Y() > Monocle::Entity::get_Y() - 40.f && player->get_Y() < Monocle::Entity::get_Y() + 8.f)
            {
                this->FlyAway(System::Math::Sign(Monocle::Entity::get_X() - player->get_X()), Calc::NextFloat(Calc::Random, 0.2f));
            }
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
        Audio::Play(u"event:/game/general/birdbaby_hop", this->Position);
        Microsoft::Xna::Framework::Vector2 target = this->start + Microsoft::Xna::Framework::Vector2(-4.f + Calc::NextFloat(Calc::Random, 8.f), 0.f);
        this->sprite->Scale.X = (float)System::Math::Sign(target.X - this->Position.X);
        SimpleCurve bezier(this->Position, target, (this->Position + target) / 2.f - Microsoft::Xna::Framework::Vector2::get_UnitY() * 14.f);
        for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() * 4.f)
        {
            this->Position = bezier.GetPoint(p);
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
        this->sprite->Scale.X = (float)System::Math::Sign(this->sprite->Scale.X) * 1.4f;
        this->sprite->Scale.Y = 0.6f;
        this->Position = target;
        player.reset();
        target = System::Default<Microsoft::Xna::Framework::Vector2>();
        bezier = System::Default<SimpleCurve>();
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> FlutterBird::FlyAwayRoutine(int32_t direction, float delay)
{
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return delay;
    
    this->sprite->Play(u"fly", false, false);
    this->sprite->Scale.X = (float)(-(float)direction) * 1.25f;
    this->sprite->Scale.Y = 1.25f;
    level->ParticlesFG->Emit(Calc::Choose(Calc::Random, System::MakeArray<System::SharedPtr<Monocle::ParticleType>>({ParticleTypes::Dust})), this->Position, -1.5707964f);
    Microsoft::Xna::Framework::Vector2 from = this->Position;
    Microsoft::Xna::Framework::Vector2 to = this->Position + Microsoft::Xna::Framework::Vector2((float)(direction * 4), -8.f);
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() * 3.f)
    {
        this->Position = from + (to - from) * Ease::CubeOut(p);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    from = System::Default<Microsoft::Xna::Framework::Vector2>();
    to = System::Default<Microsoft::Xna::Framework::Vector2>();
    Monocle::Entity::set_Depth(-10001);
    this->sprite->Scale.X = -this->sprite->Scale.X;
    to = Microsoft::Xna::Framework::Vector2((float)direction, -4.f) * 8.f;
    while (Monocle::Entity::get_Y() + 8.f > (float)level->get_Bounds().get_Top())
    {
        to += Microsoft::Xna::Framework::Vector2((float)(direction * 64), -128.f) * Engine::get_DeltaTime();
        this->Position += to * Engine::get_DeltaTime();
        if (Monocle::Entity::get_Scene()->OnInterval(0.1f) && Monocle::Entity::get_Y() > level->Camera->Top + 32.f)
        {
            auto entity_enumerator = (Monocle::Entity::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<FlutterBird> >())->GetEnumerator();
            while (entity_enumerator->MoveNext())
            {
                auto&& entity = entity_enumerator->get_Current();
                
                if (System::Math::Abs(Monocle::Entity::get_X() - entity->get_X()) < 48.f && System::Math::Abs(Monocle::Entity::get_Y() - entity->get_Y()) < 48.f && !(System::AsCast<Celeste::FlutterBird>(entity))->flyingAway)
                {
                    (System::AsCast<Celeste::FlutterBird>(entity))->FlyAway(direction, Calc::NextFloat(Calc::Random, 0.25f));
                }
            }
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    to = System::Default<Microsoft::Xna::Framework::Vector2>();
    Monocle::Entity::get_Scene()->Remove(System::MakeSharedPtr(this));
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void FlutterBird::FlyAway(int32_t direction, float delay)
{
    if (!this->flyingAway)
    {
        this->tweetingSfx->Stop(true);
        this->flyingAway = true;
        this->flyawaySfx->Play(u"event:/game/general/birdbaby_flyaway", nullptr, 0.f);
        Monocle::Entity::Remove(this->routine);
        Monocle::Entity::Add(this->routine = System::MakeObject<Coroutine>(this->FlyAwayRoutine(direction, delay), true));
    }
}

FlutterBird::__StaticConstructor__::__StaticConstructor__()
{
    colors = System::MakeArray<Microsoft::Xna::Framework::Color>({Calc::HexToColor(u"89fbff"), Calc::HexToColor(u"f0fc6c"), Calc::HexToColor(u"f493ff"), Calc::HexToColor(u"93baff")});
}

FlutterBird::~FlutterBird()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void FlutterBird::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::FlutterBird::sprite", this->sprite);
    result.Add("Celeste::FlutterBird::start", this->start);
    result.Add("Celeste::FlutterBird::routine", this->routine);
    result.Add("Celeste::FlutterBird::tweetingSfx", this->tweetingSfx);
    result.Add("Celeste::FlutterBird::flyawaySfx", this->flyawaySfx);
}
#endif

} // namespace Celeste
