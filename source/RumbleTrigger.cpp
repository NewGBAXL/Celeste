#include "RumbleTrigger.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/math.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator_ng.h>

#include "Settings.h"
#include "ScreenshakeAmount.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/EntityList.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Camera.h"
#include "Monocle/Calc.h"
#include "Level.h"
#include "Input.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "DisplacementRenderHook.h"
#include "Decal.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1991696702u, ::Celeste::RumbleTrigger, ThisTypeBaseTypesInfo);

RumbleTrigger::RumbleTrigger(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset, EntityID id)
    : Trigger(data, offset), manualTrigger(false), started(false), persistent(false), rumble(0), left(0), right(0)
    , decals(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Decal>>>())
    , crumbles(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<CrumbleWallOnRumble>>>())
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->manualTrigger = data->Bool(u"manualTrigger", false);
    this->persistent = data->Bool(u"persistent", false);
    this->id = id;
    System::ArrayPtr<Microsoft::Xna::Framework::Vector2> array = data->NodesOffset(offset);
    if (array->get_Length() >= 2)
    {
        this->left = System::Math::Min(array[0].X, array[1].X);
        this->right = System::Math::Max(array[0].X, array[1].X);
    }
}

int32_t RumbleTrigger::_anonymous_method_0(System::SharedPtr<CrumbleWallOnRumble> a, System::SharedPtr<CrumbleWallOnRumble> b)
{
    if (!Calc::Chance(Calc::Random, 0.5f))
    {
        return 1;
    }
    return -1;
}

void RumbleTrigger::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Awake(scene);
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Celeste::Trigger::get_Scene());
    bool flag = false;
    if (this->persistent && level->Session->GetFlag(System::ObjectExt::ToString(this->id)))
    {
        flag = true;
    }
    
    {
        auto entity_enumerator = (scene->get_Tracker()->GetEntities<System::SharedPtr<CrumbleWallOnRumble> >())->GetEnumerator();
        while (entity_enumerator->MoveNext())
        {
            auto&& entity = entity_enumerator->get_Current();
            
            System::SharedPtr<CrumbleWallOnRumble> crumbleWallOnRumble = System::ExplicitCast<Celeste::CrumbleWallOnRumble>(entity);
            if (crumbleWallOnRumble->get_X() >= this->left && crumbleWallOnRumble->get_X() <= this->right)
            {
                if (flag)
                {
                    crumbleWallOnRumble->RemoveSelf();
                }
                else
                {
                    this->crumbles->Add(crumbleWallOnRumble);
                }
            }
        }
    }
    if (!flag)
    {
        
        {
            auto decal_enumerator = (scene->get_Entities()->FindAll<System::SharedPtr<Decal> >())->GetEnumerator();
            while (decal_enumerator->MoveNext())
            {
                auto&& decal = decal_enumerator->get_Current();
                
                if (decal->IsCrack && decal->get_X() >= this->left && decal->get_X() <= this->right)
                {
                    decal->Visible = false;
                    this->decals->Add(decal);
                }
            }
        }
        this->crumbles->Sort(static_cast<System::Comparison<System::SharedPtr<CrumbleWallOnRumble>>>(&RumbleTrigger::_anonymous_method_0), true);
    }
    if (flag)
    {
        Monocle::Entity::RemoveSelf();
    }
}

void RumbleTrigger::OnEnter(System::SharedPtr<Player> player)
{
    Celeste::Trigger::OnEnter(player);
    if (!this->manualTrigger)
    {
        this->Invoke(0.f);
    }
}

void RumbleTrigger::Invoke(float delay /* = 0.f*/)
{
    if (!this->started)
    {
        this->started = true;
        if (this->persistent)
        {
            (System::AsCast<Celeste::Level>(Celeste::Trigger::get_Scene()))->Session->SetFlag(System::ObjectExt::ToString(this->id), true);
        }
        Monocle::Entity::Add(System::MakeObject<Coroutine>(this->RumbleRoutine(delay), true));
        Monocle::Entity::Add(System::MakeObject<DisplacementRenderHook>(static_cast<System::Action<>>(System::Delegate<void()>(&RumbleTrigger::RenderDisplacement, this))));
    }
}

System::SharedPtr<System::Collections::IEnumerator> RumbleTrigger::RumbleRoutine(float delay)
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return delay;
    
    System::SharedPtr<Monocle::Scene> scene = Celeste::Trigger::get_Scene();
    this->rumble = 1.f;
    Audio::Play(u"event:/new_content/game/10_farewell/quake_onset", this->Position);
    Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Medium);
    
    {
        auto decal_enumerator = (this->decals)->GetEnumerator();
        while (decal_enumerator->MoveNext())
        {
            auto&& decal = decal_enumerator->get_Current();
            
            decal->Visible = true;
        }
    }
    
    {
        auto crumbleWallOnRumble_enumerator = (this->crumbles)->GetEnumerator();
        while (crumbleWallOnRumble_enumerator->MoveNext())
        {
            auto&& crumbleWallOnRumble = crumbleWallOnRumble_enumerator->get_Current();
            
            crumbleWallOnRumble->Break();
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return 0.05f;
            
        }
    }
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<CrumbleWallOnRumble>>::Enumerator> enumerator2 = System::Default<System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<CrumbleWallOnRumble>>::Enumerator>>();
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void RumbleTrigger::Update()
{
    Monocle::Entity::Update();
    this->rumble = Calc::Approach(this->rumble, 0.f, Engine::get_DeltaTime() * 0.7f);
}

void RumbleTrigger::RenderDisplacement()
{
    if (this->rumble <= 0.f || Settings::Instance->ScreenShake == Celeste::ScreenshakeAmount::Off)
    {
        return;
    }
    System::SharedPtr<Camera> camera = (System::AsCast<Celeste::Level>(Celeste::Trigger::get_Scene()))->Camera;
    int32_t num = (int32_t)(camera->get_Left() / 8.f) - 1;
    int32_t num2 = (int32_t)(camera->get_Right() / 8.f) + 1;
    for (int32_t i = num; i <= num2; i++)
    {
        float num3 = (float)System::Math::Sin((double)(Celeste::Trigger::get_Scene()->TimeActive * 60.f + (float)i * 0.4f)) * 0.06f * this->rumble;
        Microsoft::Xna::Framework::Color color(0.5f, 0.5f + num3, 0.f, 1.f);
        Draw::Rect((float)(i * 8), camera->get_Top() - 2.f, 8.f, 184.f, color);
    }
}

void RumbleTrigger::ManuallyTrigger(float x, float delay)
{
    auto rumbleTrigger_enumerator = (Engine::get_Scene()->get_Entities()->FindAll<System::SharedPtr<RumbleTrigger> >())->GetEnumerator();
    while (rumbleTrigger_enumerator->MoveNext())
    {
        auto&& rumbleTrigger = rumbleTrigger_enumerator->get_Current();
        
        if (rumbleTrigger->manualTrigger && x >= rumbleTrigger->left && x <= rumbleTrigger->right)
        {
            rumbleTrigger->Invoke(delay);
        }
    }
}

RumbleTrigger::~RumbleTrigger()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void RumbleTrigger::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Trigger::GetSharedMembers(result);
    
    result.Add("Celeste::RumbleTrigger::id", this->id);
    result.Add("Celeste::RumbleTrigger::decals", this->decals);
    result.Add("Celeste::RumbleTrigger::crumbles", this->crumbles);
}
#endif

} // namespace Celeste
