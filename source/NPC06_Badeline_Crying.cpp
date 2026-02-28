#include "NPC06_Badeline_Crying.h"

#include <system/scope_guard.h>
#include <system/collections/ienumerator_ng.h>

#include "VertexLight.h"
#include "SoundSource.h"
#include "Session.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "ReflectionTentacles.h"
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
#include "Input.h"
#include "GFX.h"
#include "FinalBossStarfield.h"
#include "EntityData.h"
#include "CS06_BossEnd.h"
#include "BloomPoint.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(394340925u, ::Celeste::NPC06_Badeline_Crying::Orb, ThisTypeBaseTypesInfo);

float NPC06_Badeline_Crying::Orb::get_Ease()
{
    return this->ease;
}

void NPC06_Badeline_Crying::Orb::set_Ease(float value)
{
    this->ease = value;
    this->Sprite->Scale = Microsoft::Xna::Framework::Vector2::get_One() * this->ease;
    this->Bloom->Alpha = this->ease;
}

NPC06_Badeline_Crying::Orb::Orb(Microsoft::Xna::Framework::Vector2 position) : Entity(position), ease(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->Sprite = System::MakeObject<Image>(GFX::Game->idx_get(u"characters/badeline/orb")));
    Monocle::Entity::Add(this->Bloom = System::MakeObject<BloomPoint>(0.f, 32.f));
    Monocle::Entity::Add(this->Routine = System::MakeObject<Coroutine>(this->FloatRoutine(), true));
    this->Sprite->CenterOrigin();
    Monocle::Entity::set_Depth(-10001);
}

System::SharedPtr<System::Collections::IEnumerator> NPC06_Badeline_Crying::Orb::FloatRoutine()
{
    Microsoft::Xna::Framework::Vector2 speed = Microsoft::Xna::Framework::Vector2::get_Zero();
    this->set_Ease(0.2f);
    for (; ; )
    {
        Microsoft::Xna::Framework::Vector2 target = this->Target + Calc::AngleToVector(Calc::NextFloat(Calc::Random, 6.2831855f), 16.f + Calc::NextFloat(Calc::Random, 40.f));
        float reset = 0.f;
        while (reset < 1.f && (target - this->Position).Length() > 8.f)
        {
            Microsoft::Xna::Framework::Vector2 value = Calc::SafeNormalize((target - this->Position));
            speed += value * 420.f * Engine::get_DeltaTime();
            if (speed.Length() > 90.f)
            {
                speed = Calc::SafeNormalize(speed, 90.f);
            }
            this->Position += speed * Engine::get_DeltaTime();
            reset += Engine::get_DeltaTime();
            this->set_Ease(Calc::Approach(this->get_Ease(), 1.f, Engine::get_DeltaTime() * 4.f));
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
        target = System::Default<Microsoft::Xna::Framework::Vector2>();
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> NPC06_Badeline_Crying::Orb::CircleRoutine(float offset)
{
    Microsoft::Xna::Framework::Vector2 from = this->Position;
    float ease = 0.f;
    System::SharedPtr<Player> player = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    while (player != nullptr)
    {
        float angleRadians = Monocle::Entity::get_Scene()->TimeActive * 2.f + offset;
        Microsoft::Xna::Framework::Vector2 value = player->get_Center() + Calc::AngleToVector(angleRadians, 24.f);
        ease = Calc::Approach(ease, 1.f, Engine::get_DeltaTime() * 2.f);
        this->Position = from + (value - from) * Monocle::Ease::CubeInOut(ease);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> NPC06_Badeline_Crying::Orb::AbsorbRoutine()
{
    System::SharedPtr<Player> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (entity == nullptr)
    {
        // CSPORTCPP: Unsupported statement type YieldBreakStatement
        //yield break;
        
    }
    Microsoft::Xna::Framework::Vector2 from = this->Position;
    Microsoft::Xna::Framework::Vector2 to = entity->get_Center();
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime())
    {
        float num = Monocle::Ease::BigBackIn(p);
        this->Position = from + (to - from) * num;
        this->set_Ease(0.2f + (1.f - num) * 0.8f);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

NPC06_Badeline_Crying::Orb::~Orb()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void NPC06_Badeline_Crying::Orb::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::NPC06_Badeline_Crying::Orb::Sprite", this->Sprite);
    result.Add("Celeste::NPC06_Badeline_Crying::Orb::Bloom", this->Bloom);
    result.Add("Celeste::NPC06_Badeline_Crying::Orb::Target", this->Target);
    result.Add("Celeste::NPC06_Badeline_Crying::Orb::Routine", this->Routine);
}
#endif


RTTI_INFO_IMPL_HASH(4277931778u, ::Celeste::NPC06_Badeline_Crying, ThisTypeBaseTypesInfo);

NPC06_Badeline_Crying::NPC06_Badeline_Crying(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : NPC(data->Position + offset), started(false)
    , orbs(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<NPC06_Badeline_Crying::Orb>>>())
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->Sprite = GFX::SpriteBank->Create(u"badeline_boss"));
    this->Sprite->Play(u"scaredIdle", false, false);
    Monocle::Entity::Add(this->white = System::MakeObject<Image>(GFX::Game->idx_get(u"characters/badelineBoss/calm_white")));
    this->white->Color = Microsoft::Xna::Framework::Color::get_White() * 0.f;
    this->white->Origin = this->Sprite->Origin;
    this->white->Position = this->Sprite->Position;
    Monocle::Entity::Add(this->bloom = System::MakeObject<BloomPoint>(Microsoft::Xna::Framework::Vector2(0.f, -6.f), 0.f, 16.f));
    Monocle::Entity::Add(this->light = System::MakeObject<VertexLight>(Microsoft::Xna::Framework::Vector2(0.f, -6.f), Microsoft::Xna::Framework::Color::get_White(), 1.f, 24, 64));
    Monocle::Entity::Add(this->LoopingSfx = System::MakeObject<SoundSource>(u"event:/char/badeline/boss_idle_ground"));
}

void NPC06_Badeline_Crying::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Awake(scene);
    if (Celeste::NPC::get_Session()->GetFlag(u"badeline_connection"))
    {
        System::SharedPtr<FinalBossStarfield> finalBossStarfield = (System::AsCast<Celeste::Level>(scene))->Background->Get<System::SharedPtr<FinalBossStarfield> >();
        if (finalBossStarfield != nullptr)
        {
            finalBossStarfield->Alpha = 0.f;
        }
        
        {
            auto entity_enumerator = (Celeste::NPC::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<ReflectionTentacles> >())->GetEnumerator();
            while (entity_enumerator->MoveNext())
            {
                auto&& entity = entity_enumerator->get_Current();
                
                entity->RemoveSelf();
            }
        }
        Monocle::Entity::RemoveSelf();
    }
}

void NPC06_Badeline_Crying::Update()
{
    Celeste::NPC::Update();
    System::SharedPtr<Player> entity = Celeste::NPC::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (!this->started && entity != nullptr && entity->get_X() > Celeste::NPC::get_X() - 32.f)
    {
        Celeste::NPC::get_Scene()->Add(System::MakeObject<CS06_BossEnd>(entity, System::MakeSharedPtr(this)));
        this->started = true;
    }
}

void NPC06_Badeline_Crying::Removed(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Removed(scene);
    
    {
        auto orb_enumerator = (this->orbs)->GetEnumerator();
        while (orb_enumerator->MoveNext())
        {
            auto&& orb = orb_enumerator->get_Current();
            
            orb->RemoveSelf();
        }
    }
}

System::SharedPtr<System::Collections::IEnumerator> NPC06_Badeline_Crying::TurnWhite(float duration)
{
    float alpha = 0.f;
    while (alpha < 1.f)
    {
        alpha += Engine::get_DeltaTime() / duration;
        this->white->Color = Microsoft::Xna::Framework::Color::get_White() * alpha;
        this->bloom->Alpha = alpha;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->Sprite->Visible = false;
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> NPC06_Badeline_Crying::Disperse()
{
    Input::Rumble(Celeste::RumbleStrength::Light, Celeste::RumbleLength::Long);
    float size = 1.f;
    while (this->orbs->get_Count() < 8)
    {
        float to = size - 0.125f;
        while (size > to)
        {
            this->white->Scale = Microsoft::Xna::Framework::Vector2::get_One() * size;
            this->light->Alpha = size;
            this->bloom->Alpha = size;
            size -= Engine::get_DeltaTime();
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
        System::SharedPtr<NPC06_Badeline_Crying::Orb> orb = System::MakeObject<NPC06_Badeline_Crying::Orb>(this->Position);
        orb->Target = this->Position + Microsoft::Xna::Framework::Vector2(-16.f, -40.f);
        Celeste::NPC::get_Scene()->Add(orb);
        this->orbs->Add(orb);
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 3.25f;
    
    int32_t i = 0;
    
    {
        auto orb2_enumerator = (this->orbs)->GetEnumerator();
        while (orb2_enumerator->MoveNext())
        {
            auto&& orb2 = orb2_enumerator->get_Current();
            
            orb2->Routine->Replace(orb2->CircleRoutine((float)i / 8.f * 6.2831855f));
            int32_t num = i;
            i = num + 1;
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return 0.2f;
            
        }
    }
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<NPC06_Badeline_Crying::Orb>>::Enumerator> enumerator = System::Default<System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<NPC06_Badeline_Crying::Orb>>::Enumerator>>();
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 2f;
    
    
    {
        auto orb3_enumerator = (this->orbs)->GetEnumerator();
        while (orb3_enumerator->MoveNext())
        {
            auto&& orb3 = orb3_enumerator->get_Current();
            
            orb3->Routine->Replace(orb3->AbsorbRoutine());
        }
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

NPC06_Badeline_Crying::~NPC06_Badeline_Crying()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void NPC06_Badeline_Crying::GetSharedMembers(System::Object::shared_members_type& result) const
{
    NPC::GetSharedMembers(result);
    
    result.Add("Celeste::NPC06_Badeline_Crying::LoopingSfx", this->LoopingSfx);
    result.Add("Celeste::NPC06_Badeline_Crying::white", this->white);
    result.Add("Celeste::NPC06_Badeline_Crying::bloom", this->bloom);
    result.Add("Celeste::NPC06_Badeline_Crying::light", this->light);
    result.Add("Celeste::NPC06_Badeline_Crying::orbs", this->orbs);
}
#endif

} // namespace Celeste
