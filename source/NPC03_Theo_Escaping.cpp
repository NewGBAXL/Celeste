#include "NPC03_Theo_Escaping.h"

#include <system/scope_guard.h>
#include <system/collections/ienumerator_ng.h>

#include "VertexLight.h"
#include "Tags.h"
#include "Solid.h"
#include "Player.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Hitbox.h"
#include "Monocle/EntityList.h"
#include "Monocle/Engine.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Collider.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "CS03_TheoEscape.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2712264108u, ::Celeste::NPC03_Theo_Escaping::Grate, ThisTypeBaseTypesInfo);

NPC03_Theo_Escaping::Grate::Grate(Microsoft::Xna::Framework::Vector2 position) : Entity(position), falling(false)
    , alpha(1.f)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->Sprite = System::MakeObject<Image>(GFX::Game->idx_get(u"scenery/grate")));
    this->Sprite->JustifyOrigin(0.5f, 0.f);
    this->Sprite->Rotation = 1.5707964f;
}

void NPC03_Theo_Escaping::Grate::Fall()
{
    Audio::Play(u"event:/char/theo/resort_vent_tumble", this->Position);
    this->falling = true;
    this->speed = Microsoft::Xna::Framework::Vector2(-120.f, -120.f);
    Monocle::Entity::set_Collider(System::MakeObject<Hitbox>(2.f, 2.f, -2.f, -1.f));
}

void NPC03_Theo_Escaping::Grate::Update()
{
    if (this->falling)
    {
        this->speed.X = Calc::Approach(this->speed.X, 0.f, Engine::get_DeltaTime() * 120.f);
        this->speed.Y = this->speed.Y + 400.f * Engine::get_DeltaTime();
        this->Position += this->speed * Engine::get_DeltaTime();
        if (Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >(this->Position + Microsoft::Xna::Framework::Vector2(0.f, 2.f)) && this->speed.Y > 0.f)
        {
            this->speed.Y = -this->speed.Y * 0.25f;
        }
        this->alpha -= Engine::get_DeltaTime();
        this->Sprite->Rotation += Engine::get_DeltaTime() * this->speed.Length() * 0.05f;
        this->Sprite->Color = Microsoft::Xna::Framework::Color::get_White() * this->alpha;
        if (this->alpha <= 0.f)
        {
            Monocle::Entity::RemoveSelf();
        }
    }
    Monocle::Entity::Update();
}

NPC03_Theo_Escaping::Grate::~Grate()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void NPC03_Theo_Escaping::Grate::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::NPC03_Theo_Escaping::Grate::Sprite", this->Sprite);
    result.Add("Celeste::NPC03_Theo_Escaping::Grate::speed", this->speed);
}
#endif


RTTI_INFO_IMPL_HASH(1762653755u, ::Celeste::NPC03_Theo_Escaping, ThisTypeBaseTypesInfo);

NPC03_Theo_Escaping::NPC03_Theo_Escaping(Microsoft::Xna::Framework::Vector2 position) : NPC(position), talked(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->Sprite = GFX::SpriteBank->Create(u"theo"));
    this->Sprite->Play(u"idle", false, false);
    this->Sprite->set_X(-4.f);
    Celeste::NPC::SetupTheoSpriteSounds();
}

void NPC03_Theo_Escaping::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::NPC::Added(scene);
    Monocle::Entity::Add(this->light = System::MakeObject<VertexLight>(Celeste::NPC::get_Center() - this->Position, Microsoft::Xna::Framework::Color::get_White(), 1.f, 32, 64));
    while (!Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >(this->Position + Microsoft::Xna::Framework::Vector2(1.f, 0.f)))
    {
        float x = Celeste::NPC::get_X();
        Celeste::NPC::set_X(x + 1.f);
    }
    this->grate = System::MakeObject<NPC03_Theo_Escaping::Grate>(this->Position + Microsoft::Xna::Framework::Vector2(Celeste::NPC::get_Width() / 2.f, -8.f));
    Celeste::NPC::get_Scene()->Add(this->grate);
    this->Sprite->Play(u"goToVent", false, false);
}

void NPC03_Theo_Escaping::Update()
{
    Celeste::NPC::Update();
    System::SharedPtr<Player> player = Celeste::NPC::get_Scene()->get_Entities()->FindFirst<System::SharedPtr<Player> >();
    if (player != nullptr && !this->talked && player->get_X() > Celeste::NPC::get_X() - 100.f)
    {
        this->Talk(player);
    }
    if (this->Sprite->get_CurrentAnimationID() == u"pullVent" && this->Sprite->get_CurrentAnimationFrame() > 0)
    {
        this->grate->Sprite->set_X(0.f);
        return;
    }
    this->grate->Sprite->set_X(1.f);
}

void NPC03_Theo_Escaping::Talk(System::SharedPtr<Player> player)
{
    this->talked = true;
    Celeste::NPC::get_Scene()->Add(System::MakeObject<CS03_TheoEscape>(System::MakeSharedPtr(this), player));
}

void NPC03_Theo_Escaping::CrawlUntilOut()
{
    this->Sprite->Scale.X = 1.f;
    this->Sprite->Play(u"crawl", false, false);
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->CrawlUntilOutRoutine(), true));
}

System::SharedPtr<System::Collections::IEnumerator> NPC03_Theo_Escaping::CrawlUntilOutRoutine()
{
    Monocle::Entity::AddTag(BitTag::to_Int32(Tags::Global));
    int32_t target = (System::AsCast<Celeste::Level>(Celeste::NPC::get_Scene()))->get_Bounds().get_Right() + 280;
    while (Celeste::NPC::get_X() != (float)target)
    {
        Celeste::NPC::set_X(Calc::Approach(Celeste::NPC::get_X(), (float)target, 20.f * Engine::get_DeltaTime()));
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    Celeste::NPC::get_Scene()->Remove(System::MakeSharedPtr(this));
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

NPC03_Theo_Escaping::~NPC03_Theo_Escaping()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void NPC03_Theo_Escaping::GetSharedMembers(System::Object::shared_members_type& result) const
{
    NPC::GetSharedMembers(result);
    
    result.Add("Celeste::NPC03_Theo_Escaping::grate", this->grate);
    result.Add("Celeste::NPC03_Theo_Escaping::light", this->light);
}
#endif

} // namespace Celeste
