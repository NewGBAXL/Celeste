#include "DustRotateSpinner.h"

#include <system/scope_guard.h>

#include "Player.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/Entity.h"
#include "Monocle/Calc.h"
#include "Level.h"
#include "EntityData.h"
#include "DustStaticSpinner.h"
#include "DustGraphic.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1869063139u, ::Celeste::DustRotateSpinner, ThisTypeBaseTypesInfo);

DustRotateSpinner::DustRotateSpinner(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : RotateSpinner(data, offset)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->dusty = System::MakeObject<DustGraphic>(true, false, false));
}

void DustRotateSpinner::Update()
{
    Celeste::RotateSpinner::Update();
    if (this->Moving)
    {
        this->dusty->EyeDirection = (this->dusty->EyeTargetDirection = Calc::AngleToVector(Celeste::RotateSpinner::get_Angle() + 1.5707964f * (float)(Celeste::RotateSpinner::get_Clockwise() ? 1 : -1), 1.f));
        if (Celeste::RotateSpinner::get_Scene()->OnInterval(0.02f))
        {
            Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->ParticlesBG->Emit(DustStaticSpinner::P_Move, 1, this->Position, Microsoft::Xna::Framework::Vector2::get_One() * 4.f);
        }
    }
}

void DustRotateSpinner::OnPlayer(System::SharedPtr<Player> player)
{
    Celeste::RotateSpinner::OnPlayer(player);
    this->dusty->OnHitPlayer();
}

DustRotateSpinner::~DustRotateSpinner()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void DustRotateSpinner::GetSharedMembers(System::Object::shared_members_type& result) const
{
    RotateSpinner::GetSharedMembers(result);
    
    result.Add("Celeste::DustRotateSpinner::dusty", this->dusty);
}
#endif

} // namespace Celeste
