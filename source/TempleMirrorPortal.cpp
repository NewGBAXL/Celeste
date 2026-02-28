#include "TempleMirrorPortal.h"

#include <system/scope_guard.h>
#include <system/collections/ienumerator_ng.h>
#include <functional>

#include "TemplePortalTorch.h"
#include "PlayerCollider.h"
#include "Player.h"
#include "Monocle/VirtualRenderTarget.h"
#include "Monocle/VirtualJoystick.h"
#include "Monocle/VirtualContent.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/MTexture.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Collider.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "MirrorSurface.h"
#include "LightingRenderer.h"
#include "Level.h"
#include "Input.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "DisplacementRenderHook.h"
#include "CS04_MirrorPortal.h"
#include "CollisionData.h"
#include "BeforeRenderHook.h"
#include "Audio.h"
#include "AreaMode.h"

namespace Celeste
{
using Collision = System::MulticastDelegate<void(Celeste::CollisionData)>;
} // namespace Celeste


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1115124252u, ::Celeste::TempleMirrorPortal::Debris, ThisTypeBaseTypesInfo);

TempleMirrorPortal::Debris::Debris() : Percent(0), Duration(0), Enabled(false)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void TempleMirrorPortal::Debris::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::TempleMirrorPortal::Debris::Direction", this->Direction);
}
#endif

RTTI_INFO_IMPL_HASH(1879443654u, ::Celeste::TempleMirrorPortal::Bg, ThisTypeBaseTypesInfo);

void TempleMirrorPortal::Bg::_anonymous_method_0(System::SharedPtr<TempleMirrorPortal::Bg> self)
{
    for (int32_t j = 0; j < this->textures->get_Count(); j++)
    {
        this->surface->set_ReflectionOffset(this->offsets[j]);
        this->textures->idx_get(j)->DrawCentered(this->Position, this->surface->get_ReflectionColor());
    }
}

TempleMirrorPortal::Bg::Bg(Microsoft::Xna::Framework::Vector2 position) : Entity(position)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Depth(9500);
    this->textures = GFX::Game->GetAtlasSubtextures(u"objects/temple/portal/reflection");
    Microsoft::Xna::Framework::Vector2 value(10.f, 4.f);
    this->offsets = System::MakeArray<Microsoft::Xna::Framework::Vector2>(this->textures->get_Count());
    for (int32_t i = 0; i < this->offsets->get_Length(); i++)
    {
        this->offsets[i] = value + Microsoft::Xna::Framework::Vector2((float)Calc::Range(Calc::Random, -4, 4), (float)Calc::Range(Calc::Random, -4, 4));
    }
    Monocle::Entity::Add(this->surface = System::MakeObject<MirrorSurface>(static_cast<System::Action<>>(nullptr)));
    this->surface->OnRender = std::bind(&TempleMirrorPortal::Bg::_anonymous_method_0, this, System::MakeSharedPtr(this));
}

void TempleMirrorPortal::Bg::Render()
{
    GFX::Game->idx_get(u"objects/temple/portal/surface")->DrawCentered(this->Position);
}

TempleMirrorPortal::Bg::~Bg()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void TempleMirrorPortal::Bg::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::TempleMirrorPortal::Bg::surface", this->surface);
    result.Add("Celeste::TempleMirrorPortal::Bg::offsets", this->offsets);
    result.Add("Celeste::TempleMirrorPortal::Bg::textures", this->textures);
}
#endif

RTTI_INFO_IMPL_HASH(4059385297u, ::Celeste::TempleMirrorPortal::Curtain, ThisTypeBaseTypesInfo);

TempleMirrorPortal::Curtain::Curtain(Microsoft::Xna::Framework::Vector2 position) : Solid(position, 140.f, 12.f, true)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->Sprite = GFX::SpriteBank->Create(u"temple_portal_curtain"));
    Celeste::Solid::set_Depth(1999);
    Celeste::Solid::get_Collider()->Position.X = -70.f;
    Celeste::Solid::get_Collider()->Position.Y = 33.f;
    this->Collidable = false;
    this->SurfaceSoundIndex = 17;
}

void TempleMirrorPortal::Curtain::Update()
{
    Celeste::Solid::Update();
    if (this->Collidable)
    {
        System::SharedPtr<Player> player;
        if ((player = Monocle::Entity::CollideFirst<System::SharedPtr<Player> >(this->Position + Microsoft::Xna::Framework::Vector2(-1.f, 0.f))) != nullptr && player->OnGround(1) && Input::Aim->get_Value().X > 0.f)
        {
            player->MoveV(Celeste::Solid::get_Top() - player->get_Bottom(), static_cast<Collision>(nullptr), nullptr);
            player->MoveH(1.f, static_cast<Collision>(nullptr), nullptr);
            return;
        }
        if ((player = Monocle::Entity::CollideFirst<System::SharedPtr<Player> >(this->Position + Microsoft::Xna::Framework::Vector2(1.f, 0.f))) != nullptr && player->OnGround(1) && Input::Aim->get_Value().X < 0.f)
        {
            player->MoveV(Celeste::Solid::get_Top() - player->get_Bottom(), static_cast<Collision>(nullptr), nullptr);
            player->MoveH(-1.f, static_cast<Collision>(nullptr), nullptr);
        }
    }
}

void TempleMirrorPortal::Curtain::Drop()
{
    this->Sprite->Play(u"fall", false, false);
    Celeste::Solid::set_Depth(-8999);
    this->Collidable = true;
    bool flag = false;
    System::SharedPtr<Player> player;
    while ((player = Monocle::Entity::CollideFirst<System::SharedPtr<Player> >(this->Position)) != nullptr && !flag)
    {
        this->Collidable = false;
        flag = player->MoveV(-1.f, static_cast<Collision>(nullptr), nullptr);
        this->Collidable = true;
    }
}

TempleMirrorPortal::Curtain::~Curtain()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void TempleMirrorPortal::Curtain::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Solid::GetSharedMembers(result);
    
    result.Add("Celeste::TempleMirrorPortal::Curtain::Sprite", this->Sprite);
}
#endif


RTTI_INFO_IMPL_HASH(3165350561u, ::Celeste::TempleMirrorPortal, ThisTypeBaseTypesInfo);

System::SharedPtr<Monocle::ParticleType> TempleMirrorPortal::P_CurtainDrop;

TempleMirrorPortal::TempleMirrorPortal(Microsoft::Xna::Framework::Vector2 position) : Entity(position)
    , DistortionFade(1.f), canTrigger(false), switchCounter(0), bufferAlpha(0), bufferTimer(0)
    , debrisTexture(GFX::Game->idx_get(u"particles/blob"))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->debris = System::MakeArray<Celeste::TempleMirrorPortal::Debris>(50);
    this->debrisColorFrom = Calc::HexToColor(u"f442d4");
    this->debrisColorTo = Calc::HexToColor(u"000000");
    
    Monocle::Entity::set_Depth(2000);
    Monocle::Entity::set_Collider(System::MakeObject<Hitbox>(120.f, 64.f, -60.f, -32.f));
    Monocle::Entity::Add(System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&TempleMirrorPortal::OnPlayer, this)), nullptr, nullptr));
}

TempleMirrorPortal::TempleMirrorPortal(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : TempleMirrorPortal(data->Position + offset)
{
}

void TempleMirrorPortal::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    scene->Add(this->curtain = System::MakeObject<TempleMirrorPortal::Curtain>(this->Position));
    scene->Add(System::MakeObject<TempleMirrorPortal::Bg>(this->Position));
    scene->Add(this->leftTorch = System::MakeObject<TemplePortalTorch>(this->Position + Microsoft::Xna::Framework::Vector2(-90.f, 0.f)));
    scene->Add(this->rightTorch = System::MakeObject<TemplePortalTorch>(this->Position + Microsoft::Xna::Framework::Vector2(90.f, 0.f)));
}

void TempleMirrorPortal::OnSwitchHit(int32_t side)
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->OnSwitchRoutine(side), true));
}

System::SharedPtr<System::Collections::IEnumerator> TempleMirrorPortal::OnSwitchRoutine(int32_t side)
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.4f;
    
    if (side < 0)
    {
        this->leftTorch->Light(this->switchCounter);
    }
    else
    {
        this->rightTorch->Light(this->switchCounter);
    }
    this->switchCounter++;
    if (static_cast<AreaMode>((System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Session->Area->Mode) == Celeste::AreaMode::Normal)
    {
        System::SharedPtr<LightingRenderer> lighting = (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Lighting;
        float lightTarget = System::Math::Max(0.f, lighting->Alpha - 0.2f);
        while ((lighting->Alpha -= Engine::get_DeltaTime()) > lightTarget)
        {
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
        lighting.reset();
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.15f;
    
    if (this->switchCounter >= 2)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.1f;
        
        Audio::Play(u"event:/game/05_mirror_temple/mainmirror_reveal", this->Position);
        this->curtain->Drop();
        this->canTrigger = true;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.1f;
        
        System::SharedPtr<Level> level = Monocle::Entity::SceneAs<System::SharedPtr<Level> >();
        for (int32_t i = 0; i < 120; i += 12)
        {
            for (int32_t j = 0; j < 60; j += 6)
            {
                level->Particles->Emit(TempleMirrorPortal::P_CurtainDrop, 1, this->curtain->Position + Microsoft::Xna::Framework::Vector2((float)(-57 + i), (float)(-27 + j)), Microsoft::Xna::Framework::Vector2(6.f, 3.f));
            }
        }
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void TempleMirrorPortal::Activate()
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->ActivateRoutine(), true));
}

System::SharedPtr<System::Collections::IEnumerator> TempleMirrorPortal::ActivateRoutine()
{
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
    System::SharedPtr<LightingRenderer> light = level->Lighting;
    float debrisStart = 0.f;
    Monocle::Entity::Add(System::MakeObject<BeforeRenderHook>(static_cast<System::Action<>>(System::Delegate<void()>(&TempleMirrorPortal::BeforeRender, this))));
    Monocle::Entity::Add(System::MakeObject<DisplacementRenderHook>(static_cast<System::Action<>>(System::Delegate<void()>(&TempleMirrorPortal::RenderDisplacement, this))));
    for (; ; )
    {
        this->bufferAlpha = Calc::Approach(this->bufferAlpha, 1.f, Engine::get_DeltaTime());
        this->bufferTimer += 4.f * Engine::get_DeltaTime();
        light->Alpha = Calc::Approach(light->Alpha, 0.2f, Engine::get_DeltaTime() * 0.25f);
        if (debrisStart < (float)this->debris->get_Length())
        {
            int32_t num = (int32_t)debrisStart;
            this->debris[num].Direction = Calc::AngleToVector(Calc::NextFloat(Calc::Random, 6.2831855f), 1.f);
            this->debris[num].Enabled = true;
            this->debris[num].Duration = 0.5f + Calc::NextFloat(Calc::Random, 0.7f);
        }
        debrisStart += Engine::get_DeltaTime() * 10.f;
        for (int32_t i = 0; i < this->debris->get_Length(); i++)
        {
            if (this->debris[i].Enabled)
            {
                System::ArrayPtr<TempleMirrorPortal::Debris> array = this->debris;
                int32_t num2 = i;
                array[num2].Percent = System::Math::Modulus(array[num2].Percent,1.f);
                System::ArrayPtr<TempleMirrorPortal::Debris> array2 = this->debris;
                int32_t num3 = i;
                array2[num3].Percent = array2[num3].Percent + Engine::get_DeltaTime() / this->debris[i].Duration;
            }
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void TempleMirrorPortal::BeforeRender()
{
    if (this->buffer == nullptr)
    {
        this->buffer = VirtualContent::CreateRenderTarget(u"temple-portal", 120, 64, false, true, 0);
    }
    Microsoft::Xna::Framework::Vector2 position = Microsoft::Xna::Framework::Vector2((float)this->buffer->get_Width(), (float)this->buffer->get_Height()) / 2.f;
    System::SharedPtr<MTexture> mtexture = GFX::Game->idx_get(u"objects/temple/portal/portal");
    Engine::get_Graphics()->get_GraphicsDevice()->SetRenderTarget(VirtualRenderTarget::to_RenderTarget2D(this->buffer));
    Engine::get_Graphics()->get_GraphicsDevice()->Clear(Microsoft::Xna::Framework::Color::get_Black());
    Draw::get_SpriteBatch()->Begin();
    int32_t num = 0;
    while ((float)num < 10.f)
    {
        float num2 = System::Math::Modulus(this->bufferTimer,1.f) * 0.1f + (float)num / 10.f;
        Microsoft::Xna::Framework::Color color = Microsoft::Xna::Framework::Color::Lerp(Microsoft::Xna::Framework::Color::get_Black(), Microsoft::Xna::Framework::Color::get_Purple(), num2);
        float scale = num2;
        float rotation = 6.2831855f * num2;
        mtexture->DrawCentered(position, color, scale, rotation);
        num++;
    }
    Draw::get_SpriteBatch()->End();
}

void TempleMirrorPortal::RenderDisplacement()
{
    Draw::Rect(Monocle::Entity::get_X() - 60.f, Monocle::Entity::get_Y() - 32.f, 120.f, 64.f, Microsoft::Xna::Framework::Color(0.5f, 0.5f, 0.25f * this->DistortionFade * this->bufferAlpha, 1.f));
}

void TempleMirrorPortal::Render()
{
    Monocle::Entity::Render();
    if (this->buffer != nullptr)
    {
        Draw::get_SpriteBatch()->Draw(System::ExplicitCast<Microsoft::Xna::Framework::Graphics::Texture2D>(VirtualRenderTarget::to_RenderTarget2D(this->buffer)), this->Position + Microsoft::Xna::Framework::Vector2(-Monocle::Entity::get_Collider()->get_Width() / 2.f, -Monocle::Entity::get_Collider()->get_Height() / 2.f), Microsoft::Xna::Framework::Color::get_White() * this->bufferAlpha);
    }
    GFX::Game->idx_get(u"objects/temple/portal/portalframe")->DrawCentered(this->Position);
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
    for (int32_t i = 0; i < this->debris->get_Length(); i++)
    {
        TempleMirrorPortal::Debris debris = this->debris[i];
        if (debris.Enabled)
        {
            float num = Ease::SineOut(debris.Percent);
            Microsoft::Xna::Framework::Vector2 position = this->Position + debris.Direction * (1.f - num) * (190.f - level->Zoom * 30.f);
            Microsoft::Xna::Framework::Color color = Microsoft::Xna::Framework::Color::Lerp(this->debrisColorFrom, this->debrisColorTo, num);
            float scale = Calc::LerpClamp(1.f, 0.2f, num);
            this->debrisTexture->DrawCentered(position, color, scale, (float)i * 0.05f);
        }
    }
}

void TempleMirrorPortal::OnPlayer(System::SharedPtr<Player> player)
{
    if (this->canTrigger)
    {
        this->canTrigger = false;
        Monocle::Entity::get_Scene()->Add(System::MakeObject<CS04_MirrorPortal>(player, System::MakeSharedPtr(this)));
    }
}

void TempleMirrorPortal::Removed(System::SharedPtr<Monocle::Scene> scene)
{
    this->Dispose();
    Monocle::Entity::Removed(scene);
}

void TempleMirrorPortal::SceneEnd(System::SharedPtr<Monocle::Scene> scene)
{
    this->Dispose();
    Monocle::Entity::SceneEnd(scene);
}

void TempleMirrorPortal::Dispose()
{
    if (this->buffer != nullptr)
    {
        this->buffer->Dispose();
    }
    this->buffer.reset();
}

TempleMirrorPortal::~TempleMirrorPortal()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void TempleMirrorPortal::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::TempleMirrorPortal::buffer", this->buffer);
    result.Add("Celeste::TempleMirrorPortal::debris", this->debris);
    result.Add("Celeste::TempleMirrorPortal::debrisColorFrom", this->debrisColorFrom);
    result.Add("Celeste::TempleMirrorPortal::debrisColorTo", this->debrisColorTo);
    result.Add("Celeste::TempleMirrorPortal::debrisTexture", this->debrisTexture);
    result.Add("Celeste::TempleMirrorPortal::curtain", this->curtain);
    result.Add("Celeste::TempleMirrorPortal::leftTorch", this->leftTorch);
    result.Add("Celeste::TempleMirrorPortal::rightTorch", this->rightTorch);
}
#endif

} // namespace Celeste
