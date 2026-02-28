#include "StrawberryPoints.h"

#include <system/setters_wrap.h>
#include <system/scope_guard.h>
#include <functional>

#include "VertexLight.h"
#include "Tags.h"
#include "Strawberry.h"
#include "Monocle/Tracker.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/Engine.h"
#include "Monocle/Camera.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Level.h"
#include "GFX.h"
#include "BloomPoint.h"
#include "Achievements.h"
#include "Achievement.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(195690875u, ::Celeste::StrawberryPoints, ThisTypeBaseTypesInfo);

StrawberryPoints::StrawberryPoints(Microsoft::Xna::Framework::Vector2 position, bool ghostberry, int32_t index, bool moonberry)
    : Entity(position), ghostberry(false), moonberry(false), index(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->sprite = GFX::SpriteBank->Create(u"strawberry"));
    Monocle::Entity::Add(this->light = System::MakeObject<VertexLight>(Microsoft::Xna::Framework::Color::get_White(), 1.f, 16, 24));
    Monocle::Entity::Add(this->bloom = System::MakeObject<BloomPoint>(1.f, 12.f));
    Monocle::Entity::set_Depth(-2000100);
    Monocle::Entity::set_Tag((BitTag::to_Int32(Tags::Persistent) | BitTag::to_Int32(Tags::TransitionUpdate) | BitTag::to_Int32(Tags::FrozenUpdate)));
    this->ghostberry = ghostberry;
    this->moonberry = moonberry;
    this->index = index;
}

void StrawberryPoints::_anonymous_method_0(System::SharedPtr<StrawberryPoints> self, System::String a)
{
    Monocle::Entity::RemoveSelf();
}

void StrawberryPoints::Added(System::SharedPtr<Monocle::Scene> scene)
{
    this->index = System::Math::Min(5, this->index);
    if (this->index >= 5)
    {
        Achievements::Register(Celeste::Achievement::ONEUP);
    }
    if (this->moonberry)
    {
        this->sprite->Play(u"fade_wow", false, false);
    }
    else
    {
        this->sprite->Play(System::String(u"fade") + this->index, false, false);
    }
    this->sprite->OnFinish = std::bind(&StrawberryPoints::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1);
    Monocle::Entity::Added(scene);
    
    {
        auto entity_enumerator = (Monocle::Entity::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<StrawberryPoints> >())->GetEnumerator();
        while (entity_enumerator->MoveNext())
        {
            auto&& entity = entity_enumerator->get_Current();
            
            if (entity != this && Microsoft::Xna::Framework::Vector2::DistanceSquared(entity->Position, this->Position) <= 256.f)
            {
                entity->RemoveSelf();
            }
        }
    }
    this->burst = (System::AsCast<Celeste::Level>(scene))->Displacement->AddBurst(this->Position, 0.3f, 16.f, 24.f, 0.3f, nullptr, nullptr);
}

void StrawberryPoints::Update()
{
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
    if (level->Frozen)
    {
        if (this->burst != nullptr)
        {
            this->burst->AlphaFrom = (this->burst->AlphaTo = 0.f);
            this->burst->Percent = this->burst->Duration;
        }
        return;
    }
    Monocle::Entity::Update();
    System::SharedPtr<Camera> camera = level->Camera;
    System::setter_sub_wrap(static_cast<Entity*>(this), &Entity::get_Y, &Entity::set_Y, 8.f * Engine::get_DeltaTime());
    Monocle::Entity::set_X(Calc::Clamp(Monocle::Entity::get_X(), camera->get_Left() + 8.f, camera->get_Right() - 8.f));
    Monocle::Entity::set_Y(Calc::Clamp(Monocle::Entity::get_Y(), camera->get_Top() + 8.f, camera->get_Bottom() - 8.f));
    this->light->Alpha = Calc::Approach(this->light->Alpha, 0.f, Engine::get_DeltaTime() * 4.f);
    this->bloom->Alpha = this->light->Alpha;
    System::SharedPtr<ParticleType> particleType = this->ghostberry ? Strawberry::P_GhostGlow : Strawberry::P_Glow;
    if (this->moonberry && !this->ghostberry)
    {
        particleType = Strawberry::P_MoonGlow;
    }
    if (Monocle::Entity::get_Scene()->OnInterval(0.05f))
    {
        if (this->sprite->Color == particleType->Color2)
        {
            this->sprite->Color = particleType->Color;
        }
        else
        {
            this->sprite->Color = particleType->Color2;
        }
    }
    if (Monocle::Entity::get_Scene()->OnInterval(0.06f) && this->sprite->get_CurrentAnimationFrame() > 11)
    {
        level->ParticlesFG->Emit(particleType, 1, this->Position + Microsoft::Xna::Framework::Vector2::get_UnitY() * -2.f, Microsoft::Xna::Framework::Vector2(8.f, 4.f));
    }
}

StrawberryPoints::~StrawberryPoints()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void StrawberryPoints::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::StrawberryPoints::sprite", this->sprite);
    result.Add("Celeste::StrawberryPoints::light", this->light);
    result.Add("Celeste::StrawberryPoints::bloom", this->bloom);
    result.Add("Celeste::StrawberryPoints::burst", this->burst);
}
#endif

} // namespace Celeste
