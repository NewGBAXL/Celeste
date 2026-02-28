#include "LedgeBlocker.h"

#include "Monocle/Entity.h"
#include "Facings.h"

namespace System
{
template <typename> class SmartPtr;
template <typename T0> using SharedPtr = System::SmartPtr<T0>;
} // namespace System


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(950052762u, ::Celeste::LedgeBlocker, ThisTypeBaseTypesInfo);

LedgeBlocker::LedgeBlocker(System::Func<System::SharedPtr<Player>, bool> blockChecker /* = nullptr*/)
    : Component(false, false), Blocking(true)
{
    this->BlockChecker = blockChecker;
}

bool LedgeBlocker::HopBlockCheck(System::SharedPtr<Player> player)
{
    return this->Blocking && player->CollideCheck(Monocle::Component::get_Entity(), player->Position + Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)player->Facing * 8.f) && (this->BlockChecker == nullptr || this->BlockChecker(player));
}

bool LedgeBlocker::JumpThruBoostCheck(System::SharedPtr<Player> player)
{
    return this->Blocking && player->CollideCheck(Monocle::Component::get_Entity(), player->Position - Microsoft::Xna::Framework::Vector2::get_UnitY() * 2.f) && (this->BlockChecker == nullptr || this->BlockChecker(player));
}

bool LedgeBlocker::DashCorrectCheck(System::SharedPtr<Player> player)
{
    return this->Blocking && player->CollideCheck(Monocle::Component::get_Entity(), player->Position) && (this->BlockChecker == nullptr || this->BlockChecker(player));
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void LedgeBlocker::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Component::GetSharedMembers(result);
    
    result.Add("Celeste::LedgeBlocker::BlockChecker", this->BlockChecker);
}
#endif

} // namespace Celeste
