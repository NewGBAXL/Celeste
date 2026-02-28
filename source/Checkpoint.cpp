#include "Checkpoint.h"

#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/math.h>
#include <system/collections/ienumerator_ng.h>
#include <cstdint>

#include "VertexLight.h"
#include "SaveData.h"
#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "GFX.h"
#include "EntityData.h"
#include "CheckpointBlockerTrigger.h"
#include "BloomPoint.h"
#include "AreaKey.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2154820593u, ::Celeste::Checkpoint, ThisTypeBaseTypesInfo);

const float Checkpoint::LightAlpha = 0.8f;
const float Checkpoint::BloomAlpha = 0.5f;
const float Checkpoint::TargetFade = 0.5f;

Checkpoint::Checkpoint(Microsoft::Xna::Framework::Vector2 position, System::String bg /* = u""*/, System::Nullable<Microsoft::Xna::Framework::Vector2> spawnTarget /* = nullptr*/)
    : Entity(position), triggered(false), sine(1.5707964f), fade(1.f)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Depth(9990);
    this->SpawnOffset = ((spawnTarget != nullptr) ? (spawnTarget.get_Value() - this->Position) : Microsoft::Xna::Framework::Vector2::get_Zero());
    this->bg = bg;
}

Checkpoint::Checkpoint(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Checkpoint(data->Position + offset, data->Attr(u"bg", u""), data->FirstNodeNullable(System::Nullable<Microsoft::Xna::Framework::Vector2>(offset)))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
}

void Checkpoint::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
    int32_t id = level->Session->Area->ID;
    System::String id2;
    if (System::String::IsNullOrWhiteSpace(this->bg))
    {
        id2 = System::String(u"objects/checkpoint/bg/") + id;
    }
    else
    {
        id2 = System::String(u"objects/checkpoint/bg/") + this->bg;
    }
    if (GFX::Game->Has(id2))
    {
        Monocle::Entity::Add(this->image = System::MakeObject<Image>(GFX::Game->idx_get(id2)));
        this->image->JustifyOrigin(0.5f, 1.f);
    }
    Monocle::Entity::Add(this->sprite = GFX::SpriteBank->Create(u"checkpoint_highlight"));
    this->sprite->Play(u"off", false, false);
    Monocle::Entity::Add(this->flash = GFX::SpriteBank->Create(u"checkpoint_flash"));
    this->flash->Visible = false;
    this->flash->Color = Microsoft::Xna::Framework::Color::get_White() * 0.6f;
    if (SaveData::Instance->HasCheckpoint(level->Session->Area, level->Session->Level))
    {
        this->TurnOn(false);
    }
}

void Checkpoint::Update()
{
    if (!this->triggered)
    {
        System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
        System::SharedPtr<Player> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        if (entity != nullptr && !level->get_Transitioning())
        {
            if (!entity->CollideCheck<System::SharedPtr<CheckpointBlockerTrigger> >() && SaveData::Instance->SetCheckpoint(level->Session->Area, level->Session->Level))
            {
                level->AutoSave();
                this->TurnOn(true);
            }
            this->triggered = true;
        }
    }
    if (this->triggered && this->sprite->get_CurrentAnimationID() == u"on")
    {
        this->sine += Engine::get_DeltaTime() * 2.f;
        this->fade = Calc::Approach(this->fade, 0.5f, Engine::get_DeltaTime());
        float num = (float)(1.0 + System::Math::Sin((double)this->sine)) / 2.f;
        this->sprite->Color = Microsoft::Xna::Framework::Color::get_White() * (0.5f + num * 0.5f) * this->fade;
    }
    Monocle::Entity::Update();
}

void Checkpoint::TurnOn(bool animate)
{
    this->triggered = true;
    Monocle::Entity::Add(this->light = System::MakeObject<VertexLight>(Microsoft::Xna::Framework::Color::get_White(), 0.f, 16, 32));
    Monocle::Entity::Add(this->bloom = System::MakeObject<BloomPoint>(0.f, 16.f));
    this->light->set_Position(Microsoft::Xna::Framework::Vector2(0.f, -8.f));
    this->bloom->Position = Microsoft::Xna::Framework::Vector2(0.f, -8.f);
    this->flash->Visible = true;
    this->flash->Play(u"flash", true, false);
    if (animate)
    {
        this->sprite->Play(u"turnOn", false, false);
        Monocle::Entity::Add(System::MakeObject<Coroutine>(this->EaseLightsOn(), true));
        this->fade = 1.f;
        return;
    }
    this->fade = 0.5f;
    this->sprite->Play(u"on", false, false);
    this->sprite->Color = Microsoft::Xna::Framework::Color::get_White() * 0.5f;
    this->light->Alpha = 0.8f;
    this->bloom->Alpha = 0.5f;
}

System::SharedPtr<System::Collections::IEnumerator> Checkpoint::EaseLightsOn()
{
    float lightStartRadius = this->light->get_StartRadius();
    float lightEndRadius = this->light->get_EndRadius();
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() * 0.5f)
    {
        float num = Ease::BigBackOut(p);
        this->light->Alpha = 0.8f * num;
        this->light->set_StartRadius((float)((int32_t)(lightStartRadius + Calc::YoYo(p) * 8.f)));
        this->light->set_EndRadius((float)((int32_t)(lightEndRadius + Calc::YoYo(p) * 16.f)));
        this->bloom->Alpha = 0.5f * num;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

Checkpoint::~Checkpoint()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Checkpoint::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::Checkpoint::SpawnOffset", this->SpawnOffset);
    result.Add("Celeste::Checkpoint::image", this->image);
    result.Add("Celeste::Checkpoint::sprite", this->sprite);
    result.Add("Celeste::Checkpoint::flash", this->flash);
    result.Add("Celeste::Checkpoint::light", this->light);
    result.Add("Celeste::Checkpoint::bloom", this->bloom);
}
#endif

} // namespace Celeste
