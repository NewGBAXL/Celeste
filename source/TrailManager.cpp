#include "TrailManager.h"

#include <system/setters_wrap.h>
#include <system/scope_guard.h>

#include "Tags.h"
#include "PlayerSprite.h"
#include "PlayerHair.h"
#include "Monocle/VirtualRenderTarget.h"
#include "Monocle/VirtualContent.h"
#include "Monocle/Tracker.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/Pooler.h"
#include "Monocle/Image.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/BitTag.h"
#include "MirrorReflection.h"
#include "LightingRenderer.h"
#include "BeforeRenderHook.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(313162772u, ::Celeste::TrailManager::Snapshot, ThisTypeBaseTypesInfo);

TrailManager::Snapshot::Snapshot() : Index(0), Percent(0), Duration(0), Drawn(false), UseRawDeltaTime(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(System::MakeObject<MirrorReflection>());
}

void TrailManager::Snapshot::Init(System::SharedPtr<TrailManager> manager, int32_t index, Microsoft::Xna::Framework::Vector2 position, System::SharedPtr<Monocle::Image> sprite, System::SharedPtr<PlayerHair> hair, Microsoft::Xna::Framework::Vector2 scale, Microsoft::Xna::Framework::Color color, float duration, int32_t depth, bool frozenUpdate, bool useRawDeltaTime)
{
    Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::Global));
    if (frozenUpdate)
    {
        System::setter_or_wrap(static_cast<Entity*>(this), &Entity::get_Tag, &Entity::set_Tag, Tags::FrozenUpdate);
    }
    this->Manager = manager;
    this->Index = index;
    this->Position = position;
    this->Sprite = sprite;
    this->SpriteScale = scale;
    this->Hair = hair;
    this->Color = color;
    this->Percent = 0.f;
    this->Duration = duration;
    Monocle::Entity::set_Depth(depth);
    this->Drawn = false;
    this->UseRawDeltaTime = useRawDeltaTime;
}

void TrailManager::Snapshot::Update()
{
    if (this->Duration <= 0.f)
    {
        if (this->Drawn)
        {
            Monocle::Entity::RemoveSelf();
            return;
        }
    }
    else
    {
        if (this->Percent >= 1.f)
        {
            Monocle::Entity::RemoveSelf();
        }
        this->Percent += (this->UseRawDeltaTime ? Engine::get_RawDeltaTime() : Engine::get_DeltaTime()) / this->Duration;
    }
}

void TrailManager::Snapshot::Render()
{
    System::SharedPtr<VirtualRenderTarget> buffer = this->Manager->buffer;
    Microsoft::Xna::Framework::Rectangle value(this->Index % 8 * 64, this->Index / 8 * 64, 64, 64);
    float scale = (this->Duration > 0.f) ? (0.75f * (1.f - Ease::CubeOut(this->Percent))) : 1.f;
    if (buffer != nullptr)
    {
        Draw::get_SpriteBatch()->Draw(System::ExplicitCast<Microsoft::Xna::Framework::Graphics::Texture2D>(VirtualRenderTarget::to_RenderTarget2D(buffer)), this->Position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(value), this->Color * scale, 0.f, Microsoft::Xna::Framework::Vector2(64.f, 64.f) * 0.5f, Microsoft::Xna::Framework::Vector2::get_One(), Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
    }
}

void TrailManager::Snapshot::Removed(System::SharedPtr<Monocle::Scene> scene)
{
    if (this->Manager != nullptr)
    {
        this->Manager->snapshots[this->Index] = nullptr;
    }
    Monocle::Entity::Removed(scene);
}

TrailManager::Snapshot::~Snapshot()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void TrailManager::Snapshot::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::TrailManager::Snapshot::Manager", this->Manager);
    result.Add("Celeste::TrailManager::Snapshot::Sprite", this->Sprite);
    result.Add("Celeste::TrailManager::Snapshot::SpriteScale", this->SpriteScale);
    result.Add("Celeste::TrailManager::Snapshot::Hair", this->Hair);
    result.Add("Celeste::TrailManager::Snapshot::Color", this->Color);
}
#endif


RTTI_INFO_IMPL_HASH(2078839280u, ::Celeste::TrailManager, ThisTypeBaseTypesInfo);

System::SharedPtr<Microsoft::Xna::Framework::Graphics::BlendState> TrailManager::MaxBlendState;
const int32_t TrailManager::size = 64;
const int32_t TrailManager::columns = 8;
const int32_t TrailManager::rows = 8;

TrailManager::__StaticConstructor__ TrailManager::s_constructor__;

TrailManager::TrailManager() : dirty(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->snapshots = System::MakeArray<System::SharedPtr<Celeste::TrailManager::Snapshot>>(64);
    
    Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::Global));
    Monocle::Entity::set_Depth(10);
    Monocle::Entity::Add(System::MakeObject<BeforeRenderHook>(static_cast<System::Action<>>(System::Delegate<void()>(&TrailManager::BeforeRender, this))));
    Monocle::Entity::Add(System::MakeObject<MirrorReflection>());
}

void TrailManager::Removed(System::SharedPtr<Monocle::Scene> scene)
{
    this->Dispose();
    Monocle::Entity::Removed(scene);
}

void TrailManager::SceneEnd(System::SharedPtr<Monocle::Scene> scene)
{
    this->Dispose();
    Monocle::Entity::SceneEnd(scene);
}

void TrailManager::Dispose()
{
    if (this->buffer != nullptr)
    {
        this->buffer->Dispose();
    }
    this->buffer.reset();
}

void TrailManager::BeforeRender()
{
    if (!this->dirty)
    {
        return;
    }
    if (this->buffer == nullptr)
    {
        this->buffer = VirtualContent::CreateRenderTarget(u"trail-manager", 512, 512, false, true, 0);
    }
    Engine::get_Graphics()->get_GraphicsDevice()->SetRenderTarget(VirtualRenderTarget::to_RenderTarget2D(this->buffer));
    Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, LightingRenderer::OccludeBlendState);
    for (int32_t i = 0; i < this->snapshots->get_Length(); i++)
    {
        if (this->snapshots[i] != nullptr && !this->snapshots[i]->Drawn)
        {
            Draw::Rect((float)(i % 8 * 64), (float)(i / 8 * 64), 64.f, 64.f, Microsoft::Xna::Framework::Color::get_Transparent());
        }
    }
    Draw::get_SpriteBatch()->End();
    Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend, Microsoft::Xna::Framework::Graphics::SamplerState::PointClamp, nullptr, Microsoft::Xna::Framework::Graphics::RasterizerState::CullNone);
    for (int32_t j = 0; j < this->snapshots->get_Length(); j++)
    {
        if (this->snapshots[j] != nullptr && !this->snapshots[j]->Drawn)
        {
            System::SharedPtr<TrailManager::Snapshot> snapshot = this->snapshots[j];
            Microsoft::Xna::Framework::Vector2 value = Microsoft::Xna::Framework::Vector2(((float)(j % 8) + 0.5f) * 64.f, ((float)(j / 8) + 0.5f) * 64.f) - snapshot->Position;
            if (snapshot->Hair != nullptr)
            {
                for (int32_t k = 0; k < snapshot->Hair->Nodes->get_Count(); k++)
                {
                    System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>> nodes = snapshot->Hair->Nodes;
                    int32_t index = k;
                    nodes->idx_set(index, nodes->idx_get(index) + value);
                }
                snapshot->Hair->Render();
                for (int32_t l = 0; l < snapshot->Hair->Nodes->get_Count(); l++)
                {
                    System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>> nodes = snapshot->Hair->Nodes;
                    int32_t index = l;
                    nodes->idx_set(index, nodes->idx_get(index) - value);
                }
            }
            Microsoft::Xna::Framework::Vector2 scale = snapshot->Sprite->Scale;
            snapshot->Sprite->Scale = snapshot->SpriteScale;
            snapshot->Sprite->Position += value;
            snapshot->Sprite->Render();
            snapshot->Sprite->Scale = scale;
            snapshot->Sprite->Position -= value;
            snapshot->Drawn = true;
        }
    }
    Draw::get_SpriteBatch()->End();
    Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, TrailManager::MaxBlendState);
    Draw::Rect(0.f, 0.f, (float)this->buffer->get_Width(), (float)this->buffer->get_Height(), Microsoft::Xna::Framework::Color(1.f, 1.f, 1.f, 1.f));
    Draw::get_SpriteBatch()->End();
    this->dirty = false;
}

void TrailManager::Add(System::SharedPtr<Monocle::Entity> entity, Microsoft::Xna::Framework::Color color, float duration /* = 1.f*/, bool frozenUpdate /* = false*/, bool useRawDeltaTime /* = false*/)
{
    System::SharedPtr<Image> image = entity->Get<System::SharedPtr<PlayerSprite> >();
    if (image == nullptr)
    {
        image = entity->Get<System::SharedPtr<Sprite> >();
    }
    System::SharedPtr<PlayerHair> hair = entity->Get<System::SharedPtr<PlayerHair> >();
    TrailManager::Add(entity->Position, image, hair, image->Scale, color, entity->get_Depth() + 1, duration, frozenUpdate, useRawDeltaTime);
}

void TrailManager::Add(System::SharedPtr<Monocle::Entity> entity, Microsoft::Xna::Framework::Vector2 scale, Microsoft::Xna::Framework::Color color, float duration /* = 1.f*/)
{
    System::SharedPtr<Image> image = entity->Get<System::SharedPtr<PlayerSprite> >();
    if (image == nullptr)
    {
        image = entity->Get<System::SharedPtr<Sprite> >();
    }
    System::SharedPtr<PlayerHair> hair = entity->Get<System::SharedPtr<PlayerHair> >();
    TrailManager::Add(entity->Position, image, hair, scale, color, entity->get_Depth() + 1, duration, false, false);
}

void TrailManager::Add(Microsoft::Xna::Framework::Vector2 position, System::SharedPtr<Monocle::Image> image, Microsoft::Xna::Framework::Color color, int32_t depth, float duration /* = 1.f*/)
{
    TrailManager::Add(position, image, nullptr, image->Scale, color, depth, duration, false, false);
}

System::SharedPtr<TrailManager::Snapshot> TrailManager::Add(Microsoft::Xna::Framework::Vector2 position, System::SharedPtr<Monocle::Image> sprite, System::SharedPtr<PlayerHair> hair, Microsoft::Xna::Framework::Vector2 scale, Microsoft::Xna::Framework::Color color, int32_t depth, float duration /* = 1.f*/, bool frozenUpdate /* = false*/, bool useRawDeltaTime /* = false*/)
{
    System::SharedPtr<TrailManager> trailManager = Engine::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<TrailManager> >();
    if (trailManager == nullptr)
    {
        trailManager = System::MakeObject<TrailManager>();
        Engine::get_Scene()->Add(trailManager);
    }
    for (int32_t i = 0; i < trailManager->snapshots->get_Length(); i++)
    {
        if (trailManager->snapshots[i] == nullptr)
        {
            System::SharedPtr<TrailManager::Snapshot> snapshot = Engine::get_Pooler()->Create<System::SharedPtr<TrailManager::Snapshot> >();
            snapshot->Init(trailManager, i, position, sprite, hair, scale, color, duration, depth, frozenUpdate, useRawDeltaTime);
            trailManager->snapshots[i] = snapshot;
            trailManager->dirty = true;
            Engine::get_Scene()->Add(snapshot);
            return snapshot;
        }
    }
    return nullptr;
}

void TrailManager::Clear()
{
    System::SharedPtr<TrailManager> entity = Engine::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<TrailManager> >();
    if (entity != nullptr)
    {
        for (int32_t i = 0; i < entity->snapshots->get_Length(); i++)
        {
            if (entity->snapshots[i] != nullptr)
            {
                entity->snapshots[i]->RemoveSelf();
            }
        }
    }
}

TrailManager::__StaticConstructor__::__StaticConstructor__()
{
    MaxBlendState = [&]{ auto tmp_0 = System::MakeObject<Microsoft::Xna::Framework::Graphics::BlendState>(); tmp_0->set_ColorSourceBlend(Microsoft::Xna::Framework::Graphics::Blend::DestinationAlpha); tmp_0->set_AlphaSourceBlend(Microsoft::Xna::Framework::Graphics::Blend::DestinationAlpha); return tmp_0; }();
}

TrailManager::~TrailManager()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void TrailManager::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::TrailManager::snapshots", this->snapshots);
    result.Add("Celeste::TrailManager::buffer", this->buffer);
}
#endif

} // namespace Celeste
