#include "Monocle/Tracked.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(2951911761u, ::Monocle::Tracked, ThisTypeBaseTypesInfo);

Tracked::Tracked(bool inherited /* = false*/) : Inherited(false)
{
    this->Inherited = inherited;
}

} // namespace Monocle
