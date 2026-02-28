#include "SeekerBarrier.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/collections/list.h>
#include <cstdint>

#include "SeekerBarrierRenderer.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Collider.h"
#include "Monocle/Calc.h"
#include "EntityData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3609019177u, ::Celeste::SeekerBarrier, ThisTypeBaseTypesInfo);

SeekerBarrier::SeekerBarrier(Microsoft::Xna::Framework::Vector2 position, float width, float height)
    : Solid(position, width, height, false), Flash(0), Solidify(0), Flashing(false), solidifyDelay(0)
    , particles(System::MakeObject<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>>())
    , adjacent(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<SeekerBarrier>>>())
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->speeds = System::MakeArray<float>({12.f, 20.f, 40.f});
    
    this->Collidable = false;
    int32_t num = 0;
    while ((float)num < Celeste::Solid::get_Width() * Celeste::Solid::get_Height() / 16.f)
    {
        this->particles->Add(Microsoft::Xna::Framework::Vector2(Calc::NextFloat(Calc::Random, Celeste::Solid::get_Width() - 1.f), Calc::NextFloat(Calc::Random, Celeste::Solid::get_Height() - 1.f)));
        num++;
    }
}

SeekerBarrier::SeekerBarrier(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : SeekerBarrier(data->Position + offset, (float)data->Width, (float)data->Height)
{
}

void SeekerBarrier::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    scene->get_Tracker()->GetEntity<System::SharedPtr<SeekerBarrierRenderer> >()->Track(System::MakeSharedPtr(this));
}

void SeekerBarrier::Removed(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Removed(scene);
    scene->get_Tracker()->GetEntity<System::SharedPtr<SeekerBarrierRenderer> >()->Untrack(System::MakeSharedPtr(this));
}

void SeekerBarrier::Update()
{
    if (this->Flashing)
    {
        this->Flash = Calc::Approach(this->Flash, 0.f, Engine::get_DeltaTime() * 4.f);
        if (this->Flash <= 0.f)
        {
            this->Flashing = false;
        }
    }
    else if (this->solidifyDelay > 0.f)
    {
        this->solidifyDelay -= Engine::get_DeltaTime();
    }
    else if (this->Solidify > 0.f)
    {
        this->Solidify = Calc::Approach(this->Solidify, 0.f, Engine::get_DeltaTime());
    }
    int32_t num = this->speeds->get_Length();
    float height = Celeste::Solid::get_Height();
    int32_t i = 0;
    int32_t count = this->particles->get_Count();
    while (i < count)
    {
        Microsoft::Xna::Framework::Vector2 value = this->particles->idx_get(i) + Microsoft::Xna::Framework::Vector2::get_UnitY() * this->speeds[i % num] * Engine::get_DeltaTime();
        value.Y = System::Math::Modulus(value.Y,height - 1.f);
        this->particles->idx_set(i, value);
        i++;
    }
    Celeste::Solid::Update();
}

void SeekerBarrier::OnReflectSeeker()
{
    this->Flash = 1.f;
    this->Solidify = 1.f;
    this->solidifyDelay = 1.f;
    this->Flashing = true;
    Celeste::Solid::get_Scene()->CollideInto<System::SharedPtr<SeekerBarrier> >(Microsoft::Xna::Framework::Rectangle((int32_t)Celeste::Solid::get_X(), (int32_t)Celeste::Solid::get_Y() - 2, (int32_t)Celeste::Solid::get_Width(), (int32_t)Celeste::Solid::get_Height() + 4), this->adjacent);
    Celeste::Solid::get_Scene()->CollideInto<System::SharedPtr<SeekerBarrier> >(Microsoft::Xna::Framework::Rectangle((int32_t)Celeste::Solid::get_X() - 2, (int32_t)Celeste::Solid::get_Y(), (int32_t)Celeste::Solid::get_Width() + 4, (int32_t)Celeste::Solid::get_Height()), this->adjacent);
    
    {
        auto seekerBarrier_enumerator = (this->adjacent)->GetEnumerator();
        while (seekerBarrier_enumerator->MoveNext())
        {
            auto&& seekerBarrier = seekerBarrier_enumerator->get_Current();
            
            if (!seekerBarrier->Flashing)
            {
                seekerBarrier->OnReflectSeeker();
            }
        }
    }
    this->adjacent->Clear();
}

void SeekerBarrier::Render()
{
    Microsoft::Xna::Framework::Color color = Microsoft::Xna::Framework::Color::get_White() * 0.5f;
    
    {
        auto value_enumerator = (this->particles)->GetEnumerator();
        while (value_enumerator->MoveNext())
        {
            auto&& value = value_enumerator->get_Current();
            
            Draw::Pixel->Draw(this->Position + value, Microsoft::Xna::Framework::Vector2::get_Zero(), color);
        }
    }
    if (this->Flashing)
    {
        Draw::Rect(Celeste::Solid::get_Collider(), Microsoft::Xna::Framework::Color::get_White() * this->Flash * 0.5f);
    }
}

SeekerBarrier::~SeekerBarrier()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void SeekerBarrier::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Solid::GetSharedMembers(result);
    
    result.Add("Celeste::SeekerBarrier::particles", this->particles);
    result.Add("Celeste::SeekerBarrier::adjacent", this->adjacent);
    result.Add("Celeste::SeekerBarrier::speeds", this->speeds);
}
#endif

} // namespace Celeste
