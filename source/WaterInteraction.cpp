#include "WaterInteraction.h"

#include <system/random.h>

#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Calc.h"
#include "Level.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(443563172u, ::Celeste::WaterInteraction, ThisTypeBaseTypesInfo);

System::SharedPtr<Monocle::ParticleType> WaterInteraction::P_Drip;

WaterInteraction::WaterInteraction(System::Func<bool> isDashing) : Component(false, false), DrippingTimer(0)
    , DrippingOffset(0)
{
    this->IsDashing = isDashing;
}

void WaterInteraction::Update()
{
    if (this->DrippingTimer > 0.f)
    {
        this->DrippingTimer -= Engine::get_DeltaTime();
        if (Monocle::Component::get_Scene()->OnInterval(0.1f))
        {
            float x = Monocle::Component::get_Entity()->get_Left() - 2.f + Calc::NextFloat(Calc::Random, Monocle::Component::get_Entity()->get_Width() + 4.f);
            float y = Monocle::Component::get_Entity()->get_Top() + this->DrippingOffset + Calc::NextFloat(Calc::Random, Monocle::Component::get_Entity()->get_Height() - this->DrippingOffset);
            (System::AsCast<Celeste::Level>(Monocle::Component::get_Scene()))->ParticlesFG->Emit(WaterInteraction::P_Drip, Microsoft::Xna::Framework::Vector2(x, y));
        }
    }
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void WaterInteraction::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Component::GetSharedMembers(result);
    
    result.Add("Celeste::WaterInteraction::IsDashing", this->IsDashing);
}
#endif

} // namespace Celeste
