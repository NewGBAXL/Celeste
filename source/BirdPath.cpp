#include "BirdPath.h"

#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/math.h>
#include <system/default.h>
#include <system/collections/ienumerator_ng.h>
#include <system/collections/ienumerator.h>
#include <cstdint>

#include "TrailManager.h"
#include "Tags.h"
#include "SoundSource.h"
#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/SimpleCurve.h"
#include "Monocle/Scene.h"
#include "Monocle/Image.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Component.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Level.h"
#include "GFX.h"
#include "EntityData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(809025127u, ::Celeste::BirdPath, ThisTypeBaseTypesInfo);

BirdPath::BirdPath(EntityID id, System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : BirdPath(id, data->Position + offset, data->NodesOffset(offset), data->Bool(u"only_once", false), data->Bool(u"onlyIfLeft", false), data->Float(u"speedMult", 1.f))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
}

BirdPath::BirdPath(EntityID id, Microsoft::Xna::Framework::Vector2 position, System::ArrayPtr<Microsoft::Xna::Framework::Vector2> nodes, bool onlyOnce, bool onlyIfLeft, float speedMult)
    : maxspeed(0), speedMult(0), onlyOnce(false), onlyIfLeft(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->trailColor = Calc::HexToColor(u"639bff");
    
    Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::TransitionUpdate));
    this->ID = id;
    this->Position = position;
    this->start = position;
    this->nodes = nodes;
    this->onlyOnce = onlyOnce;
    this->onlyIfLeft = onlyIfLeft;
    this->speedMult = speedMult;
    this->maxspeed = 150.f * speedMult;
    Monocle::Entity::Add(this->sprite = GFX::SpriteBank->Create(u"bird"));
    this->sprite->Play(u"flyupRoll", false, false);
    this->sprite->JustifyOrigin(0.5f, 0.75f);
    Monocle::Entity::Add([&]{ auto tmp_0 = System::MakeObject<SoundSource>(u"event:/new_content/game/10_farewell/bird_flyuproll"); tmp_0->RemoveOnOneshotEnd = true; return tmp_0; }());
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Routine(), true));
}

void BirdPath::WaitForTrigger()
{
    this->Visible = (this->Active = false);
}

void BirdPath::Trigger()
{
    this->Visible = (this->Active = true);
}

void BirdPath::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    if (this->onlyOnce)
    {
        (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Session->DoNotLoad->Add(this->ID);
    }
}

void BirdPath::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Awake(scene);
    if (this->onlyIfLeft)
    {
        System::SharedPtr<Player> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        if (entity != nullptr && entity->get_X() > Monocle::Entity::get_X())
        {
            Monocle::Entity::RemoveSelf();
        }
    }
}

System::SharedPtr<System::Collections::IEnumerator> BirdPath::Routine()
{
    Microsoft::Xna::Framework::Vector2 begin = this->start;
    for (int32_t i = 0; i <= this->nodes->get_Length() - 1; i += 2)
    {
        Microsoft::Xna::Framework::Vector2 control = this->nodes[i];
        Microsoft::Xna::Framework::Vector2 next = this->nodes[i + 1];
        SimpleCurve curve(begin, next, control);
        float lengthParametric = curve.GetLengthParametric(32);
        float duration = lengthParametric / this->maxspeed;
        bool playedSfx = false;
        Microsoft::Xna::Framework::Vector2 position = this->Position;
        for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() * this->speedMult / duration)
        {
            this->target = curve.GetPoint(p);
            if (p > 0.9f)
            {
                if (!playedSfx && this->sprite->get_CurrentAnimationID() != u"flyupRoll")
                {
                    Monocle::Entity::Add([&]{ auto tmp_1 = System::MakeObject<SoundSource>(u"event:/new_content/game/10_farewell/bird_flyuproll"); tmp_1->RemoveOnOneshotEnd = true; return tmp_1; }());
                    playedSfx = true;
                }
                this->sprite->Play(u"flyupRoll", false, false);
            }
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
        begin = next;
        next = System::Default<Microsoft::Xna::Framework::Vector2>();
        curve = System::Default<SimpleCurve>();
    }
    Monocle::Entity::RemoveSelf();
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void BirdPath::Update()
{
    if ((System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->get_Transitioning())
    {
        
        {
            auto component_enumerator = (System::MakeSharedPtr(this))->GetEnumerator();
            while (component_enumerator->MoveNext())
            {
                auto&& component = component_enumerator->get_Current();
                
                System::SharedPtr<SoundSource> soundSource = System::AsCast<Celeste::SoundSource>(component);
                if (soundSource != nullptr)
                {
                    soundSource->UpdateSfxPosition();
                }
            }
        }
        return;
    }
    Monocle::Entity::Update();
    int32_t num = System::Math::Sign(Monocle::Entity::get_X() - this->target.X);
    Microsoft::Xna::Framework::Vector2 value = Calc::SafeNormalize((this->target - this->Position));
    float scaleFactor = 800.f;
    this->speed += value * scaleFactor * Engine::get_DeltaTime();
    if (this->speed.Length() > this->maxspeed)
    {
        this->speed = Calc::SafeNormalize(this->speed, this->maxspeed);
    }
    this->Position += this->speed * Engine::get_DeltaTime();
    if (num != System::Math::Sign(Monocle::Entity::get_X() - this->target.X))
    {
        this->speed.X = this->speed.X * 0.75f;
    }
    float startAngle = Calc::Angle(this->speed);
    float endAngle = Calc::Angle(this->Position, this->target);
    float num2 = Calc::AngleLerp(startAngle, endAngle, 0.5f);
    this->sprite->Rotation = 1.5707964f + num2;
    if ((this->lastTrail - this->Position).Length() > 32.f)
    {
        TrailManager::Add(System::MakeSharedPtr(this), this->trailColor, 1.f, false, false);
        this->lastTrail = this->Position;
    }
}

void BirdPath::Render()
{
    Monocle::Entity::Render();
}

void BirdPath::DebugRender(System::SharedPtr<Monocle::Camera> camera)
{
    Microsoft::Xna::Framework::Vector2 begin = this->start;
    for (int32_t i = 0; i < this->nodes->get_Length() - 1; i += 2)
    {
        Microsoft::Xna::Framework::Vector2 vector = this->nodes[i + 1];
        SimpleCurve simpleCurve(begin, vector, this->nodes[i]);
        simpleCurve.Render(Microsoft::Xna::Framework::Color::get_Red() * 0.25f, 32);
        begin = vector;
    }
    Draw::Line(this->Position, this->Position + Calc::SafeNormalize((this->target - this->Position)) * ((this->target - this->Position).Length() - 3.f), Microsoft::Xna::Framework::Color::get_Yellow());
    Draw::Circle(this->target, 3.f, Microsoft::Xna::Framework::Color::get_Yellow(), 16);
}

BirdPath::~BirdPath()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void BirdPath::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::BirdPath::start", this->start);
    result.Add("Celeste::BirdPath::sprite", this->sprite);
    result.Add("Celeste::BirdPath::nodes", this->nodes);
    result.Add("Celeste::BirdPath::trailColor", this->trailColor);
    result.Add("Celeste::BirdPath::target", this->target);
    result.Add("Celeste::BirdPath::speed", this->speed);
    result.Add("Celeste::BirdPath::lastTrail", this->lastTrail);
    result.Add("Celeste::BirdPath::ID", this->ID);
}
#endif

} // namespace Celeste
