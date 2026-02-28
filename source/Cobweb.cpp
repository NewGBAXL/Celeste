#include "Cobweb.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/math.h>
#include <system/collections/list.h>
#include <system/array.h>

#include "Solid.h"
#include "Monocle/SimpleCurve.h"
#include "Monocle/Scene.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Calc.h"
#include "EntityData.h"
#include "AreaData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1152034311u, ::Celeste::Cobweb, ThisTypeBaseTypesInfo);

Cobweb::Cobweb(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset) : waveTimer(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Depth(-1);
    this->anchorA = (this->Position = data->Position + offset);
    this->anchorB = data->Nodes[0] + offset;
    
    {
        for (Microsoft::Xna::Framework::Vector2 value : data->Nodes)
        {
            if (this->offshoots == nullptr)
            {
                this->offshoots = System::MakeObject<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>>();
                this->offshootEndings = System::MakeObject<System::Collections::Generic::List<float>>();
            }
            else
            {
                this->offshoots->Add(value + offset);
                this->offshootEndings->Add(0.3f + Calc::NextFloat(Calc::Random, 0.4f));
            }
        }
        
    }
    this->waveTimer = Calc::NextFloat(Calc::Random);
}

void Cobweb::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    this->color = Calc::Choose(Calc::Random, AreaData::Get(scene)->CobwebColor);
    this->edge = Microsoft::Xna::Framework::Color::Lerp(this->color, Calc::HexToColor(u"0f0e17"), 0.2f);
    if (!Monocle::Entity::get_Scene()->CollideCheck<System::SharedPtr<Solid> >(Microsoft::Xna::Framework::Rectangle((int32_t)this->anchorA.X - 2, (int32_t)this->anchorA.Y - 2, 4, 4)) || !Monocle::Entity::get_Scene()->CollideCheck<System::SharedPtr<Solid> >(Microsoft::Xna::Framework::Rectangle((int32_t)this->anchorB.X - 2, (int32_t)this->anchorB.Y - 2, 4, 4)))
    {
        Monocle::Entity::RemoveSelf();
    }
    for (int32_t i = 0; i < this->offshoots->get_Count(); i++)
    {
        Microsoft::Xna::Framework::Vector2 vector = this->offshoots->idx_get(i);
        if (!Monocle::Entity::get_Scene()->CollideCheck<System::SharedPtr<Solid> >(Microsoft::Xna::Framework::Rectangle((int32_t)vector.X - 2, (int32_t)vector.Y - 2, 4, 4)))
        {
            this->offshoots->RemoveAt(i);
            this->offshootEndings->RemoveAt(i);
            i--;
        }
    }
}

void Cobweb::Update()
{
    this->waveTimer += Engine::get_DeltaTime();
    Monocle::Entity::Update();
}

void Cobweb::Render()
{
    this->DrawCobweb(this->anchorA, this->anchorB, 12, true);
}

void Cobweb::DrawCobweb(Microsoft::Xna::Framework::Vector2 a, Microsoft::Xna::Framework::Vector2 b, int32_t steps, bool drawOffshoots)
{
    SimpleCurve simpleCurve(a, b, (a + b) / 2.f + Microsoft::Xna::Framework::Vector2::get_UnitY() * (8.f + (float)System::Math::Sin((double)this->waveTimer) * 4.f));
    if (drawOffshoots && this->offshoots != nullptr)
    {
        for (int32_t i = 0; i < this->offshoots->get_Count(); i++)
        {
            this->DrawCobweb(this->offshoots->idx_get(i), simpleCurve.GetPoint(this->offshootEndings->idx_get(i)), 4, false);
        }
    }
    Microsoft::Xna::Framework::Vector2 vector = simpleCurve.Begin;
    for (int32_t j = 1; j <= steps; j++)
    {
        float percent = (float)j / (float)steps;
        Microsoft::Xna::Framework::Vector2 point = simpleCurve.GetPoint(percent);
        Draw::Line(vector, point, (j <= 2 || j >= steps - 1) ? this->edge : this->color);
        vector = point + Calc::SafeNormalize((vector - point));
    }
}

Cobweb::~Cobweb()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Cobweb::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::Cobweb::color", this->color);
    result.Add("Celeste::Cobweb::edge", this->edge);
    result.Add("Celeste::Cobweb::anchorA", this->anchorA);
    result.Add("Celeste::Cobweb::anchorB", this->anchorB);
    result.Add("Celeste::Cobweb::offshoots", this->offshoots);
    result.Add("Celeste::Cobweb::offshootEndings", this->offshootEndings);
}
#endif

} // namespace Celeste
