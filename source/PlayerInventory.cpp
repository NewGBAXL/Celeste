#include "PlayerInventory.h"

namespace Celeste {

RTTI_INFO_IMPL_HASH(837339410u, ::Celeste::PlayerInventory, ThisTypeBaseTypesInfo);

PlayerInventory PlayerInventory::Prologue = PlayerInventory(0, false, true, false);
PlayerInventory PlayerInventory::Default = PlayerInventory(1, true, true, false);
PlayerInventory PlayerInventory::OldSite = PlayerInventory(1, false, true, false);
PlayerInventory PlayerInventory::CH6End = PlayerInventory(2, true, true, false);
PlayerInventory PlayerInventory::TheSummit = PlayerInventory(2, true, false, false);
PlayerInventory PlayerInventory::Core = PlayerInventory(2, true, true, true);
PlayerInventory PlayerInventory::Farewell = PlayerInventory(1, true, false, false);

PlayerInventory::PlayerInventory(int32_t dashes /* = 1*/, bool dreamDash /* = true*/, bool backpack /* = true*/, bool noRefills /* = false*/)
    : Dashes(0), DreamDash(false), Backpack(false), NoRefills(false)
{
    (*this).Dashes = dashes;
    (*this).DreamDash = dreamDash;
    (*this).Backpack = backpack;
    (*this).NoRefills = noRefills;
}

PlayerInventory::PlayerInventory() : Dashes(0), DreamDash(false), Backpack(false), NoRefills(false)
{
}

} // namespace Celeste
