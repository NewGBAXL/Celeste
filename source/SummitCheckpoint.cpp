#include "SummitCheckpoint.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/convert.h>

#include "Player.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Engine.h"
#include "Monocle/Collider.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2254259695u, ::Celeste::SummitCheckpoint::ConfettiRenderer::Particle, ThisTypeBaseTypesInfo);

SummitCheckpoint::ConfettiRenderer::Particle::Particle() : Timer(0), Percent(0), Duration(0), Alpha(0), Approach(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void SummitCheckpoint::ConfettiRenderer::Particle::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::SummitCheckpoint::ConfettiRenderer::Particle::Position", this->Position);
    result.Add("Celeste::SummitCheckpoint::ConfettiRenderer::Particle::Color", this->Color);
    result.Add("Celeste::SummitCheckpoint::ConfettiRenderer::Particle::Speed", this->Speed);
}
#endif


RTTI_INFO_IMPL_HASH(2621870249u, ::Celeste::SummitCheckpoint::ConfettiRenderer, ThisTypeBaseTypesInfo);

System::ArrayPtr<Microsoft::Xna::Framework::Color> SummitCheckpoint::ConfettiRenderer::confettiColors;

SummitCheckpoint::ConfettiRenderer::__StaticConstructor__ SummitCheckpoint::ConfettiRenderer::s_constructor__;

SummitCheckpoint::ConfettiRenderer::ConfettiRenderer(Microsoft::Xna::Framework::Vector2 position) : Entity(position)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->particles = System::MakeArray<Celeste::SummitCheckpoint::ConfettiRenderer::Particle>(30);
    
    Monocle::Entity::set_Depth(-10010);
    for (int32_t i = 0; i < this->particles->get_Length(); i++)
    {
        this->particles[i].Position = this->Position + Microsoft::Xna::Framework::Vector2((float)Calc::Range(Calc::Random, -3, 3), (float)Calc::Range(Calc::Random, -3, 3));
        this->particles[i].Color = Calc::Choose(Calc::Random, SummitCheckpoint::ConfettiRenderer::confettiColors);
        this->particles[i].Timer = Calc::NextFloat(Calc::Random);
        this->particles[i].Duration = (float)Calc::Range(Calc::Random, 2, 4);
        this->particles[i].Alpha = 1.f;
        float angleRadians = -1.5707964f + Calc::Range(Calc::Random, -0.5f, 0.5f);
        int32_t num = Calc::Range(Calc::Random, 140, 220);
        this->particles[i].Speed = Calc::AngleToVector(angleRadians, (float)num);
    }
}

void SummitCheckpoint::ConfettiRenderer::Update()
{
    for (int32_t i = 0; i < this->particles->get_Length(); i++)
    {
        System::ArrayPtr<SummitCheckpoint::ConfettiRenderer::Particle> array = this->particles;
        int32_t num = i;
        array[num].Position = array[num].Position + this->particles[i].Speed * Engine::get_DeltaTime();
        this->particles[i].Speed.X = Calc::Approach(this->particles[i].Speed.X, 0.f, 80.f * Engine::get_DeltaTime());
        this->particles[i].Speed.Y = Calc::Approach(this->particles[i].Speed.Y, 20.f, 500.f * Engine::get_DeltaTime());
        System::ArrayPtr<SummitCheckpoint::ConfettiRenderer::Particle> array2 = this->particles;
        int32_t num2 = i;
        array2[num2].Timer = array2[num2].Timer + Engine::get_DeltaTime();
        System::ArrayPtr<SummitCheckpoint::ConfettiRenderer::Particle> array3 = this->particles;
        int32_t num3 = i;
        array3[num3].Percent = array3[num3].Percent + Engine::get_DeltaTime() / this->particles[i].Duration;
        this->particles[i].Alpha = Calc::ClampedMap(this->particles[i].Percent, 0.9f, 1.f, 1.f, 0.f);
        if (this->particles[i].Speed.Y > 0.f)
        {
            this->particles[i].Approach = Calc::Approach(this->particles[i].Approach, 5.f, Engine::get_DeltaTime() * 16.f);
        }
    }
}

void SummitCheckpoint::ConfettiRenderer::Render()
{
    for (int32_t i = 0; i < this->particles->get_Length(); i++)
    {
        Microsoft::Xna::Framework::Vector2 vector = this->particles[i].Position;
        float num;
        if (this->particles[i].Speed.Y < 0.f)
        {
            num = Calc::Angle(this->particles[i].Speed);
        }
        else
        {
            num = (float)System::Math::Sin((double)(this->particles[i].Timer * 4.f)) * 1.f;
            vector += Calc::AngleToVector(1.5707964f + num, this->particles[i].Approach);
        }
        GFX::Game->idx_get(u"particles/confetti")->DrawCentered(vector + Microsoft::Xna::Framework::Vector2::get_UnitY(), Microsoft::Xna::Framework::Color::get_Black() * (this->particles[i].Alpha * 0.5f), 1.f, num);
        GFX::Game->idx_get(u"particles/confetti")->DrawCentered(vector, this->particles[i].Color * this->particles[i].Alpha, 1.f, num);
    }
}

SummitCheckpoint::ConfettiRenderer::__StaticConstructor__::__StaticConstructor__()
{
    confettiColors = System::MakeArray<Microsoft::Xna::Framework::Color>({Calc::HexToColor(u"fe2074"), Calc::HexToColor(u"205efe"), Calc::HexToColor(u"cefe20")});
}

SummitCheckpoint::ConfettiRenderer::~ConfettiRenderer()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void SummitCheckpoint::ConfettiRenderer::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::SummitCheckpoint::ConfettiRenderer::particles", this->particles);
}
#endif


RTTI_INFO_IMPL_HASH(1756905054u, ::Celeste::SummitCheckpoint, ThisTypeBaseTypesInfo);

const System::String SummitCheckpoint::Flag = u"summit_checkpoint_";

SummitCheckpoint::SummitCheckpoint(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Entity(data->Position + offset), Activated(false), Number(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Number = data->Int(u"number", 0);
    this->numberString = System::Convert::ToString(this->Number, u"D2");
    this->baseEmpty = GFX::Game->idx_get(u"scenery/summitcheckpoints/base00");
    this->baseToggle = GFX::Game->idx_get(u"scenery/summitcheckpoints/base01");
    this->baseActive = GFX::Game->idx_get(u"scenery/summitcheckpoints/base02");
    this->numbersEmpty = GFX::Game->GetAtlasSubtextures(u"scenery/summitcheckpoints/numberbg");
    this->numbersActive = GFX::Game->GetAtlasSubtextures(u"scenery/summitcheckpoints/number");
    Monocle::Entity::set_Collider(System::MakeObject<Hitbox>(32.f, 32.f, -16.f, -8.f));
    Monocle::Entity::set_Depth(8999);
}

void SummitCheckpoint::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    if ((System::AsCast<Celeste::Level>(scene))->Session->GetFlag(System::String(u"summit_checkpoint_") + this->Number))
    {
        this->Activated = true;
    }
    this->respawn = Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->GetSpawnPoint(this->Position);
}

void SummitCheckpoint::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Awake(scene);
    if (!this->Activated && Monocle::Entity::CollideCheck<System::SharedPtr<Player> >())
    {
        this->Activated = true;
        System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
        level->Session->SetFlag(System::String(u"summit_checkpoint_") + this->Number, true);
        level->Session->RespawnPoint = System::Nullable<Microsoft::Xna::Framework::Vector2>(this->respawn);
    }
}

void SummitCheckpoint::Update()
{
    if (!this->Activated)
    {
        System::SharedPtr<Player> player = Monocle::Entity::CollideFirst<System::SharedPtr<Player> >();
        if (player != nullptr && player->OnGround(1) && player->Speed.Y >= 0.f)
        {
            System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
            this->Activated = true;
            level->Session->SetFlag(System::String(u"summit_checkpoint_") + this->Number, true);
            level->Session->RespawnPoint = System::Nullable<Microsoft::Xna::Framework::Vector2>(this->respawn);
            level->Session->UpdateLevelStartDashes();
            level->Session->HitCheckpoint = true;
            level->Displacement->AddBurst(this->Position, 0.5f, 4.f, 24.f, 0.5f, nullptr, nullptr);
            level->Add(System::MakeObject<SummitCheckpoint::ConfettiRenderer>(this->Position));
            Audio::Play(u"event:/game/07_summit/checkpoint_confetti", this->Position);
        }
    }
}

void SummitCheckpoint::Render()
{
    System::SharedPtr<System::Object> obj = this->Activated ? this->numbersActive : this->numbersEmpty;
    System::SharedPtr<MTexture> mtexture = this->baseActive;
    if (!this->Activated)
    {
        mtexture = (Monocle::Entity::get_Scene()->BetweenInterval(0.25f) ? this->baseEmpty : this->baseToggle);
    }
    mtexture->Draw(this->Position - Microsoft::Xna::Framework::Vector2((float)(mtexture->get_Width() / 2 + 1), (float)(mtexture->get_Height() / 2)));
    System::SharedPtr<System::Object> obj2 = obj;
    obj2->idx_get((int32_t)(this->numberString[0] - u'0'))->DrawJustified(this->Position + Microsoft::Xna::Framework::Vector2(-1.f, 1.f), Microsoft::Xna::Framework::Vector2(1.f, 0.f));
    obj2->idx_get((int32_t)(this->numberString[1] - u'0'))->DrawJustified(this->Position + Microsoft::Xna::Framework::Vector2(0.f, 1.f), Microsoft::Xna::Framework::Vector2(0.f, 0.f));
}

SummitCheckpoint::~SummitCheckpoint()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void SummitCheckpoint::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::SummitCheckpoint::respawn", this->respawn);
    result.Add("Celeste::SummitCheckpoint::baseEmpty", this->baseEmpty);
    result.Add("Celeste::SummitCheckpoint::baseToggle", this->baseToggle);
    result.Add("Celeste::SummitCheckpoint::baseActive", this->baseActive);
    result.Add("Celeste::SummitCheckpoint::numbersEmpty", this->numbersEmpty);
    result.Add("Celeste::SummitCheckpoint::numbersActive", this->numbersActive);
}
#endif

} // namespace Celeste
