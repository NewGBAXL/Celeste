#include "Debris.h"

#include <system/string.h>
#include <system/scope_guard.h>
#include <system/random.h>
#include <system/math.h>
#include <system/convert.h>

#include "Tags.h"
#include "Solid.h"
#include "Monocle/SineWave.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Collider.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2972255428u, ::Celeste::Debris, ThisTypeBaseTypesInfo);

Debris::Debris() : Actor(Microsoft::Xna::Framework::Vector2::get_Zero()), lifeTimer(0), alpha(0), rotateSign(0)
    , fadeLerp(0), playSound(true), dreaming(false), hasHitGround(false), tileset(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Celeste::Actor::set_Collider(System::MakeObject<Hitbox>(4.f, 4.f, -2.f, -2.f));
    Celeste::Actor::set_Tag(BitTag::to_Int32(Tags::Persistent));
    Celeste::Actor::set_Depth(2000);
    Monocle::Entity::Add(this->image = System::MakeObject<Image>(nullptr));
    this->collideH = System::Delegate<void(CollisionData)>(&Debris::OnCollideH, this);
    this->collideV = System::Delegate<void(CollisionData)>(&Debris::OnCollideV, this);
    Monocle::Entity::Add(this->dreamSine = System::MakeObject<SineWave>(0.6f, 0.f));
    this->dreamSine->Randomize();
}

void Debris::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    this->dreaming = Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Session->Dreaming;
}

System::SharedPtr<Debris> Debris::Init(Microsoft::Xna::Framework::Vector2 pos, char16_t tileset, bool playSound /* = true*/)
{
    this->Position = pos;
    this->tileset = tileset;
    this->playSound = playSound;
    this->lifeTimer = Calc::Range(Calc::Random, 0.6f, 2.6f);
    this->alpha = 1.f;
    this->hasHitGround = false;
    this->speed = Microsoft::Xna::Framework::Vector2::get_Zero();
    this->fadeLerp = 0.f;
    this->rotateSign = Calc::Choose(Calc::Random, 1, -1);
    if (GFX::Game->Has(System::String(u"debris/") + System::Convert::ToString(tileset)))
    {
        this->image->Texture = GFX::Game->idx_get(System::String(u"debris/") + System::Convert::ToString(tileset));
    }
    else
    {
        this->image->Texture = GFX::Game->idx_get(u"debris/1");
    }
    this->image->CenterOrigin();
    this->image->Color = Microsoft::Xna::Framework::Color::get_White() * this->alpha;
    this->image->Rotation = Calc::NextAngle(Calc::Random);
    this->image->Scale.X = Calc::Range(Calc::Random, 0.5f, 1.f);
    this->image->Scale.Y = Calc::Range(Calc::Random, 0.5f, 1.f);
    this->image->set_FlipX(Calc::Chance(Calc::Random, 0.5f));
    this->image->set_FlipY(Calc::Chance(Calc::Random, 0.5f));
    return System::MakeSharedPtr(this);
}

System::SharedPtr<Debris> Debris::BlastFrom(Microsoft::Xna::Framework::Vector2 from)
{
    float length = (float)Calc::Range(Calc::Random, 30, 40);
    this->speed = Calc::SafeNormalize((this->Position - from), length);
    this->speed = Calc::Rotate(this->speed, Calc::Range(Calc::Random, -0.2617994f, 0.2617994f));
    return System::MakeSharedPtr(this);
}

void Debris::OnCollideH(CollisionData data)
{
    this->speed.X = this->speed.X * -0.8f;
}

void Debris::OnCollideV(CollisionData data)
{
    if (this->speed.Y > 0.f)
    {
        this->hasHitGround = true;
    }
    this->speed.Y = this->speed.Y * -0.6f;
    if (this->speed.Y < 0.f && this->speed.Y > -50.f)
    {
        this->speed.Y = 0.f;
    }
    if (this->speed.Y != 0.f || !this->hasHitGround)
    {
        this->ImpactSfx(System::Math::Abs(this->speed.Y));
    }
}

void Debris::ImpactSfx(float spd)
{
    if (this->playSound)
    {
        System::String path = u"event:/game/general/debris_dirt";
        if (this->tileset == u'4' || this->tileset == u'5' || this->tileset == u'6' || this->tileset == u'7' || this->tileset == u'a' || this->tileset == u'c' || this->tileset == u'd' || this->tileset == u'e' || this->tileset == u'f' || this->tileset == u'd' || this->tileset == u'g')
        {
            path = u"event:/game/general/debris_stone";
        }
        else if (this->tileset == u'9')
        {
            path = u"event:/game/general/debris_wood";
        }
        Audio::Play(path, this->Position, u"debris_velocity", Calc::ClampedMap(spd, 0.f, 150.f, 0.f, 1.f));
    }
}

void Debris::Update()
{
    Celeste::Actor::Update();
    this->image->Rotation += System::Math::Abs(this->speed.X) * (float)this->rotateSign * Engine::get_DeltaTime();
    if (this->fadeLerp < 1.f)
    {
        this->fadeLerp = Calc::Approach(this->fadeLerp, 1.f, 2.f * Engine::get_DeltaTime());
    }
    Celeste::Actor::MoveH(this->speed.X * Engine::get_DeltaTime(), this->collideH, nullptr);
    Celeste::Actor::MoveV(this->speed.Y * Engine::get_DeltaTime(), this->collideV, nullptr);
    if (this->dreaming)
    {
        this->speed.X = Calc::Approach(this->speed.X, 0.f, 50.f * Engine::get_DeltaTime());
        this->speed.Y = Calc::Approach(this->speed.Y, 6.f * this->dreamSine->get_Value(), 100.f * Engine::get_DeltaTime());
    }
    else
    {
        bool flag = Celeste::Actor::OnGround(1);
        this->speed.X = Calc::Approach(this->speed.X, 0.f, (flag ? 50.f : 20.f) * Engine::get_DeltaTime());
        if (!flag)
        {
            this->speed.Y = Calc::Approach(this->speed.Y, 100.f, 400.f * Engine::get_DeltaTime());
        }
    }
    if (this->lifeTimer > 0.f)
    {
        this->lifeTimer -= Engine::get_DeltaTime();
    }
    else if (this->alpha > 0.f)
    {
        this->alpha -= 4.f * Engine::get_DeltaTime();
        if (this->alpha <= 0.f)
        {
            Monocle::Entity::RemoveSelf();
        }
    }
    this->image->Color = Microsoft::Xna::Framework::Color::Lerp(Microsoft::Xna::Framework::Color::get_White(), Microsoft::Xna::Framework::Color::get_Gray(), this->fadeLerp) * this->alpha;
}

Debris::~Debris()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Debris::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Actor::GetSharedMembers(result);
    
    result.Add("Celeste::Debris::image", this->image);
    result.Add("Celeste::Debris::speed", this->speed);
    result.Add("Celeste::Debris::collideH", this->collideH);
    result.Add("Celeste::Debris::collideV", this->collideV);
    result.Add("Celeste::Debris::dreamSine", this->dreamSine);
}
#endif

} // namespace Celeste
