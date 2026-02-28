#include "Hahaha.h"

#include <system/scope_guard.h>
#include <system/math.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator.h>

#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/Image.h"
#include "Monocle/Engine.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2008676077u, ::Celeste::Hahaha::Ha, ThisTypeBaseTypesInfo);

Hahaha::Ha::Ha() : Percent(0), Duration(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Sprite = System::MakeObject<Monocle::Sprite>(GFX::Game, u"characters/oldlady/");
    this->Sprite->Add(u"normal", u"ha", 0.15f, System::MakeArray<int32_t>({0, 1, 0, 1, 0, 1, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9}));
    this->Sprite->Play(u"normal", false, false);
    this->Sprite->JustifyOrigin(0.5f, 0.5f);
    this->Duration = (float)this->Sprite->get_CurrentAnimationTotalFrames() * 0.15f;
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Hahaha::Ha::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::Hahaha::Ha::Sprite", this->Sprite);
}
#endif


RTTI_INFO_IMPL_HASH(150071892u, ::Celeste::Hahaha, ThisTypeBaseTypesInfo);

bool Hahaha::get_Enabled()
{
    return this->enabled;
}

void Hahaha::set_Enabled(bool value)
{
    if (!this->enabled && value)
    {
        this->timer = 0.f;
        this->counter = 0;
    }
    this->enabled = value;
}

Hahaha::Hahaha(Microsoft::Xna::Framework::Vector2 position, System::String ifSet /* = u""*/, bool triggerLaughSfx /* = false*/, System::Nullable<Microsoft::Xna::Framework::Vector2> triggerLaughSfxOrigin /* = nullptr*/)
    : enabled(false), timer(0), counter(0)
    , has(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Hahaha::Ha>>>())
    , autoTriggerLaughSfx(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Depth(-10001);
    this->Position = position;
    this->ifSet = ifSet;
    if (triggerLaughSfx)
    {
        this->autoTriggerLaughSfx = triggerLaughSfx;
        this->autoTriggerLaughOrigin = triggerLaughSfxOrigin.get_Value();
    }
}

Hahaha::Hahaha(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Hahaha(data->Position + offset, data->Attr(u"ifset", u""), data->Bool(u"triggerLaughSfx", false), System::Nullable<Microsoft::Xna::Framework::Vector2>((data->Nodes->get_Length() != 0) ? (offset + data->Nodes[0]) : Microsoft::Xna::Framework::Vector2::get_Zero()))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
}

void Hahaha::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    if (!System::String::IsNullOrEmpty(this->ifSet) && !(System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Session->GetFlag(this->ifSet))
    {
        this->set_Enabled(false);
    }
}

void Hahaha::Update()
{
    if (this->get_Enabled())
    {
        this->timer -= Engine::get_DeltaTime();
        if (this->timer <= 0.f)
        {
            this->has->Add(System::MakeObject<Hahaha::Ha>());
            this->counter++;
            if (this->counter >= 3)
            {
                this->counter = 0;
                this->timer = 1.5f;
            }
            else
            {
                this->timer = 0.6f;
            }
        }
        if (this->autoTriggerLaughSfx && Monocle::Entity::get_Scene()->OnInterval(0.4f))
        {
            Audio::Play(u"event:/char/granny/laugh_oneha", this->autoTriggerLaughOrigin);
        }
    }
    for (int32_t i = this->has->get_Count() - 1; i >= 0; i--)
    {
        if (this->has->idx_get(i)->Percent > 1.f)
        {
            this->has->RemoveAt(i);
        }
        else
        {
            this->has->idx_get(i)->Sprite->Update();
            this->has->idx_get(i)->Percent += Engine::get_DeltaTime() / this->has->idx_get(i)->Duration;
        }
    }
    if (!this->get_Enabled() && !System::String::IsNullOrEmpty(this->ifSet) && (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Session->GetFlag(this->ifSet))
    {
        this->set_Enabled(true);
    }
    Monocle::Entity::Update();
}

void Hahaha::Render()
{
    auto ha_enumerator = (this->has)->GetEnumerator();
    while (ha_enumerator->MoveNext())
    {
        auto&& ha = ha_enumerator->get_Current();
        
        ha->Sprite->Position = this->Position + Microsoft::Xna::Framework::Vector2(ha->Percent * 60.f, -10.f + (float)(-(float)System::Math::Sin((double)(ha->Percent * 13.f))) * 4.f + ha->Percent * -16.f);
        ha->Sprite->Render();
    }
}

Hahaha::~Hahaha()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Hahaha::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::Hahaha::has", this->has);
    result.Add("Celeste::Hahaha::autoTriggerLaughOrigin", this->autoTriggerLaughOrigin);
}
#endif

} // namespace Celeste
