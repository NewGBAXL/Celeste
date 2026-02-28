#include "Lightning.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/math.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator_ng.h>
#include <system/collections/ienumerator.h>

#include "SaveData.h"
#include "PlayerDeadBody.h"
#include "PlayerCollider.h"
#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/Hitbox.h"
#include "Monocle/EntityList.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Collider.h"
#include "Monocle/Camera.h"
#include "Monocle/Calc.h"
#include "LightningRenderer.h"
#include "Level.h"
#include "Glitch.h"
#include "FlingBird.h"
#include "EntityData.h"
#include "BloomRenderer.h"
#include "Assists.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3840530945u, ::Celeste::Lightning, ThisTypeBaseTypesInfo);

System::SharedPtr<Monocle::ParticleType> Lightning::P_Shatter;
const System::String Lightning::Flag = u"disable_lightning";

Lightning::Lightning(Microsoft::Xna::Framework::Vector2 position, int32_t width, int32_t height, System::Nullable<Microsoft::Xna::Framework::Vector2> node, float moveTime)
    : Entity(position), Fade(0), VisualWidth(0), VisualHeight(0), disappearing(false), toggleOffset(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->VisualWidth = width;
    this->VisualHeight = height;
    Monocle::Entity::set_Collider(System::MakeObject<Hitbox>((float)(width - 2), (float)(height - 2), 1.f, 1.f));
    Monocle::Entity::Add(System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&Lightning::OnPlayer, this)), nullptr, nullptr));
    if (node != nullptr)
    {
        Monocle::Entity::Add(System::MakeObject<Coroutine>(this->MoveRoutine(position, node.get_Value(), moveTime), true));
    }
    this->toggleOffset = Calc::NextFloat(Calc::Random);
}

Lightning::Lightning(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 levelOffset)
    : Lightning(data->Position + levelOffset, data->Width, data->Height, data->FirstNodeNullable(System::Nullable<Microsoft::Xna::Framework::Vector2>(levelOffset)), data->Float(u"moveTime", 0.f))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
}

void Lightning::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    scene->get_Tracker()->GetEntity<System::SharedPtr<LightningRenderer> >()->Track(System::MakeSharedPtr(this));
}

void Lightning::Removed(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Removed(scene);
    scene->get_Tracker()->GetEntity<System::SharedPtr<LightningRenderer> >()->Untrack(System::MakeSharedPtr(this));
}

void Lightning::Update()
{
    if (this->Collidable && Monocle::Entity::get_Scene()->OnInterval(0.25f, this->toggleOffset))
    {
        this->ToggleCheck();
    }
    if (!this->Collidable && Monocle::Entity::get_Scene()->OnInterval(0.05f, this->toggleOffset))
    {
        this->ToggleCheck();
    }
    Monocle::Entity::Update();
}

void Lightning::ToggleCheck()
{
    this->Collidable = (this->Visible = this->InView());
}

bool Lightning::InView()
{
    System::SharedPtr<Camera> camera = (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Camera;
    return Monocle::Entity::get_X() + Monocle::Entity::get_Width() > camera->get_X() - 16.f && Monocle::Entity::get_Y() + Monocle::Entity::get_Height() > camera->get_Y() - 16.f && Monocle::Entity::get_X() < camera->get_X() + 320.f + 16.f && Monocle::Entity::get_Y() < camera->get_Y() + 180.f + 16.f;
}

void Lightning::OnPlayer(System::SharedPtr<Player> player)
{
    if (!this->disappearing && !SaveData::Instance->Assists.Invincible)
    {
        int32_t num = System::Math::Sign(player->get_X() - Monocle::Entity::get_X());
        if (num == 0)
        {
            num = -1;
        }
        player->Die(Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)num, false, true);
    }
}

System::SharedPtr<System::Collections::IEnumerator> Lightning::MoveRoutine(Microsoft::Xna::Framework::Vector2 start, Microsoft::Xna::Framework::Vector2 end, float moveTime)
{
    for (; ; )
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.Move (start, end, moveTime);
        
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.Move (end, start, moveTime);
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> Lightning::Move(Microsoft::Xna::Framework::Vector2 start, Microsoft::Xna::Framework::Vector2 end, float moveTime)
{
    float at = 0.f;
    for (; ; )
    {
        this->Position = Microsoft::Xna::Framework::Vector2::Lerp(start, end, Ease::SineInOut(at));
        if (at >= 1.f)
        {
            break;
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
        at = Microsoft::Xna::Framework::MathHelper::Clamp(at + Engine::get_DeltaTime() / moveTime, 0.f, 1.f);
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void Lightning::Shatter()
{
    if (Monocle::Entity::get_Scene() != nullptr)
    {
        int32_t num = 4;
        while ((float)num < Monocle::Entity::get_Width())
        {
            int32_t num2 = 4;
            while ((float)num2 < Monocle::Entity::get_Height())
            {
                Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->ParticlesFG->Emit(Lightning::P_Shatter, 1, Monocle::Entity::get_TopLeft() + Microsoft::Xna::Framework::Vector2((float)num, (float)num2), Microsoft::Xna::Framework::Vector2::get_One() * 3.f);
                num2 += 8;
            }
            num += 8;
        }
    }
}

System::SharedPtr<System::Collections::IEnumerator> Lightning::PulseRoutine(System::SharedPtr<Level> level)
{
    for (float t = 0.f; t < 1.f; t += Engine::get_DeltaTime() * 8.f)
    {
        Lightning::SetPulseValue(level, t);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    for (float t = 1.f; t > 0.f; t -= Engine::get_DeltaTime() * 8.f)
    {
        Lightning::SetPulseValue(level, t);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    Lightning::SetPulseValue(level, 0.f);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void Lightning::SetPulseValue(System::SharedPtr<Level> level, float t)
{
    System::SharedPtr<BloomRenderer> bloom = level->Bloom;
    System::SharedPtr<LightningRenderer> entity = level->get_Tracker()->GetEntity<System::SharedPtr<LightningRenderer> >();
    Glitch::Value = Microsoft::Xna::Framework::MathHelper::Lerp(0.f, 0.075f, t);
    bloom->Strength = Microsoft::Xna::Framework::MathHelper::Lerp(1.f, 1.2f, t);
    entity->Fade = t * 0.2f;
}

void Lightning::SetBreakValue(System::SharedPtr<Level> level, float t)
{
    System::SharedPtr<BloomRenderer> bloom = level->Bloom;
    System::SharedPtr<LightningRenderer> entity = level->get_Tracker()->GetEntity<System::SharedPtr<LightningRenderer> >();
    Glitch::Value = Microsoft::Xna::Framework::MathHelper::Lerp(0.f, 0.15f, t);
    bloom->Strength = Microsoft::Xna::Framework::MathHelper::Lerp(1.f, 1.5f, t);
    entity->Fade = t * 0.6f;
}

System::SharedPtr<System::Collections::IEnumerator> Lightning::RemoveRoutine(System::SharedPtr<Level> level, System::Action<> onComplete /* = nullptr*/)
{
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Lightning>>> blocks = level->get_Entities()->FindAll<System::SharedPtr<Lightning> >();
    
    {
        auto lightning_enumerator = (System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Lightning>>>(blocks))->GetEnumerator();
        while (lightning_enumerator->MoveNext())
        {
            auto&& lightning = lightning_enumerator->get_Current();
            
            lightning->disappearing = true;
            if (lightning->get_Right() < level->Camera->Left || lightning->get_Bottom() < level->Camera->Top || lightning->get_Left() > level->Camera->Right || lightning->get_Top() > level->Camera->Bottom)
            {
                blocks->Remove(lightning);
                lightning->RemoveSelf();
            }
        }
    }
    System::SharedPtr<LightningRenderer> entity = level->get_Tracker()->GetEntity<System::SharedPtr<LightningRenderer> >();
    entity->StopAmbience();
    entity->UpdateSeeds = false;
    for (float t = 0.f; t < 1.f; t += Engine::get_DeltaTime() * 4.f)
    {
        Lightning::SetBreakValue(level, t);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    Lightning::SetBreakValue(level, 1.f);
    level->Shake(0.3f);
    for (int32_t i = blocks->get_Count() - 1; i >= 0; i--)
    {
        blocks->idx_get(i)->Shatter();
    }
    for (float t = 0.f; t < 1.f; t += Engine::get_DeltaTime() * 8.f)
    {
        Lightning::SetBreakValue(level, 1.f - t);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    Lightning::SetBreakValue(level, 0.f);
    
    {
        auto lightning2_enumerator = (blocks)->GetEnumerator();
        while (lightning2_enumerator->MoveNext())
        {
            auto&& lightning2 = lightning2_enumerator->get_Current();
            
            lightning2->RemoveSelf();
        }
    }
    System::SharedPtr<FlingBird> flingBird = level->get_Entities()->FindFirst<System::SharedPtr<FlingBird> >();
    if (flingBird != nullptr)
    {
        flingBird->LightningRemoved = true;
    }
    if (onComplete != nullptr)
    {
        onComplete();
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

Lightning::~Lightning()
{
}

} // namespace Celeste
