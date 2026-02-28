#include "SeekerEffectsController.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <cstdint>

#include "Tags.h"
#include "Seeker.h"
#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/Engine.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Level.h"
#include "Distort.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3145997072u, ::Celeste::SeekerEffectsController, ThisTypeBaseTypesInfo);

SeekerEffectsController::SeekerEffectsController() : enabled(true), randomAnxietyOffset(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::Global));
}

void SeekerEffectsController::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(scene);
    level->Session->Audio->Music->Layer(3, 0.f);
    level->Session->Audio->Apply(false);
}

void SeekerEffectsController::Update()
{
    Monocle::Entity::Update();
    if (this->enabled)
    {
        if (Monocle::Entity::get_Scene()->OnInterval(0.05f))
        {
            this->randomAnxietyOffset = Calc::Range(Calc::Random, -0.2f, 0.2f);
        }
        Microsoft::Xna::Framework::Vector2 position = (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Camera->Position;
        System::SharedPtr<Player> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        float target;
        float num4;
        if (entity != nullptr && !entity->get_Dead())
        {
            float num = -1.f;
            float num2 = -1.f;
            
            {
                auto entity2_enumerator = (Monocle::Entity::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<Seeker> >())->GetEnumerator();
                while (entity2_enumerator->MoveNext())
                {
                    auto&& entity2 = entity2_enumerator->get_Current();
                    
                    System::SharedPtr<Seeker> seeker = System::ExplicitCast<Celeste::Seeker>(entity2);
                    float num3 = Microsoft::Xna::Framework::Vector2::DistanceSquared(entity->get_Center(), seeker->get_Center());
                    if (!seeker->get_Regenerating())
                    {
                        if (num < 0.f)
                        {
                            num = num3;
                        }
                        else
                        {
                            num = System::Math::Min(num, num3);
                        }
                    }
                    if (seeker->get_Attacking())
                    {
                        if (num2 < 0.f)
                        {
                            num2 = num3;
                        }
                        else
                        {
                            num2 = System::Math::Min(num2, num3);
                        }
                    }
                }
            }
            if (num2 >= 0.f)
            {
                target = Calc::ClampedMap(num2, 256.f, 4096.f, 0.5f, 1.f);
            }
            else
            {
                target = 1.f;
            }
            Distort::set_AnxietyOrigin(Microsoft::Xna::Framework::Vector2((entity->get_Center().X - position.X) / 320.f, (entity->get_Center().Y - position.Y) / 180.f));
            if (num >= 0.f)
            {
                num4 = Calc::ClampedMap(num, 256.f, 16384.f, 1.f, 0.f);
            }
            else
            {
                num4 = 0.f;
            }
        }
        else
        {
            target = 1.f;
            num4 = 0.f;
        }
        Engine::TimeRate = Calc::Approach(Engine::TimeRate, target, 4.f * Engine::get_DeltaTime());
        Distort::set_GameRate(Calc::Approach(Distort::get_GameRate(), Calc::Map(Engine::TimeRate, 0.5f, 1.f, 0.f, 1.f), Engine::get_DeltaTime() * 2.f));
        Distort::set_Anxiety(Calc::Approach(Distort::get_Anxiety(), (0.5f + this->randomAnxietyOffset) * num4, 8.f * Engine::get_DeltaTime()));
        if (Engine::TimeRate == 1.f && Distort::get_GameRate() == 1.f && Distort::get_Anxiety() == 0.f && Monocle::Entity::get_Scene()->get_Tracker()->CountEntities<System::SharedPtr<Seeker> >() == 0)
        {
            this->enabled = false;
            return;
        }
    }
    else if (Monocle::Entity::get_Scene()->get_Tracker()->CountEntities<System::SharedPtr<Seeker> >() > 0)
    {
        this->enabled = true;
    }
}

SeekerEffectsController::~SeekerEffectsController()
{
}

} // namespace Celeste
